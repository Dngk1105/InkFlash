/* Design: docs/design/ui.md */
#include "ink_ui_internal.hpp"

#include <algorithm>
#include <array>
#include <cstdlib>

using namespace ink::ui;

static_assert(sizeof(ink_u8g2_screen_t) <= INK_UI_CANVAS_SCREEN_BYTES, "raise INK_UI_CANVAS_SCREEN_BYTES");

/* ---- Leaf functions ---- */

namespace {

constexpr std::array<std::array<uint8_t, 4>, 4> BAYER_4X4 = {
    {
     {0, 8, 2, 10},
     {12, 4, 14, 6},
     {3, 11, 1, 9},
     {15, 7, 13, 5},
     }
};

/* Common area of two rects; empty (width or height 0) when they do not overlap. */
ink_ui_rect_t rect_intersect(ink_ui_rect_t a, ink_ui_rect_t b) {
    if (a.width <= 0 || a.height <= 0 || b.width <= 0 || b.height <= 0) { return {}; }
    const int16_t x0 = std::max(a.x, b.x);
    const int16_t y0 = std::max(a.y, b.y);
    const int16_t x1 = std::min(to_i16(a.x + a.width), to_i16(b.x + b.width));
    const int16_t y1 = std::min(to_i16(a.y + a.height), to_i16(b.y + b.height));
    if (x1 <= x0 || y1 <= y0) { return {}; }
    return {.x = x0, .y = y0, .width = to_i16(x1 - x0), .height = to_i16(y1 - y0)};
}

/* True when width or height is <= 0. */
bool rect_is_empty(ink_ui_rect_t rect) {
    return rect.width <= 0 || rect.height <= 0;
}

/* True when `value` lies in [start, start + length). */
bool in_range(int value, int start, int length) {
    return value >= start && value < start + length;
}

/* Largest corner radius `rect` can hold; each half side is narrowed to uint8_t before the smaller one is taken. */
uint8_t max_corner_radius(ink_ui_rect_t rect) {
    return std::min(static_cast<uint8_t>(rect.width / 2 - 1), static_cast<uint8_t>(rect.height / 2 - 1));
}

/* True when the paint is COPY mode with a brightness strictly between black (0) and white (255). */
bool paint_is_dithered(ink_ui_paint_t paint) {
    if (paint.mode != INK_UI_PAINT_MODE_COPY) { return false; }
    const uint8_t b = ui_brightness(paint.color);
    return b > 0 && b < 255;
}

/* Cohen-Sutherland region code of (x, y) against the clip box: 1 left, 2 right, 4 above, 8 below. */
uint8_t outcode(int32_t x, int32_t y, int32_t xmin, int32_t xmax, int32_t ymin, int32_t ymax) {
    return static_cast<uint8_t>((x < xmin ? 1 : 0) | (x > xmax ? 2 : 0) | (y < ymin ? 4 : 0) | (y > ymax ? 8 : 0));
}

/* True when bitmap has data, a non-zero size and format MASK1. */
bool bitmap_is_valid(const ink_ui_bitmap_t &bitmap) {
    return bitmap.data != nullptr && bitmap.width > 0 && bitmap.height > 0 && bitmap.format == INK_UI_BITMAP_FORMAT_MASK1;
}

} // namespace

/* ---- Shared and Canvas methods ---- */

