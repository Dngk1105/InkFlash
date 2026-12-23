/* Generated from Figma: design/figma/snapshot.json; hash: sha256:eccaa82ec0ed15a6 */
/* Design: docs/design/figma-to-code.md */
#include "settings_gestures_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_gestures_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    {
        int at0 = y0 + 44;
        for (int i = 0; i < data->gestures_count && i < SETTINGS_GESTURES_VIEW_GESTURES_MAX; i++) {
            ink_kit_gesture_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 48, x1 - 16, at0 + i * 48 + 48), &data->gestures[i]);
        }
        at0 += data->gestures_count * 48;
        for (int i = 0; i < data->options_count && i < SETTINGS_GESTURES_VIEW_OPTIONS_MAX; i++) {
            ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 48, x1 - 16, at0 + i * 48 + 48), &data->options[i]);
        }
    }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_gestures_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    {
        int at0 = y0 + 44;
        for (int i = 0; i < data->gestures_count && i < SETTINGS_GESTURES_VIEW_GESTURES_MAX; i++) {
            ink_kit_gesture_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 48, x1 - 16, at0 + i * 48 + 48), &data->gestures[i]);
        }
        at0 += data->gestures_count * 48;
        for (int i = 0; i < data->options_count && i < SETTINGS_GESTURES_VIEW_OPTIONS_MAX; i++) {
            ink_kit_list_row(canvas, ink_kit_rect(x0 + 16, at0 + i * 48, x1 - 16, at0 + i * 48 + 48), &data->options[i]);
        }
    }
}

void settings_gestures_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_gestures_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
