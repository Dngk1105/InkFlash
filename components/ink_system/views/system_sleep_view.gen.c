/* Generated from Figma: design/figma/snapshot.json; hash: sha256:e977737cabeace83 */
/* Design: docs/design/figma-to-code.md */
#include "system_sleep_view.gen.h"

static const ink_ui_text_style_t s_sans_12_end           = {.font = &ink_ui_font_sans_12, .align = INK_UI_ALIGN_END, .max_lines = 0};
static const ink_ui_text_style_t s_sans_12_start         = {.font = &ink_ui_font_sans_12, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_14_start         = {.font = &ink_ui_font_sans_14, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_16_start         = {.font = &ink_ui_font_sans_16, .align = INK_UI_ALIGN_START, .max_lines = 0};
static const ink_ui_text_style_t s_sans_20_bold_start_l1 = {.font = &ink_ui_font_sans_20_bold, .align = INK_UI_ALIGN_START, .max_lines = 1};
static const ink_ui_text_style_t s_sans_20_bold_start_l2 = {.font = &ink_ui_font_sans_20_bold, .align = INK_UI_ALIGN_START, .max_lines = 2};
static const ink_ui_text_style_t s_serif_16_start_l1     = {.font = &ink_ui_font_serif_16, .align = INK_UI_ALIGN_START, .max_lines = 1};
static const ink_ui_text_style_t s_serif_16_start_l3     = {.font = &ink_ui_font_serif_16, .align = INK_UI_ALIGN_START, .max_lines = 3};

static void draw_portrait(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_sleep_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_ui_bitmap(canvas, x0 + 16, y0 + 15, &ink_kit_icon_sleep_15, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 38, y0 + 10, x0 + 158, y0 + 32), "Đang ngủ", &s_sans_14_start, INK_UI_PAINT_BLACK);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 39, x1 - 16, y0 + 40), 0, INK_UI_PAINT_BLACK);
    if (data->show_card) {
        if (data->show_word) { ink_kit_word_title(canvas, ink_kit_rect(x0 + 16, y0 + 108, x1 - 16, y0 + 159), &data->word); }
        if (data->show_word_tall) { ink_kit_word_title(canvas, ink_kit_rect(x0 + 16, y0 + 72, x1 - 16, y0 + 123), &data->word_tall); }
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 160, x1 - 16, y0 + 182), data->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 190, x1 - 16, y0 + 191), 0, INK_UI_PAINT_BLACK);
        {
            int at0 = y0 + 196;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, at0, x1 - 16, y0 + 281), data->meaning, &s_sans_20_bold_start_l2,
                                    INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 7;
                ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, at1, x1 - 16, y0 + 281), data->example, &s_serif_16_start_l3,
                                 INK_UI_PAINT_BLACK);
            }
        }
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 352, x0 + 224, y0 + 379), data->tomorrow, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 380, x1 - 16, y0 + 400), data->wake, &s_sans_12_start, INK_UI_PAINT_BLACK);
    }
    if (data->show_none) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 120, x1 - 16, y0 + 142), "Ngày mai có", &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 161, x0 + 138, y0 + 219), &data->total);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 362, x1 - 16, y0 + 382), data->wake, &s_sans_12_start, INK_UI_PAINT_BLACK);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 348, x1 - 16, y0 + 349), 0, INK_UI_PAINT_BLACK);
}

static void draw_landscape(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_sleep_view_data_t *data) {
    const int x0 = rect.x;
    const int y0 = rect.y;
    const int x1 = rect.x + rect.width;
    const int y1 = rect.y + rect.height;
    ink_ui_fill(canvas, ink_kit_rect(x0, y0, x1, y1), 0, INK_UI_PAINT_WHITE);
    ink_ui_bitmap(canvas, x0 + 16, y0 + 15, &ink_kit_icon_sleep_15, INK_UI_PAINT_BLACK);
    ink_ui_text_draw(canvas, ink_kit_rect(x0 + 38, y0 + 10, x0 + 158, y0 + 32), "Đang ngủ", &s_sans_14_start, INK_UI_PAINT_BLACK);
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 39, x1 - 16, y0 + 40), 0, INK_UI_PAINT_BLACK);
    if (data->show_card) {
        if (data->show_word) { ink_kit_word_title(canvas, ink_kit_rect(x0 + 16, y0 + 42, x1 - 16, y0 + 93), &data->word); }
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 90, x1 - 16, y0 + 112), data->ipa, &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 116, x1 - 16, y0 + 117), 0, INK_UI_PAINT_BLACK);
        {
            int at0 = y0 + 120;
            at0 += ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, at0, x1 - 16, y0 + 179), data->meaning, &s_sans_20_bold_start_l1,
                                    INK_UI_PAINT_BLACK)
                       .height;
            {
                int at1 = at0 + 4;
                ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, at1, x1 - 16, y0 + 179), data->example, &s_serif_16_start_l1,
                                 INK_UI_PAINT_BLACK);
            }
        }
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 204, x0 + 216, y0 + 231), data->tomorrow, &s_sans_16_start, INK_UI_PAINT_BLACK);
        ink_ui_text_draw(canvas, ink_kit_rect(x1 - 166, y0 + 209, x1 - 16, y0 + 229), data->wake, &s_sans_12_end, INK_UI_PAINT_BLACK);
    }
    if (data->show_none) {
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 56, x1 - 16, y0 + 78), "Ngày mai có", &s_sans_14_start, INK_UI_PAINT_BLACK);
        ink_kit_stat_hero(canvas, ink_kit_rect(x0 + 14, y0 + 97, x0 + 138, y0 + 155), &data->total);
        ink_ui_text_draw(canvas, ink_kit_rect(x0 + 16, y0 + 209, x1 - 16, y0 + 229), data->wake, &s_sans_12_start, INK_UI_PAINT_BLACK);
    }
    ink_ui_fill(canvas, ink_kit_rect(x0 + 16, y0 + 200, x1 - 16, y0 + 201), 0, INK_UI_PAINT_BLACK);
}

void system_sleep_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_sleep_view_data_t *data) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(canvas);
    if (bounds.width > bounds.height) {
        draw_landscape(canvas, rect, data);
    } else {
        draw_portrait(canvas, rect, data);
    }
}
