/* Design: docs/design/ui.md */
#pragma once

/* Shared by the .cpp files of ink_ui; other components cannot include this header. */
#include "ink_u8g2.h"
#include "ink_ui.h"

#include <cstdint>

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

/* Drawing backend stored in canvas.priv.screen. */
ink_u8g2_screen_t &ui_screen(ink_ui_canvas_t &canvas);

/* True when draw calls may write pixels: canvas is not NULL and a frame is bound. */
bool ui_ready(const ink_ui_canvas_t *canvas);

/* Brightness of an RGB color using standard coefficients: 0 (black) to 255 (white). */
uint8_t ui_brightness(ink_ui_color_t color);

/* Select the U8g2 draw color for strokes, lines, text and bitmaps: XOR mode -> 2 (invert); brightness below 50 % ->
 * 0 (black, clears the bit); otherwise 1 (white). */
void ui_apply_solid_paint(ink_ui_canvas_t &canvas, ink_ui_paint_t paint);

} // namespace ink::ui
