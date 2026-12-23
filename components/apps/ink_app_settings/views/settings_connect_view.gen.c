/* Generated from Figma: design/figma/snapshot.json; hash: sha256:480df858f46ec326 */
/* Design: docs/design/figma-to-code.md */
#include "settings_connect_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_connect_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    for (int i = 0; i < data->rows_count && i < SETTINGS_CONNECT_VIEW_ROWS_MAX; i++) {
        ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, y0 + 44 + i * 48, x1 - 16, y0 + 44 + i * 48 + 48), &data->rows[i]);
    }
    if (data->show_progress) { ink_kit_segment_edit(canvas, ink_kit_rect(x0 + 16, y0 + 181, x1 - 16, y0 + 185), &data->progress); }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 193, x1 - 16, y0 + 194), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->infos_count && i < SETTINGS_CONNECT_VIEW_INFOS_MAX; i++) {
        ink_kit_info_row(canvas, ink_kit_rect(x0 + 16, y0 + 199 + i * 26, x1 - 16, y0 + 199 + i * 26 + 26), &data->infos[i]);
    }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_connect_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    for (int i = 0; i < data->rows_count && i < SETTINGS_CONNECT_VIEW_ROWS_MAX; i++) {
        ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, y0 + 44 + i * 48, x1 - 16, y0 + 44 + i * 48 + 48), &data->rows[i]);
    }
    if (data->show_progress) { ink_kit_segment_edit(canvas, ink_kit_rect(x0 + 16, y0 + 181, x1 - 16, y0 + 185), &data->progress); }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 193, x1 - 16, y0 + 194), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->infos_count && i < SETTINGS_CONNECT_VIEW_INFOS_MAX; i++) {
        ink_kit_info_row(canvas, ink_kit_rect(x0 + 16, y0 + 199 + i * 26, x1 - 16, y0 + 199 + i * 26 + 26), &data->infos[i]);
    }
}

void settings_connect_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_connect_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
