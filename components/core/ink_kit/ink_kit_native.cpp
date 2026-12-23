/* Design: docs/design/figma-to-code.md */

/* Hand-written half of ink_kit: glyph sets, word fitting and the components marked @native in Figma. */
#include "ink_kit.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <string_view>
#include <utility>

namespace {

constexpr std::string_view kSoftHyphen = "\u00AD";
constexpr std::string_view kLineBreak  = "-\n";

constexpr ink_ui_paint_t kBlack = {
    .color = {0, 0, 0},
      .mode = INK_UI_PAINT_MODE_COPY
};

constexpr int kPageLength = 12; /* one page mark, px */
constexpr int kPagePitch  = 14; /* one page mark and the gap after it, px */

constexpr ink_ui_text_style_t kWordLarge = {.font = &ink_ui_font_serif_36, .align = INK_UI_ALIGN_START, .max_lines = 1, .line_gap = 0};
constexpr ink_ui_text_style_t kWordSmall = {.font = &ink_ui_font_serif_28, .align = INK_UI_ALIGN_START, .max_lines = 1, .line_gap = 0};

/* Styles of ink_kit_card_text() by size. test_ink_kit.cpp checks them against the component. */
constexpr std::array<ink_ui_text_style_t, 3> kCardTextStyles{
    {
     {.font = &ink_ui_font_sans_14, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0},
     {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0},
     {.font = &ink_ui_font_sans_20, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0},
     }
};

/* Text appended to a caller buffer; stops at the last character that fits, and is always terminated. */
class TextWriter {
  public:
    TextWriter(char *out, size_t size) noexcept : out_(out), size_(size) {
        out_[0] = '\0';
    }

    void append(std::string_view text) noexcept {
        size_t count = std::min(text.size(), size_ - 1 - length_);
        while (count > 0 && count < text.size() && (static_cast<uint8_t>(text[count]) & 0xC0) == 0x80) { count--; }
        std::memcpy(out_ + length_, text.data(), count);
        length_ += count;
        out_[length_] = '\0';
    }

    /* `word` without its soft hyphens. */
    void append_plain(std::string_view word) noexcept {
        for (size_t at = word.find(kSoftHyphen); at != std::string_view::npos; at = word.find(kSoftHyphen)) {
            append(word.substr(0, at));
            word.remove_prefix(at + kSoftHyphen.size());
        }
        append(word);
    }

    void restart() noexcept {
        length_ = 0;
        out_[0] = '\0';
    }

  private:
    char  *out_;
    size_t size_;
    size_t length_ = 0;
};

/* One line of `text` is not wider than `width`. Measured in the widest rect, so the text is never wrapped. */
bool fits(ink_ui_canvas_t *canvas, const char *text, int16_t width, const ink_ui_text_style_t &style) noexcept {
    return ink_ui_text_measure(canvas, text, INT16_MAX, &style).width <= width;
}

/* Rounded i * length / count, so the segments of any width end on whole pixels and fill it exactly. */
constexpr int segment_edge(int i, int length, int count) noexcept {
    return (2 * i * length + count) / (2 * count);
}

} // namespace

/* word_layout() result is used for both components. */
static_assert(std::to_underlying(INK_KIT_WORD_TITLE_FIT_LARGE) == std::to_underlying(INK_KIT_WORD_HEAD_FIT_LARGE));
static_assert(std::to_underlying(INK_KIT_WORD_TITLE_FIT_SMALL) == std::to_underlying(INK_KIT_WORD_HEAD_FIT_SMALL));
static_assert(std::to_underlying(INK_KIT_WORD_TITLE_FIT_TWO_LINES) == std::to_underlying(INK_KIT_WORD_HEAD_FIT_TWO_LINES));

void ink_kit_gesture_draw(ink_ui_canvas_t *canvas, int x, int y, int size, ink_kit_gesture_t gestures) {
    if (canvas == nullptr || (size != 15 && size != 20)) { return; }
    const ink_ui_rect_t bounds    = ink_ui_canvas_bounds(canvas);
    const size_t        landscape = bounds.width > bounds.height ? 1 : 0;
    const size_t        size_step = size == 20 ? 1 : 0;
    for (size_t i = 0; i < INK_KIT_GESTURE_COUNT; i++) {
        if ((gestures >> i & 1U) == 0) { continue; }
        ink_ui_bitmap(canvas, static_cast<int16_t>(x), static_cast<int16_t>(y), &ink_kit_gesture_bitmaps[i][landscape][size_step], kBlack);
    }
}

