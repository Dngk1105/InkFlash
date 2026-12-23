/* Generated from Figma: design/figma/snapshot.json; hash: sha256:7f9d92d557aaa8dd */
/* Design: docs/design/figma-to-code.md */
#include "ink_kit_message_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_message_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_message(canvas, ink_kit_rect(x0 + 16, y0 + 104, x0 + 224, y0 + 236), &data->message);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_message_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_message(canvas, ink_kit_rect(x0 + 16, y0 + 64, x0 + 224, y0 + 196), &data->message);
}

void ink_kit_message_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_message_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