namespace ink::ui {

uint8_t ui_brightness(ink_ui_color_t color) {
    const uint32_t b =
        (static_cast<uint32_t>(color.red) * 77 + static_cast<uint32_t>(color.green) * 150 + static_cast<uint32_t>(color.blue) * 29) >> 8;
    return static_cast<uint8_t>(std::min<uint32_t>(b, 255));
}

/* Set the U8g2 clip window to `area`; `area` lies inside the canvas bounds and is not empty. */
void Canvas::set_backend_clip(ink_ui_rect_t area) noexcept {
    u8g2_SetClipWindow(&screen().u8g2, to_px(area.x), to_px(area.y), to_px(area.x + area.width), to_px(area.y + area.height));
}

/* Fill `rect` (clipped to the canvas bounds) with a 4 × 4 ordered dither of `brightness`: the share of white pixels
 * grows with brightness, the pattern is anchored at the canvas origin so neighboring fills line up. */
void Canvas::fill_dither(ink_ui_rect_t rect, uint8_t brightness) noexcept {
    const ink_ui_rect_t area = rect_intersect(rect, bounds());
    if (rect_is_empty(area)) { return; }

    u8g2_t *u8g2 = &screen().u8g2;
    for (int16_t y = area.y; y < area.y + area.height; y++) {
        for (int16_t x = area.x; x < area.x + area.width; x++) {
            const uint8_t threshold = static_cast<uint8_t>(BAYER_4X4[y & 3][x & 3] * 16 + 8);
            u8g2_SetDrawColor(u8g2, brightness > threshold ? 1 : 0);
            u8g2_DrawPixel(u8g2, to_px(x), to_px(y));
        }
    }
}

/* Fill `rect` (clipped to the canvas bounds) in the current draw color; rounded corners when radius > 0. The radius
 * is cut to what the rect can hold. */
void Canvas::fill_solid(ink_ui_rect_t rect, uint8_t radius) noexcept {
    const ink_ui_rect_t area = rect_intersect(rect, bounds());
    if (rect_is_empty(area)) { return; }

    const uint8_t r    = (area.width < 2 || area.height < 2) ? 0 : std::min(radius, max_corner_radius(area));
    u8g2_t       *u8g2 = &screen().u8g2;
    if (r > 0) {
        u8g2_DrawRBox(u8g2, to_px(area.x), to_px(area.y), to_px(area.width), to_px(area.height), r);
    } else {
        u8g2_DrawBox(u8g2, to_px(area.x), to_px(area.y), to_px(area.width), to_px(area.height));
    }
}

/* Draw one pixel in the current draw color; ignored when outside bounds. */
void Canvas::draw_pixel(int16_t x, int16_t y) noexcept {
    const ink_ui_rect_t area = bounds();
    if (!in_range(x, area.x, area.width) || !in_range(y, area.y, area.height)) { return; }
    u8g2_DrawPixel(&screen().u8g2, to_px(x), to_px(y));
}

/* Draw a horizontal line clipped to bounds in the current draw color. */
void Canvas::draw_hline(int16_t x0, int16_t x1, int16_t y) noexcept {
    if (x1 < x0) { return; }
    const ink_ui_rect_t area = bounds();
    if (!in_range(y, area.y, area.height)) { return; }
    x0 = std::max(x0, area.x);
    x1 = std::min(x1, to_i16(area.x + area.width - 1));
    if (x0 <= x1) { u8g2_DrawHLine(&screen().u8g2, to_px(x0), to_px(y), to_px(x1 - x0 + 1)); }
}

/* Draw a vertical line clipped to bounds in the current draw color. */
void Canvas::draw_vline(int16_t x, int16_t y0, int16_t y1) noexcept {
    if (y1 < y0) { return; }
    const ink_ui_rect_t area = bounds();
    if (!in_range(x, area.x, area.width)) { return; }
    y0 = std::max(y0, area.y);
    y1 = std::min(y1, to_i16(area.y + area.height - 1));
    if (y0 <= y1) { u8g2_DrawVLine(&screen().u8g2, to_px(x), to_px(y0), to_px(y1 - y0 + 1)); }
}

/* Draw the 8 symmetric corner pixels of rounded corners for stroke_ring(). */
void Canvas::draw_corner_pixels(int16_t cx0, int16_t cy0, int16_t cx1, int16_t cy1, int16_t dx, int16_t dy) noexcept {
    draw_pixel(to_i16(cx1 + dx), to_i16(cy0 - dy));
    draw_pixel(to_i16(cx0 - dx), to_i16(cy0 - dy));
    draw_pixel(to_i16(cx1 + dx), to_i16(cy1 + dy));
    draw_pixel(to_i16(cx0 - dx), to_i16(cy1 + dy));
    if (dx != dy) {
        draw_pixel(to_i16(cx1 + dy), to_i16(cy0 - dx));
        draw_pixel(to_i16(cx0 - dy), to_i16(cy0 - dx));
        draw_pixel(to_i16(cx1 + dy), to_i16(cy1 + dx));
        draw_pixel(to_i16(cx0 - dy), to_i16(cy1 + dx));
    }
}

/* Draw a 1 px outline on the edge of `ring` in the current draw color; rounded corners when radius > 0. No pixel
 * is drawn twice, so XOR leaves no gap. */
void Canvas::stroke_ring(ink_ui_rect_t ring, uint8_t radius) noexcept {
    if (rect_is_empty(ring)) { return; }
    const int16_t right  = to_i16(ring.x + ring.width - 1);
    const int16_t bottom = to_i16(ring.y + ring.height - 1);
    if (ring.width == 1) {
        draw_vline(ring.x, ring.y, bottom);
        return;
    }
    if (ring.height == 1) {
        draw_hline(ring.x, right, ring.y);
        return;
    }

    const uint8_t r = std::min(radius, max_corner_radius(ring));
    if (r == 0) {
        draw_hline(ring.x, right, ring.y);
        draw_hline(ring.x, right, bottom);
        if (ring.height > 2) {
            draw_vline(ring.x, to_i16(ring.y + 1), to_i16(bottom - 1));
            draw_vline(right, to_i16(ring.y + 1), to_i16(bottom - 1));
        }
        return;
    }

    const int16_t cx0 = to_i16(ring.x + r);
    const int16_t cy0 = to_i16(ring.y + r);
    const int16_t cx1 = to_i16(right - r);
    const int16_t cy1 = to_i16(bottom - r);

    draw_hline(to_i16(cx0 + 1), to_i16(cx1 - 1), ring.y);
    draw_hline(to_i16(cx0 + 1), to_i16(cx1 - 1), bottom);
    draw_vline(ring.x, to_i16(cy0 + 1), to_i16(cy1 - 1));
    draw_vline(right, to_i16(cy0 + 1), to_i16(cy1 - 1));

    /* Midpoint circle: dx, dy walk one octant of the corner arc. */
    int16_t f     = to_i16(1 - r);
    int16_t ddF_x = 1;
    int16_t ddF_y = to_i16(-2 * r);
    int16_t dx    = 0;
    int16_t dy    = r;

    draw_corner_pixels(cx0, cy0, cx1, cy1, dx, dy);
    while (dx < dy) {
        if (f >= 0) {
            dy--;
            ddF_y += 2;
            f += ddF_y;
        }
        dx++;
        ddF_x += 2;
        f += ddF_x;
        draw_corner_pixels(cx0, cy0, cx1, cy1, dx, dy);
    }
}

/* Clip segment (x0, y0)-(x1, y1) to canvas bounds using Cohen-Sutherland and draw with U8g2. */
void Canvas::draw_clipped_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1) noexcept {
    const ink_ui_rect_t area = bounds();
    if (rect_is_empty(area)) { return; }
    const int16_t xmin = area.x;
    const int16_t xmax = to_i16(area.x + area.width - 1);
    const int16_t ymin = area.y;
    const int16_t ymax = to_i16(area.y + area.height - 1);

    int32_t px0 = x0, py0 = y0, px1 = x1, py1 = y1;
    while (true) {
        const uint8_t c0 = outcode(px0, py0, xmin, xmax, ymin, ymax);
        const uint8_t c1 = outcode(px1, py1, xmin, xmax, ymin, ymax);
        if ((c0 | c1) == 0) {
            u8g2_DrawLine(&screen().u8g2, to_px(px0), to_px(py0), to_px(px1), to_px(py1));
            return;
        }
        if ((c0 & c1) != 0) { return; }
        const uint8_t c  = c0 != 0 ? c0 : c1;
        int32_t       nx = 0, ny = 0;
        if ((c & 8) != 0) {
            nx = px0 + (px1 - px0) * (ymax - py0) / (py1 - py0);
            ny = ymax;
        } else if ((c & 4) != 0) {
            nx = px0 + (px1 - px0) * (ymin - py0) / (py1 - py0);
            ny = ymin;
        } else if ((c & 2) != 0) {
            ny = py0 + (py1 - py0) * (xmax - px0) / (px1 - px0);
            nx = xmax;
        } else if ((c & 1) != 0) {
            ny = py0 + (py1 - py0) * (xmin - px0) / (px1 - px0);
            nx = xmin;
        }
        if (c == c0) {
            px0 = nx;
            py0 = ny;
        } else {
            px1 = nx;
            py1 = ny;
        }
    }
}

