/* Generated from Figma: design/figma/snapshot.json; hash: sha256:5b141294f5ecccd0 */
/* Design: docs/design/figma-to-code.md */
#include "settings_device_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_device_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    for (int i = 0; i < data->infos_count && i < SETTINGS_DEVICE_VIEW_INFOS_MAX; i++) {
        ink_kit_info_row(canvas, ink_kit_rect(x0 + 16, y0 + 46 + i * 26, x1 - 16, y0 + 46 + i * 26 + 26), &data->infos[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 182, x1 - 16, y0 + 183), 0, INK_UI_PAINT_BLACK);
    ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, y0 + 186, x1 - 16, y0 + 234), &data->erase);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_device_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    for (int i = 0; i < data->infos_count && i < SETTINGS_DEVICE_VIEW_INFOS_MAX; i++) {
        ink_kit_info_row(canvas, ink_kit_rect(x0 + 16, y0 + 46 + i * 26, x1 - 16, y0 + 46 + i * 26 + 26), &data->infos[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 182, x1 - 16, y0 + 183), 0, INK_UI_PAINT_BLACK);
    ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, y0 + 186, x1 - 16, y0 + 234), &data->erase);
}

void settings_device_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_device_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
