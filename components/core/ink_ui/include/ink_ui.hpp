/* Design: docs/design/ui.md */
#pragma once

/*
 * Public C++23 view over ink_ui.h for hand-written C++ drawing code (components/ink_system, components/apps).
 * Views *.gen.c keep the C API. No U8g2 and no internal header here.
 */
#include "ink_ui.h"

#include <cstdint>

namespace ink {

/**
 * @brief Non-owning view over one ink_ui_canvas_t: the drawing functions of ink_ui.h as methods.
 *
 * Every method forwards to the C function of the same name. Keep it short-lived (a local or a member of the code that
 * owns the canvas struct); it holds a reference and must not outlive the struct. WARN: the struct must not move after
 * init(); U8g2 keeps pointers into it.
 * @par Called from
 * Main task.
 */
class Canvas {
  public:
    explicit constexpr Canvas(ink_ui_canvas_t &raw) noexcept : raw_(raw) {
    }

    /* A view is cheap to create from the struct; copies would only hide who owns the canvas. */
    Canvas(const Canvas &)            = delete;
    Canvas &operator=(const Canvas &) = delete;

    /** @brief The wrapped C canvas, for C views (`<view>_draw(&canvas.raw(), ...)`) and ink::FrameLease. */
    [[nodiscard]] ink_ui_canvas_t &raw() noexcept {
        return raw_;
    }

    /** @brief The wrapped C canvas, read only. */
    [[nodiscard]] const ink_ui_canvas_t &raw() const noexcept {
        return raw_;
    }

    /** @brief Set up the canvas for frames described by `info`. See ink_ui_canvas_init(). */
    [[nodiscard]] ink_ui_error_t init(const ink_display_frame_info_t &info, ink_ui_rotation_t rotation) noexcept {
        return ink_ui_canvas_init(&raw_, &info, rotation);
    }

    /** @brief Bind the canvas to `frame`; nullptr unbinds. See ink_ui_canvas_bind(). */
    void bind(uint8_t *frame) noexcept {
        ink_ui_canvas_bind(&raw_, frame);
    }

    /** @brief Whole drawable area after rotation. See ink_ui_canvas_bounds(). */
    [[nodiscard]] ink_ui_rect_t bounds() const noexcept {
        return ink_ui_canvas_bounds(&raw_);
    }

    /** @brief Limit drawing to `clip`. See ink_ui_canvas_set_clip(). */
    void set_clip(ink_ui_rect_t clip) noexcept {
        ink_ui_canvas_set_clip(&raw_, clip);
    }

    /** @brief Fill a rectangle. See ink_ui_fill(). */
    void fill(ink_ui_rect_t rect, uint8_t radius, ink_ui_paint_t paint) noexcept {
        ink_ui_fill(&raw_, rect, radius, paint);
    }

    /** @brief Draw the outline of a rectangle. See ink_ui_stroke(). */
    void stroke(ink_ui_rect_t rect, uint8_t thickness, uint8_t radius, ink_ui_paint_t paint) noexcept {
        ink_ui_stroke(&raw_, rect, thickness, radius, paint);
    }

    /** @brief Draw a straight line between two points. See ink_ui_line(). */
    void line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, ink_ui_paint_t paint) noexcept {
        ink_ui_line(&raw_, x0, y0, x1, y1, thickness, paint);
    }

    /** @brief Draw a bitmap with its top left corner at (x, y). See ink_ui_bitmap(). */
    void bitmap(int16_t x, int16_t y, const ink_ui_bitmap_t &bitmap, ink_ui_paint_t paint) noexcept {
        ink_ui_bitmap(&raw_, x, y, &bitmap, paint);
    }

    /** @brief Line height of `font`, px. See ink_ui_text_line_height(). */
    [[nodiscard]] int16_t text_line_height(const ink_ui_font_t &font) noexcept {
        return ink_ui_text_line_height(&raw_, &font);
    }

    /** @brief Size of `text` laid out in `max_width`, without drawing. See ink_ui_text_measure(). */
    [[nodiscard]] ink_ui_size_t text_measure(const char *text, int16_t max_width, const ink_ui_text_style_t &style) noexcept {
        return ink_ui_text_measure(&raw_, text, max_width, &style);
    }

    /** @brief Bytes of `text` taken by its first `lines` lines. See ink_ui_text_fit(). */
    [[nodiscard]] size_t text_fit(const char *text, int16_t max_width, const ink_ui_text_style_t &style, uint8_t lines) noexcept {
        return ink_ui_text_fit(&raw_, text, max_width, &style, lines);
    }

    /** @brief Draw text inside `rect`; returns the size drawn. See ink_ui_text_draw(). */
    ink_ui_size_t text_draw(ink_ui_rect_t rect, const char *text, const ink_ui_text_style_t &style, ink_ui_paint_t paint) noexcept {
        return ink_ui_text_draw(&raw_, rect, text, &style, paint);
    }

  private:
    ink_ui_canvas_t &raw_;
};

/** @brief Shrink `rect` by `horizontal` and `vertical` px per side. See ink_ui_rect_inset(). */
[[nodiscard]] inline ink_ui_rect_t rect_inset(ink_ui_rect_t rect, int16_t horizontal, int16_t vertical) noexcept {
    return ink_ui_rect_inset(rect, horizontal, vertical);
}

/** @brief Place a box of `size` inside `outer`. See ink_ui_rect_align(). */
[[nodiscard]] inline ink_ui_rect_t rect_align(ink_ui_rect_t outer, ink_ui_size_t size, ink_ui_align_t horizontal,
                                              ink_ui_align_t vertical) noexcept {
    return ink_ui_rect_align(outer, size, horizontal, vertical);
}

} // namespace ink
