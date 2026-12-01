/* Design: docs/design/ui.md */
#pragma once

/* Shared by the .cpp files of ink_ui; other components cannot include this header. */
#include "ink_u8g2.h"
#include "ink_ui.h"

#include <array>
#include <cstdint>
#include <string_view>

namespace ink::ui {

/* ---- Casts ---- */

/* Narrow to int16_t at the point where the C struct field is int16_t; the value is already known to fit. */
constexpr int16_t to_i16(int32_t value) {
    return static_cast<int16_t>(value);
}

/* Narrow to the coordinate type of U8g2 (negative values wrap; callers clip first). */
constexpr u8g2_uint_t to_px(int32_t value) {
    return static_cast<u8g2_uint_t>(value);
}

/* ---- Internal helpers ---- */

/* REVIEW(ui): becomes Canvas::screen()/ready()/apply_solid_paint() when the bodies move. */
/* Drawing backend stored in canvas.priv.screen. */
ink_u8g2_screen_t &ui_screen(ink_ui_canvas_t &canvas);

/* REVIEW(ui): see ui_screen(). */
/* True when draw calls may write pixels: canvas is not NULL and a frame is bound. */
bool ui_ready(const ink_ui_canvas_t *canvas);

/* Brightness of an RGB color using standard coefficients: 0 (black) to 255 (white). */
uint8_t ui_brightness(ink_ui_color_t color);

/* REVIEW(ui): see ui_screen(). */
/* Select the U8g2 draw color for strokes, lines, text and bitmaps: XOR mode -> 2 (invert); brightness below 50 % ->
 * 0 (black, clears the bit); otherwise 1 (white). */
void ui_apply_solid_paint(ink_ui_canvas_t &canvas, ink_ui_paint_t paint);

/* ---- Text layout ---- */

/* Lines kept per layout; text beyond is treated as cut. NOTE: TextLayout lives on the caller's stack. */
constexpr uint8_t kMaxLines = 32;

/* Longest line in bytes, with the NUL; U8g2 takes NUL-terminated strings, so each line is copied to the stack first. */
constexpr size_t kSpanBytes = 256;

/* One line: bytes [start, start + length) of the text, without the space or newline that ended it. */
struct TextLine {
    const char *start;
    uint16_t    length;
    int16_t     width; /* px, in the selected font */

    [[nodiscard]] std::string_view text() const noexcept {
        return {start, length};
    }
};

/* Lines of one text, broken to a width. */
struct TextLayout {
    std::array<TextLine, kMaxLines> items;
    uint8_t                         count;
    bool                            is_cut; /* text continues after the last kept line */

    /** @brief Keep at most `limit` lines (0 = no limit); set is_cut when lines are removed. */
    void keep(uint8_t limit) noexcept;

    /** @return Width of the widest line and total height of all lines; {0, 0} for an empty layout. */
    [[nodiscard]] ink_ui_size_t size(int16_t line_height, int8_t line_gap) const noexcept;
};

/* ---- Canvas ---- */

/**
 * @brief Non-owning view over one ink_ui_canvas_t: the drawing methods behind the C API.
 *
 * Each C API function builds one on the stack, calls one method and drops it; it is never stored, so it must not
 * outlive the struct it wraps. WARN: the struct must not move after init(); U8g2 keeps pointers into it.
 */
class Canvas {
  public:
    explicit Canvas(ink_ui_canvas_t &raw) noexcept : raw_(raw) {
    }

    /* Copying would be harmless (the view holds a reference), but every use is one temporary per call. */
    Canvas(const Canvas &)            = delete;
    Canvas &operator=(const Canvas &) = delete;

    /* ---- State (ink_ui_canvas.cpp) ---- */

    /** @brief Set up the backend for a frame laid out as `info`, seen at `rotation`. */
    [[nodiscard]] ink_ui_error_t init(const ink_display_frame_info_t &info, ink_ui_rotation_t rotation) noexcept;

    /** @brief Bind the frame to draw into; nullptr unbinds. */
    void bind(uint8_t *frame) noexcept;

    /** @return True when a frame is bound. */
    [[nodiscard]] bool ready() const noexcept;