/* Draw a line of `thickness` px centered on the segment (x0, y0)-(x1, y1) in the current draw color. */
void Canvas::draw_thick_line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness) noexcept {
    if (thickness == 0) { return; }
    const int16_t dx      = to_i16(std::abs(x1 - x0)); /* int16_t wrap kept: a span over 32767 px compares as negative */
    const int16_t dy      = to_i16(std::abs(y1 - y0));
    const int16_t start_d = to_i16(-(thickness / 2));
    for (uint8_t i = 0; i < thickness; i++) {
        const int16_t d = to_i16(start_d + i);
        if (dx >= dy) {
            draw_clipped_line(x0, to_i16(y0 + d), x1, to_i16(y1 + d));
        } else {
            draw_clipped_line(to_i16(x0 + d), y0, to_i16(x1 + d), y1);
        }
    }
}

/* Draw every 1 bit of a MASK1 bitmap in the current draw color with its top left corner at (x, y); 0 bits and
 * pixels outside the canvas are skipped. */
void Canvas::draw_mask(int16_t x, int16_t y, const ink_ui_bitmap_t &bitmap) noexcept {
    const ink_ui_rect_t area       = bounds();
    const size_t        row_stride = (static_cast<size_t>(bitmap.width) + 7) / 8;
    for (uint16_t r = 0; r < bitmap.height; r++) {
        const int16_t py = to_i16(y + r);
        if (!in_range(py, area.y, area.height)) { continue; }
        const uint8_t *row_data = bitmap.data + static_cast<size_t>(r) * row_stride;
        for (uint16_t c = 0; c < bitmap.width; c++) {
            const int16_t px = to_i16(x + c);
            if (!in_range(px, area.x, area.width)) { continue; }
            if ((row_data[c / 8] & (0x80 >> (c % 8))) != 0) { u8g2_DrawPixel(&screen().u8g2, to_px(px), to_px(py)); }
        }
    }
}

