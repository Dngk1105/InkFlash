/* Generated from Figma: design/figma/snapshot.json; hash: sha256:592a84b142dc565d */
/* Design: docs/design/figma-to-code.md */
#include "settings_erase_view.gen.h"

static const ink_ui_text_style_t s_sans_16_start      = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_20_bold_start = {.font = &ink_ui_font_sans_20_bold, .align = INK_UI_ALIGN_START, .max_lines = 0};

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_erase_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 64, x1 - 16, y0 + 96), "Xoá hết dữ liệu?", &s_sans_20_bold_start,
                     INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 100, x1 - 16, y0 + 181), "Bộ thẻ và lịch ôn trong máy sẽ mất, không lấy lại được.",
                     &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 200, x0 + 99, y0 + 227), &data->cancel);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 232, x0 + 172, y0 + 259), &data->confirm);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_erase_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 52, x1 - 16, y0 + 84), "Xoá hết dữ liệu?", &s_sans_20_bold_start,
                     INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 86, x1 - 16, y0 + 140), "Bộ thẻ và lịch ôn trong máy sẽ mất, không lấy lại được.",
                     &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 154, x0 + 99, y0 + 181), &data->cancel);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 172, y0 + 213), &data->confirm);
}

void settings_erase_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_erase_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
