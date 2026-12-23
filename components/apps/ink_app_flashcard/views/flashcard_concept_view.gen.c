/* Generated from Figma: design/figma/snapshot.json; hash: sha256:af1ceb9b838c0fac */
/* Design: docs/design/figma-to-code.md */
#include "flashcard_concept_view.gen.h"

static const ink_ui_text_style_t s_sans_16_start = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0};

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_concept_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_word_title(canvas, ink_kit_rect(x0 + 16, y0 + 38, x0 + 224, y0 + 89), &data->term);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 87, x0 + 224, y0 + 141), data->question, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 144, x0 + 224, y0 + 145), 0, INK_UI_PAINT_BLACK);
    if (data->show_page) { ink_kit_segment_page(canvas, ink_kit_rect(x0 + 170, y0 + 145, x0 + 224, y0 + 149), &data->page); }
    if (data->show_body) { ink_kit_card_text(canvas, ink_kit_rect(x0 + 16, y0 + 152, x0 + 224, y0 + 303), &data->body); }
    if (data->show_hint) { ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 152, x0 + 125, y0 + 179), &data->hint); }
    if (data->show_next) { ink_kit_hint(canvas, ink_kit_rect(x0 + 128, y0 + 307, x0 + 226, y0 + 334), &data->next); }
    if (data->show_rating) { ink_kit_rating_grid(canvas, ink_kit_rect(x0 + 16, y0 + 306, x0 + 224, y0 + 372), &data->rating); }
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_concept_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_kit_header(canvas, ink_kit_rect(x0, y0, x1, y0 + 40), &data->header);
    ink_kit_word_title(canvas, ink_kit_rect(x0 + 16, y0 + 38, x0 + 255, y0 + 89), &data->term);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 86, x0 + 255, y0 + 113), data->question, &s_sans_16_start, INK_UI_PAINT_BLACK);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 116, x0 + 255, y0 + 117), 0, INK_UI_PAINT_BLACK);
    if (data->show_page) { ink_kit_segment_page(canvas, ink_kit_rect(x0 + 201, y0 + 117, x0 + 255, y0 + 121), &data->page); }
    if (data->show_body) { ink_kit_card_text(canvas, ink_kit_rect(x0 + 16, y0 + 122, x0 + 255, y0 + 232), &data->body); }
    if (data->show_hint) { ink_kit_hint(canvas, ink_kit_rect(x0 + 16, y0 + 122, x0 + 125, y0 + 149), &data->hint); }
    if (data->show_next) { ink_kit_hint(canvas, ink_kit_rect(x0 + 271, y0 + 103, x0 + 369, y0 + 130), &data->next); }
    if (data->show_rating) { ink_kit_rating_grid(canvas, ink_kit_rect(x0 + 263, y0 + 48, x0 + 367, y0 + 224), &data->rating); }
}

void flashcard_concept_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_concept_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