ink_kit_gesture_t ink_kit_gesture_of(ink_gesture_t gesture) {
    struct Glyphs {
        ink_gesture_type_t type;
        ink_kit_gesture_t  a, b, ab; /* by button */
    };

    static constexpr std::array<Glyphs, 7> kGlyphs{
        {
         {INK_GESTURE_TYPE_PRESS, INK_KIT_GESTURE_PRESS_A, INK_KIT_GESTURE_PRESS_B, INK_KIT_GESTURE_PRESS_AB},
         {INK_GESTURE_TYPE_DOUBLE_PRESS, INK_KIT_GESTURE_DOUBLE_A, INK_KIT_GESTURE_DOUBLE_B, INK_KIT_GESTURE_NONE},
         {INK_GESTURE_TYPE_HOLD_SHORT, INK_KIT_GESTURE_HOLD_SHORT_A, INK_KIT_GESTURE_HOLD_SHORT_B, INK_KIT_GESTURE_NONE},
         {INK_GESTURE_TYPE_HOLD, INK_KIT_GESTURE_HOLD_A, INK_KIT_GESTURE_HOLD_B, INK_KIT_GESTURE_NONE},
         {INK_GESTURE_TYPE_HOLD_LONG, INK_KIT_GESTURE_HOLD_LONG_A, INK_KIT_GESTURE_HOLD_LONG_B, INK_KIT_GESTURE_NONE},
         {INK_GESTURE_TYPE_HOLD_AB_SHORT, INK_KIT_GESTURE_NONE, INK_KIT_GESTURE_NONE, INK_KIT_GESTURE_HOLD_AB_SHORT},
         {INK_GESTURE_TYPE_HOLD_AB_LONG, INK_KIT_GESTURE_NONE, INK_KIT_GESTURE_NONE, INK_KIT_GESTURE_HOLD_AB_LONG},
         }
    };
    if (gesture.source != INK_GESTURE_SOURCE_BUTTON) { return INK_KIT_GESTURE_NONE; }
    if (gesture.modifier != INK_GESTURE_MODIFIER_NONE) {
        if (gesture.type != INK_GESTURE_TYPE_PRESS) { return INK_KIT_GESTURE_NONE; }
        return gesture.modifier == INK_GESTURE_MODIFIER_A ? INK_KIT_GESTURE_MOD_A_PRESS_B : INK_KIT_GESTURE_MOD_B_PRESS_A;
    }
    const auto *const glyphs = std::ranges::find(kGlyphs, gesture.type, &Glyphs::type);
    if (glyphs == kGlyphs.end()) { return INK_KIT_GESTURE_NONE; }
    if (gesture.button == INK_GESTURE_BUTTON_AB) { return glyphs->ab; }
    return gesture.button == INK_GESTURE_BUTTON_A ? glyphs->a : glyphs->b;
}

ink_kit_word_title_fit_t ink_kit_word_layout(ink_ui_canvas_t *canvas, const char *word, int16_t width, char *out, size_t out_size) {
    if (canvas == nullptr || word == nullptr || out == nullptr || out_size == 0) { return INK_KIT_WORD_TITLE_FIT_SMALL; }
    const std::string_view text{word};
    TextWriter             writer{out, out_size};
    writer.append_plain(text);
    if (fits(canvas, out, width, kWordLarge)) { return INK_KIT_WORD_TITLE_FIT_LARGE; }
    if (fits(canvas, out, width, kWordSmall)) { return INK_KIT_WORD_TITLE_FIT_SMALL; }

    for (size_t at = text.rfind(kSoftHyphen); at != std::string_view::npos && at > 0; at = text.rfind(kSoftHyphen, at - 1)) {
        writer.restart();
        writer.append_plain(text.substr(0, at));
        writer.append("-");
        if (!fits(canvas, out, width, kWordSmall)) { continue; }
        writer.restart();
        writer.append_plain(text.substr(0, at));
        writer.append(kLineBreak);
        writer.append_plain(text.substr(at + kSoftHyphen.size()));
        return INK_KIT_WORD_TITLE_FIT_TWO_LINES;
    }
    writer.restart();
    writer.append_plain(text);
    return INK_KIT_WORD_TITLE_FIT_SMALL;
}

