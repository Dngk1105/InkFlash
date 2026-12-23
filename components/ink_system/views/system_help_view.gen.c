/* Generated from Figma: design/figma/snapshot.json; hash: sha256:1046607a9fc7cd59 */
/* Design: docs/design/figma-to-code.md */
#include "system_help_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_help_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    {
        int at0 = y0 + 52;
        for (int i = 0; i < data->first_count && i < SYSTEM_HELP_VIEW_FIRST_MAX; i++) {
            ink_kit_help_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 40, x1 - 16, at0 + i * 40 + 36), &data->first[i]);
        }
        at0 += data->first_count * 40;
        for (int i = 0; i < data->second_count && i < SYSTEM_HELP_VIEW_SECOND_MAX; i++) {
            ink_kit_help_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 40, x1 - 16, at0 + i * 40 + 36), &data->second[i]);
        }
    }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_help_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    for (int i = 0; i < data->first_count && i < SYSTEM_HELP_VIEW_FIRST_MAX; i++) {
        ink_kit_help_row(canvas, ink_kit_rect(x0 + 16, y0 + 48 + i * 44, x0 + 183, y0 + 48 + i * 44 + 36), &data->first[i]);
    }
    for (int i = 0; i < data->second_count && i < SYSTEM_HELP_VIEW_SECOND_MAX; i++) {
        ink_kit_help_row(canvas, ink_kit_rect(x0 + 200, y0 + 48 + i * 44, x0 + 367, y0 + 48 + i * 44 + 36), &data->second[i]);
    }
}

void system_help_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_help_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