ink_ui_error_t Canvas::init(const ink_display_frame_info_t &info, ink_ui_rotation_t rotation) noexcept {
    if (info.width == 0 || info.height == 0 || rotation > INK_UI_ROTATION_270) { return INK_UI_ERROR_ARGUMENT; }
    /* EXTEND(ui): gray and color pixel formats need their own drawing backend behind this API. */
    if (info.format != INK_DISPLAY_PIXEL_FORMAT_K1) { return INK_UI_ERROR_FORMAT; }
    raw_.priv.info     = info;
    raw_.priv.rotation = rotation;
    raw_.priv.frame    = nullptr;
    if (!ink_u8g2_screen_init(&screen(), info.width, info.height, static_cast<uint8_t>(rotation))) { return INK_UI_ERROR_FORMAT; }
    /* U8g2 rounds the screen up to whole 8 px tiles and clips to that by default; text relies on the clip, so a side
     * that is not a multiple of 8 would draw past the end of the frame. */
    set_clip({});
    return INK_UI_OK;
}

void Canvas::bind(uint8_t *frame) noexcept {
    raw_.priv.frame            = frame;
    screen().u8g2.tile_buf_ptr = frame;
}

bool Canvas::ready() const noexcept {
    return raw_.priv.frame != nullptr;
}

ink_ui_rect_t Canvas::bounds() const noexcept {
    const bool    sideways = raw_.priv.rotation == INK_UI_ROTATION_90 || raw_.priv.rotation == INK_UI_ROTATION_270;
    ink_ui_rect_t area{};
    area.width  = to_i16(sideways ? raw_.priv.info.height : raw_.priv.info.width);
    area.height = to_i16(sideways ? raw_.priv.info.width : raw_.priv.info.height);
    return area;
}

void Canvas::set_clip(ink_ui_rect_t clip) noexcept {
    const ink_ui_rect_t area    = bounds();
    ink_ui_rect_t       clamped = rect_intersect(clip, area);
    if (rect_is_empty(clamped)) { clamped = area; }
    set_backend_clip(clamped);
}

ink_u8g2_screen_t &Canvas::screen() noexcept {
    return *reinterpret_cast<ink_u8g2_screen_t *>(raw_.priv.screen);
}

