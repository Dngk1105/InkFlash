/* Generated from Figma: design/figma/snapshot.json; hash: sha256:1baa55857b803f0d */
/* Design: docs/design/figma-to-code.md */
#include "flashcard_summary_view.gen.h"

static const ink_ui_text_style_t s_sans_16_start = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0};

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_summary_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 56, x0 + 138, y0 + 114), &data->total);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 120, x1 - 16, y0 + 121), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->stats_count && i < FLASHCARD_SUMMARY_VIEW_STATS_MAX; i++) {
        ink_kit_stat(canvas, ink_kit_rect(x0 + 16 + i * 52, y0 + 128, x0 + 16 + i * 52 + 64, y0 + 176), &data->stats[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 182, x1 - 16, y0 + 183), 0, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 192, x0 + 224, y0 + 219), data->next, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 226, x0 + 111, y0 + 253), &data->hint);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_summary_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 56, x0 + 138, y0 + 114), &data->total);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 120, x1 - 16, y0 + 121), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->stats_count && i < FLASHCARD_SUMMARY_VIEW_STATS_MAX; i++) {
        ink_kit_stat(canvas, ink_kit_rect(x0 + 16 + i * 88, y0 + 128, x0 + 16 + i * 88 + 64, y0 + 176), &data->stats[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 182, x1 - 16, y0 + 183), 0, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 186, x0 + 176, y0 + 213), data->next, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 200, y0 + 186, x0 + 295, y0 + 213), &data->hint);
}

void flashcard_summary_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_summary_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
