/* Generated from Figma: design/figma/snapshot.json; hash: sha256:e680e1bd18d16129 */
/* Design: docs/design/figma-to-code.md */
#include "home_main_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const home_main_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (data->show_count) { ink_kit_home_slot_count(canvas, ink_kit_rect(x0, y0, x0 + 240, y0 + 223), &data->count); }
    if (data->show_message) { ink_kit_home_slot_message(canvas, ink_kit_rect(x0, y0, x0 + 240, y0 + 223), &data->message); }
    if (data->show_word) { ink_kit_home_slot_word(canvas, ink_kit_rect(x0, y0, x0 + 240, y0 + 223), &data->word); }
    for (int i = 0; i < data->apps_count && i < HOME_MAIN_VIEW_APPS_MAX; i++) {
        ink_kit_menu_row(canvas, ink_kit_rect(x0 + 16, y0 + 236 + i * 48, x1 - 16, y0 + 236 + i * 48 + 48), &data->apps[i]);
    }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const home_main_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    if (data->show_count) { ink_kit_home_slot_count(canvas, ink_kit_rect(x0, y0, x0 + 192, y0 + 240), &data->count); }
    if (data->show_message) { ink_kit_home_slot_message(canvas, ink_kit_rect(x0, y0, x0 + 192, y0 + 240), &data->message); }
    if (data->show_word) { ink_kit_home_slot_word(canvas, ink_kit_rect(x0, y0, x0 + 192, y0 + 240), &data->word); }
    for (int i = 0; i < data->apps_count && i < HOME_MAIN_VIEW_APPS_MAX; i++) {
        ink_kit_menu_row(canvas, ink_kit_rect(x0 + 208, y0 + 48 + i * 48, x1 - 16, y0 + 48 + i * 48 + 48), &data->apps[i]);
    }
}

void home_main_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const home_main_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
