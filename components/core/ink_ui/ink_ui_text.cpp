/* Design: docs/design/ui.md */
#include "ink_ui_internal.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <span>
#include <string_view>

using namespace ink::ui;

/* ---- Layout of one text ---- */

namespace {

/* Lines kept per layout; text beyond is treated as cut. NOTE: Layout lives on the caller's stack */
constexpr uint8_t MAX_LINES = 32;

/* Longest line in bytes, with the NUL; U8g2 takes NUL-terminated strings, so each line is copied to the stack first.
 * 255 bytes = 85 Vietnamese characters of 3 bytes; a 416 px line holds 52 characters of the 16 px font. */
constexpr size_t SPAN_BYTES = 256;

/* One line: bytes [start, start + length) of the text, without the space or newline that ended it. */
struct Line {
    const char *start;
    uint16_t    length;
    int16_t     width; /* px, in the selected font */

    std::string_view text() const {
        return {start, length};
    }
};

struct Layout {
    std::array<Line, MAX_LINES> items;
    uint8_t                     count;
    bool                        is_cut; /* text continues after the last kept line */
};

/* ---- Leaf functions ---- */

/* Byte length of a UTF-8 character from its leading byte (1 to 4). */
size_t utf8_char_len(char first) {
    const uint8_t c = static_cast<uint8_t>(first);
    if ((c & 0x80) == 0) { return 1; }
    if ((c & 0xE0) == 0xC0) { return 2; }
    if ((c & 0xF0) == 0xE0) { return 3; }
    if ((c & 0xF8) == 0xF0) { return 4; }
    return 1;
}

/* Copy `text` into `buffer` as a NUL-terminated string. A text that does not fit is cut at a UTF-8 character boundary,
 * never inside a character. Returns the bytes copied, without the NUL. */
size_t copy_span(std::span<char> buffer, std::string_view text) {
    size_t length = text.size();
    if (length >= buffer.size()) {
        length = buffer.size() - 1;
        while (length > 0 && (static_cast<uint8_t>(text[length]) & 0xC0) == 0x80) { length--; }
    }
    std::memcpy(buffer.data(), text.data(), length);
    buffer[length] = '\0';
    return length;
}

/* Sum of the glyph advances of a NUL-terminated UTF-8 string, px. u8g2_GetUTF8Width() drops the blank columns after the
 * last glyph, so centered and right-aligned text would land beside its place in Figma, which counts them. */
int16_t advance_width(u8g2_t &u8g2, const char *text) {
    u8x8_t *u8x8  = u8g2_GetU8x8(&u8g2);
    int16_t width = 0;
    u8x8_utf8_init(u8x8);
    for (;; text++) {
        const uint16_t code = u8x8_utf8_next(u8x8, static_cast<uint8_t>(*text));
        if (code == 0xFFFF) { return width; } /* end of string */
        if (code == 0xFFFE) { continue; }     /* inside a multi-byte character */
        width += u8g2_GetGlyphWidth(&u8g2, code);
    }
}

/* Width in px of a UTF-8 span in the selected font. A span too long for one line buffer reports INT16_MAX, so the
 * line breaker never keeps a line that draw_line() could not copy whole. */
int16_t measure_span(ink_ui_canvas_t &canvas, std::string_view text) {
    if (text.empty()) { return 0; }
    if (text.size() >= SPAN_BYTES) { return INT16_MAX; }
    char span[SPAN_BYTES];
    copy_span(span, text);
    return advance_width(ui_screen(canvas).u8g2, span);
}

/* y reference of u8g2_SetFontPosTop is ascent + 1, which draws every glyph one pixel below the typographic baseline and
 * cuts the last descender row against the line box. Use ascent so the baseline sits ascent px below the top of the line,
 * as in a TrueType font (Figma) with the same ascent. */
u8g2_uint_t font_vref_top(u8g2_t *u8g2) {
    return to_px(u8g2->font_ref_ascent);
}

/* Select `font` in the backend: transparent glyph background, y = top of the line. */
void select_font(ink_ui_canvas_t &canvas, const ink_ui_font_t &font) {
    u8g2_t *u8g2 = &ui_screen(canvas).u8g2;
    u8g2_SetFont(u8g2, font.data);
    u8g2_SetFontRefHeightAll(u8g2);
    u8g2_SetFontMode(u8g2, 1);
    u8g2_SetFontPosTop(u8g2);
    u8g2->font_calc_vref = font_vref_top;
}

/* Height of one line of the selected font, px: ascent plus descent. */
int16_t font_line_height(ink_ui_canvas_t &canvas) {
    u8g2_t *u8g2 = &ui_screen(canvas).u8g2;
    return std::max<int16_t>(to_i16(u8g2_GetAscent(u8g2) - u8g2_GetDescent(u8g2)), 0);
}

/* The ellipsis is U+2026 when the selected font has that glyph, three dots otherwise. */
const char *ellipsis_text(u8g2_t &u8g2) {
    return u8g2_IsGlyph(&u8g2, 0x2026) ? "\xE2\x80\xA6" : "...";
}

/* Break UTF-8 `text` into lines no wider than max_width px in the selected font: break at spaces, a newline forces a
 * break, a word wider than max_width breaks between characters (never inside a UTF-8 sequence), at least one
 * character per line. Stops after MAX_LINES lines and sets is_cut when text is left. */
void break_lines(ink_ui_canvas_t &canvas, const char *text, int16_t max_width, Layout &out_layout) {
    out_layout.count  = 0;
    out_layout.is_cut = false;
    if (text == nullptr || *text == '\0' || max_width <= 0) { return; }

    const char *p = text;
    while (*p != '\0' && out_layout.count < MAX_LINES) {
        if (*p == '\n') {
            out_layout.items[out_layout.count++] = {.start = p, .length = 0, .width = 0};
            p++;
            continue;
        }

        const char *line_start = p;
        const char *last_end   = nullptr;
        int16_t     last_width = 0;
        const char *next_line  = nullptr;
        const char *curr       = p;

        while (*curr != '\0' && *curr != '\n') {
            const char *word_start = curr;
            while (*word_start == ' ') { word_start++; }
            if (*word_start == '\0' || *word_start == '\n') {
                curr = word_start;
                break;
            }

            const char *word_end = word_start;
            while (*word_end != '\0' && *word_end != ' ' && *word_end != '\n') { word_end += utf8_char_len(*word_end); }

            const int16_t cand_w = measure_span(canvas, {line_start, static_cast<size_t>(word_end - line_start)});

            if (cand_w <= max_width) {
                last_end   = word_end;
                last_width = cand_w;
                curr       = word_end;
            } else {
                if (last_end != nullptr) {
                    next_line = word_start;
                } else {
                    const char *cp = word_start;
                    cp += utf8_char_len(*cp);
                    const char *prev_cp = cp;
                    int16_t     w       = measure_span(canvas, {word_start, static_cast<size_t>(cp - word_start)});

                    while (*cp != '\0' && *cp != ' ' && *cp != '\n') {
                        const size_t  char_len = utf8_char_len(*cp);
                        const int16_t next_w   = measure_span(canvas, {word_start, static_cast<size_t>(cp + char_len - word_start)});
                        if (next_w > max_width) { break; }
                        prev_cp = cp + char_len;
                        w       = next_w;
                        cp += char_len;
                    }
                    last_end   = prev_cp;
                    last_width = w;
                    next_line  = prev_cp;
                }
                break;
            }
        }

        if (last_end == nullptr) {
            last_end   = line_start;
            last_width = 0;
        }

        out_layout.items[out_layout.count++] = {
            .start  = line_start,
            .length = static_cast<uint16_t>(last_end - line_start),
            .width  = last_width,
        };

        if (next_line != nullptr) {
            p = next_line;
        } else if (*curr == '\n') {
            p = curr + 1;
        } else {
            p = curr;
        }
    }

    if (*p != '\0') { out_layout.is_cut = true; }
}

/* Keep at most `limit` lines (0 = no limit); set is_cut when lines are removed. */
void keep_lines(Layout &layout, uint8_t limit) {
    if (limit > 0 && layout.count > limit) {
        layout.count  = limit;
        layout.is_cut = true;
    }
}

/* Number of lines of `line_height` px with `line_gap` px between them that fit into `height` px, capped by max_lines
 * (0 = no cap) and by MAX_LINES. */
uint8_t lines_that_fit(int16_t height, int16_t line_height, int8_t line_gap, uint8_t max_lines) {
    if (height <= 0 || line_height <= 0) { return 0; }
    const uint8_t cap    = (max_lines > 0 && max_lines < MAX_LINES) ? max_lines : MAX_LINES;
    uint8_t       count  = 0;
    int32_t       needed = line_height;
    for (uint8_t i = 1; i <= cap; i++) {
        if (i > 1) { needed += static_cast<int32_t>(line_height) + line_gap; }
        if (needed > height) { break; }
        count = i;
    }
    return count;
}

/* Shorten the last line of a cut layout until the line plus the ellipsis fits max_width, and update its width to
 * include the ellipsis. */
void reserve_ellipsis(ink_ui_canvas_t &canvas, Layout &layout, int16_t max_width) {
    if (layout.count == 0) { return; }
    Line         &last = layout.items[layout.count - 1];
    u8g2_t       &u8g2 = ui_screen(canvas).u8g2;
    const int16_t el_w = advance_width(u8g2, ellipsis_text(u8g2));

    while (last.length > 0) {
        const int16_t text_w = measure_span(canvas, last.text());
        if (text_w + el_w <= max_width) {
            last.width = to_i16(text_w + el_w);
            return;
        }
        size_t prev_len = last.length - 1;
        while (prev_len > 0 && (static_cast<uint8_t>(last.start[prev_len]) & 0xC0) == 0x80) { prev_len--; }
        last.length = static_cast<uint16_t>(prev_len);
    }
    last.width = el_w;
}

/* Width of the widest line and total height of all lines; {0, 0} for an empty layout. */
ink_ui_size_t layout_size(const Layout &layout, int16_t line_height, int8_t line_gap) {
    if (layout.count == 0 || line_height <= 0) { return {}; }
    int16_t max_w = 0;
    for (uint8_t i = 0; i < layout.count; i++) { max_w = std::max(max_w, layout.items[i].width); }
    const int32_t total_h = static_cast<int32_t>(layout.count) * line_height + static_cast<int32_t>(layout.count - 1) * line_gap;
    return {.width = max_w, .height = to_i16(std::max<int32_t>(total_h, 0))};
}

/* Draw one line in the current draw color with its top at `top`, placed in [left, left + width) by `align`; append
 * the ellipsis when with_ellipsis is set. */
void draw_line(ink_ui_canvas_t &canvas, const Line &line, int16_t left, int16_t width, int16_t top, ink_ui_align_t align,
               bool with_ellipsis) {
    u8g2_t &u8g2 = ui_screen(canvas).u8g2;
    int16_t x    = left;
    if (align == INK_UI_ALIGN_CENTER) {
        x = to_i16(left + (width - line.width) / 2);
    } else if (align == INK_UI_ALIGN_END) {
        x = to_i16(left + width - line.width);
    }
    x   = std::max<int16_t>(x, 0);
    top = std::max<int16_t>(top, 0);

    const u8g2_uint_t old_x0 = u8g2.clip_x0;
    const u8g2_uint_t old_x1 = u8g2.clip_x1;
    const u8g2_uint_t old_y0 = u8g2.clip_y0;
    const u8g2_uint_t old_y1 = u8g2.clip_y1;

    const int16_t lh  = font_line_height(canvas);
    const int16_t cx0 = std::max(left, to_i16(old_x0));
    const int16_t cy0 = std::max(top, to_i16(old_y0));
    const int16_t cx1 = std::min(to_i16(left + width), to_i16(old_x1));
    const int16_t cy1 = std::min(to_i16(top + lh), to_i16(old_y1));

    if (cx1 > cx0 && cy1 > cy0) { u8g2_SetClipWindow(&u8g2, to_px(cx0), to_px(cy0), to_px(cx1), to_px(cy1)); }

    const char  *ellipsis        = ellipsis_text(u8g2);
    const size_t ellipsis_length = with_ellipsis ? std::strlen(ellipsis) : 0;
    char         span[SPAN_BYTES];
    const size_t copied = copy_span({span, SPAN_BYTES - ellipsis_length}, line.text());
    std::memcpy(span + copied, ellipsis, ellipsis_length);
    span[copied + ellipsis_length] = '\0';

    u8g2_DrawUTF8(&u8g2, to_px(x), to_px(top), span);
    u8g2_SetClipWindow(&u8g2, old_x0, old_y0, old_x1, old_y1);
}

} // namespace