/* ---- Pages of an answer ---- */

namespace {

constexpr size_t kParagraphBytes = 640; /* a longer paragraph is cut: ink_record.hpp allows no longer card */

/* Lines `text` takes in `width`. */
int line_count(ink_ui_canvas_t *canvas, const char *text, int16_t width, const ink_ui_text_style_t &style) noexcept {
    const int16_t line_height = ink_ui_text_line_height(canvas, style.font);
    return line_height > 0 ? ink_ui_text_measure(canvas, text, width, &style).height / line_height : 0;
}

/* Pages for `lines` lines, at least one. */
constexpr int pages_for(int lines, int lines_per_page) noexcept {
    return std::max(1, (lines + lines_per_page - 1) / lines_per_page);
}

} // namespace

uint8_t ink_kit_text_page(ink_ui_canvas_t *canvas, const char *text, ink_kit_card_text_size_t size, ink_ui_size_t box, uint8_t page,
                          char *out, size_t out_size) {
    if (out != nullptr && out_size > 0) { out[0] = '\0'; }
    if (canvas == nullptr || text == nullptr || std::to_underlying(size) >= kCardTextStyles.size()) { return 1; }
    const ink_ui_text_style_t &style          = kCardTextStyles[std::to_underlying(size)];
    const int                  line_height    = std::max<int>(ink_ui_text_line_height(canvas, style.font), 1);
    const int                  lines_per_page = std::max(1, box.height / line_height);

    static char      s_paragraph[kParagraphBytes + 1]; /* too large for the stack; main task only */
    int              count = 0;
    std::string_view rest{text};
    while (!rest.empty()) {
        const std::string_view paragraph = rest.substr(0, rest.find('\n'));
        rest.remove_prefix(std::min(paragraph.size() + 1, rest.size()));
        TextWriter{s_paragraph, sizeof(s_paragraph)}.append(paragraph);

        const int lines = line_count(canvas, s_paragraph, box.width, style);
        const int pages = pages_for(lines, lines_per_page);
        if (out != nullptr && out_size > 0 && page >= count && page < count + pages) {
            const int   share = (lines + pages - 1) / pages; /* lines on every page but maybe the last */
            const char *start = s_paragraph;
            for (int skipped = count; skipped < page; skipped++) {
                start += ink_ui_text_fit(canvas, start, box.width, &style, static_cast<uint8_t>(share));
            }
            const size_t length = ink_ui_text_fit(canvas, start, box.width, &style, static_cast<uint8_t>(share));
            TextWriter{out, out_size}.append({start, length});
        }
        count += pages;
    }
    return static_cast<uint8_t>(std::clamp(count, 1, UINT8_MAX));
}

/* ---- Components marked @native ---- */

/* `steps` segments over the whole width: 4 px high up to `value`, a 2 x 2 mark at the end of each one after it. */
ink_ui_size_t ink_kit_segment_edit(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_segment_edit_t *props) {
    constexpr int kGap = 2;
    for (int i = 0; i < props->steps; i++) {
        const int left  = rect.x + segment_edge(i, rect.width + kGap, props->steps);
        const int right = rect.x + segment_edge(i + 1, rect.width + kGap, props->steps) - kGap;
        const int start = i < props->value ? left : right - 2;
        ink_ui_fill(canvas, ink_kit_rect(start, rect.y, right, rect.y + (i < props->value ? 4 : 2)), 0, kBlack);
    }
    return {.width = rect.width, .height = 4};
}

/* One mark per page, aligned to the right edge: 4 px high up to the current page, 1 px high after it. */
ink_ui_size_t ink_kit_segment_page(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_segment_page_t *props) {
    const int first = rect.x + rect.width - (props->pages * kPagePitch - (kPagePitch - kPageLength));
    for (int i = 0; i < props->pages; i++) {
        const int left = first + i * kPagePitch;
        ink_ui_fill(canvas, ink_kit_rect(left, rect.y + (i < props->current ? 0 : 3), left + kPageLength, rect.y + 4), 0, kBlack);
    }
    return {.width = rect.width, .height = 4};
}
