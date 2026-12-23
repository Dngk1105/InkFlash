/* Generated from Figma: design/figma/snapshot.json; hash: sha256:1fa1f7d81355d22a */
/* Design: docs/design/figma-to-code.md */
#include "flashcard_deck_view.gen.h"

static const ink_ui_text_style_t s_sans_12_start = {.font = &ink_ui_font_sans_12, .align = INK_UI_ALIGN_START, .max_lines = 0};

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_deck_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 60, x0 + 219, y0 + 118), &data->due);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 128, x1 - 16, y0 + 129), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->stats_count && i < FLASHCARD_DECK_VIEW_STATS_MAX; i++) {
        ink_kit_stat(canvas, ink_kit_rect(x0 + 16 + i * 72, y0 + 136, x0 + 16 + i * 72 + 64, y0 + 184), &data->stats[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 190, x1 - 16, y0 + 191), 0, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 198, x1 - 16, y0 + 218), data->last, &s_sans_12_start, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 226, x0 + 127, y0 + 253), &data->hint);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_deck_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 60, x0 + 219, y0 + 118), &data->due);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 128, x1 - 16, y0 + 129), 0, INK_UI_PAINT_BLACK);
    for (int i = 0; i < data->stats_count && i < FLASHCARD_DECK_VIEW_STATS_MAX; i++) {
        ink_kit_stat(canvas, ink_kit_rect(x0 + 16 + i * 117, y0 + 136, x0 + 16 + i * 117 + 64, y0 + 184), &data->stats[i]);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 190, x1 - 16, y0 + 191), 0, INK_UI_PAINT_BLACK);
    ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 198, x0 + 127, y0 + 225), &data->hint);
}

void flashcard_deck_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_deck_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