/* ---- API ---- */

int16_t ink_ui_text_line_height(ink_ui_canvas_t *canvas, const ink_ui_font_t *font) {
    if (canvas == nullptr || font == nullptr) { return 0; }
    select_font(*canvas, *font);
    return font_line_height(*canvas);
}

ink_ui_size_t ink_ui_text_measure(ink_ui_canvas_t *canvas, const char *text, int16_t max_width, const ink_ui_text_style_t *style) {
    const bool arguments_ok = canvas != nullptr && text != nullptr && style != nullptr && style->font != nullptr;
    if (!arguments_ok || max_width <= 0) { return {}; }
    select_font(*canvas, *style->font);
    Layout layout;
    break_lines(*canvas, text, max_width, layout);
    keep_lines(layout, style->max_lines);
    return layout_size(layout, font_line_height(*canvas), style->line_gap);
}

ink_ui_size_t ink_ui_text_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const char *text, const ink_ui_text_style_t *style,
                               ink_ui_paint_t paint) {
    const bool arguments_ok = ui_ready(canvas) && text != nullptr && style != nullptr && style->font != nullptr;
    if (!arguments_ok || rect.width <= 0 || rect.height <= 0) { return {}; }
    select_font(*canvas, *style->font);
    const int16_t line_height = font_line_height(*canvas);
    Layout        layout;
    break_lines(*canvas, text, rect.width, layout);
    keep_lines(layout, lines_that_fit(rect.height, line_height, style->line_gap, style->max_lines));
    if (layout.is_cut) { reserve_ellipsis(*canvas, layout, rect.width); }

    ui_apply_solid_paint(*canvas, paint);
    int16_t top = rect.y;
    for (uint8_t i = 0; i < layout.count; i++) {
        const bool is_last = i + 1 == layout.count;
        draw_line(*canvas, layout.items[i], rect.x, rect.width, top, style->align, layout.is_cut && is_last);
        top = to_i16(top + line_height + style->line_gap);
    }
    return layout_size(layout, line_height, style->line_gap);
}