void Canvas::apply_solid_paint(ink_ui_paint_t paint) noexcept {
    uint8_t color = 2;
    if (paint.mode != INK_UI_PAINT_MODE_XOR) { color = ui_brightness(paint.color) < 128 ? 0 : 1; }
    u8g2_SetDrawColor(&screen().u8g2, color);
}

void Canvas::fill(ink_ui_rect_t rect, uint8_t radius, ink_ui_paint_t paint) noexcept {
    if (!ready() || rect_is_empty(rect)) { return; }
    if (paint_is_dithered(paint)) {
        /* TODO(ui): rounded corners for dithered fills. */
        fill_dither(rect, ui_brightness(paint.color));
        return;
    }
    apply_solid_paint(paint);
    fill_solid(rect, radius);
}

void Canvas::stroke(ink_ui_rect_t rect, uint8_t thickness, uint8_t radius, ink_ui_paint_t paint) noexcept {
    if (!ready() || rect_is_empty(rect)) { return; }
    apply_solid_paint(paint);
    for (uint8_t depth = 0; depth < thickness; depth++) {
        const ink_ui_rect_t ring = ink_ui_rect_inset(rect, depth, depth);
        if (rect_is_empty(ring)) { break; }
        stroke_ring(ring, static_cast<uint8_t>(std::max(radius - depth, 0)));
    }
}

void Canvas::line(int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, ink_ui_paint_t paint) noexcept {
    if (!ready() || thickness == 0) { return; }
    apply_solid_paint(paint);
    draw_thick_line(x0, y0, x1, y1, thickness);
}

void Canvas::bitmap(int16_t x, int16_t y, const ink_ui_bitmap_t &bitmap, ink_ui_paint_t paint) noexcept {
    if (!ready() || !bitmap_is_valid(bitmap)) { return; }
    apply_solid_paint(paint);
    draw_mask(x, y, bitmap);
}

} // namespace ink::ui

/* ---- Canvas C facade ---- */

ink_ui_error_t ink_ui_canvas_init(ink_ui_canvas_t *canvas, const ink_display_frame_info_t *info, ink_ui_rotation_t rotation) {
    if (canvas == nullptr || info == nullptr) { return INK_UI_ERROR_ARGUMENT; }
    return Canvas(*canvas).init(*info, rotation);
}

void ink_ui_canvas_bind(ink_ui_canvas_t *canvas, uint8_t *frame) {
    if (canvas == nullptr) { return; }
    Canvas(*canvas).bind(frame);
}

ink_ui_rect_t ink_ui_canvas_bounds(const ink_ui_canvas_t *canvas) {
    if (canvas == nullptr) { return {}; }
    return Canvas(*const_cast<ink_ui_canvas_t *>(canvas)).bounds();
}

void ink_ui_canvas_set_clip(ink_ui_canvas_t *canvas, ink_ui_rect_t clip) {
    if (canvas == nullptr) { return; }
    Canvas(*canvas).set_clip(clip);
}

uint8_t *ink_ui_canvas_frame(const ink_ui_canvas_t *canvas, ink_display_frame_info_t *out_info) {
    if (canvas == nullptr) { return nullptr; }
    if (out_info != nullptr) { *out_info = canvas->priv.info; }
    return canvas->priv.frame;
}

/* ---- Primitives C facade ---- */

void ink_ui_fill(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, uint8_t radius, ink_ui_paint_t paint) {
    if (canvas == nullptr) { return; }
    Canvas(*canvas).fill(rect, radius, paint);
}

void ink_ui_stroke(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, uint8_t thickness, uint8_t radius, ink_ui_paint_t paint) {
    if (canvas == nullptr) { return; }
    Canvas(*canvas).stroke(rect, thickness, radius, paint);
}

void ink_ui_line(ink_ui_canvas_t *canvas, int16_t x0, int16_t y0, int16_t x1, int16_t y1, uint8_t thickness, ink_ui_paint_t paint) {
    if (canvas == nullptr) { return; }
    Canvas(*canvas).line(x0, y0, x1, y1, thickness, paint);
}

void ink_ui_bitmap(ink_ui_canvas_t *canvas, int16_t x, int16_t y, const ink_ui_bitmap_t *bitmap, ink_ui_paint_t paint) {
    if (canvas == nullptr || bitmap == nullptr) { return; }
    Canvas(*canvas).bitmap(x, y, *bitmap, paint);
}