    /** @return The drawable area in canvas coordinates. */
    [[nodiscard]] ink_ui_rect_t bounds() const noexcept;

    /** @brief Limit drawing to `clip` (cut to the bounds). */
    void set_clip(ink_ui_rect_t clip) noexcept;

    /** @return The drawing backend. */
    [[nodiscard]] ink_u8g2_screen_t &screen() noexcept;

    /** @brief Select the U8g2 draw color for strokes, lines, text and bitmaps from `paint`. */
    void apply_solid_paint(ink_ui_paint_t paint) noexcept;

    /* ---- Primitives (ink_ui_canvas.cpp); each does nothing when !ready() or the shape is empty ---- */

    void fill(ink_ui_rect_t rect, uint8_t radius, ink_ui_paint_t paint) noexcept;

    void stroke(ink_ui_rect_t rect, uint8_t thickness, uint8_t radius, ink_ui_paint_t paint) noexcept;

    void line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, ink_ui_paint_t paint) noexcept;

    void bitmap(int16_t x, int16_t y, const ink_ui_bitmap_t &bitmap, ink_ui_paint_t paint) noexcept;

    /* ---- Text (ink_ui_text.cpp) ---- */

    /** @return Height of one line of `font`, px. */
    [[nodiscard]] int16_t text_line_height(const ink_ui_font_t &font) noexcept;

    /** @return Size of `text` broken to `max_width` px in `style`. */
    [[nodiscard]] ink_ui_size_t text_measure(const char *text, int16_t max_width, const ink_ui_text_style_t &style) noexcept;

    /** @return Size of the text drawn into `rect`. */
    ink_ui_size_t text_draw(ink_ui_rect_t rect, const char *text, const ink_ui_text_style_t &style, ink_ui_paint_t paint) noexcept;

  private:
    /* ---- Primitive helpers (ink_ui_canvas.cpp) ---- */

    void set_backend_clip(ink_ui_rect_t area) noexcept;

    void fill_dither(ink_ui_rect_t rect, uint8_t brightness) noexcept;

    void fill_solid(ink_ui_rect_t rect, uint8_t radius) noexcept;

    void draw_pixel(int16_t x, int16_t y) noexcept;

    void draw_hline(int16_t x0, int16_t x1, int16_t y) noexcept;

    void draw_vline(int16_t x, int16_t y0, int16_t y1) noexcept;

    void draw_corner_pixels(int16_t cx0, int16_t cy0, int16_t cx1, int16_t cy1, int16_t dx, int16_t dy) noexcept;

    void stroke_ring(ink_ui_rect_t ring, uint8_t radius) noexcept;

    void draw_clipped_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1) noexcept;

    void draw_thick_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness) noexcept;

    void draw_mask(int16_t x, int16_t y, const ink_ui_bitmap_t &bitmap) noexcept;

    /* ---- Text helpers (ink_ui_text.cpp) ---- */

    /** @return Width in px of a UTF-8 span in the selected font; INT16_MAX for a span too long for one line buffer. */
    [[nodiscard]] int16_t measure_span(std::string_view text) noexcept;

    /** @brief Select `font` in the backend: transparent glyph background, y = top of the line. */
    void select_font(const ink_ui_font_t &font) noexcept;

    /** @return Height of one line of the selected font, px: ascent plus descent. */
    [[nodiscard]] int16_t font_line_height() noexcept;

    /** @return `text` broken into lines no wider than `max_width` px in the selected font. */
    [[nodiscard]] TextLayout break_lines(const char *text, int16_t max_width) noexcept;

    /** @return `last` shortened until it plus the ellipsis fits `max_width`; its width includes the ellipsis. */
    [[nodiscard]] TextLine with_ellipsis(const TextLine &last, int16_t max_width) noexcept;

    /** @brief Draw one line with its top at `top`, placed in [left, left + width) by `align`; append the ellipsis if set. */
    void draw_line(const TextLine &line, int16_t left, int16_t width, int16_t top, ink_ui_align_t align, bool with_ellipsis) noexcept;

    ink_ui_canvas_t &raw_;
};

} // namespace ink::ui
