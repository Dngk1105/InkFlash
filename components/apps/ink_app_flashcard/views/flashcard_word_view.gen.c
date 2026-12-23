/* Generated from Figma: design/figma/snapshot.json; hash: sha256:c3a1404833d1a498 */
/* Design: docs/design/figma-to-code.md */
#include "flashcard_word_view.gen.h"

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_word_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    {
        int at0 = y0 + 38;
        at0 += ink_kit_word_head(canvas, ink_kit_rect(x0 + 16, at0, x0 + 224, y0 + 303), &data->head).height;
        if (data->show_answer) { ink_kit_card_answer(canvas, ink_kit_rect(x0 + 16, at0, x0 + 224, y0 + 303), &data->answer); }
        {
            int at1 = at0 + 6;
            if (data->show_hint) { ink_kit_hint(canvas, ink_kit_rect(x0 + 16, at1, x0 + 93, at1 + 27), &data->hint); }
        }
    }
    if (data->show_rating) { ink_kit_rating_grid(canvas, ink_kit_rect(x0 + 16, y0 + 306, x0 + 224, y0 + 372), &data->rating); }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_word_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    {
        int at0 = y0 + 38;
        at0 += ink_kit_word_head(canvas, ink_kit_rect(x0 + 16, at0, x0 + 255, y0 + 230), &data->head).height;
        if (data->show_answer) { ink_kit_card_answer(canvas, ink_kit_rect(x0 + 16, at0, x0 + 255, y0 + 230), &data->answer); }
        {
            int at1 = at0 + 6;
            if (data->show_hint) { ink_kit_hint(canvas, ink_kit_rect(x0 + 16, at1, x0 + 93, at1 + 27), &data->hint); }
        }
    }
    if (data->show_rating) { ink_kit_rating_grid(canvas, ink_kit_rect(x0 + 263, y0 + 48, x0 + 367, y0 + 224), &data->rating); }
}

void flashcard_word_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_word_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
