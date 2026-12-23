/* Generated from Figma: design/figma/snapshot.json; hash: sha256:2f3c698288101573 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout flashcard_word. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define FLASHCARD_WORD_VIEW_HEAD_PORTRAIT_WIDTH   208 /**< px */
#define FLASHCARD_WORD_VIEW_HEAD_PORTRAIT_HEIGHT  83  /**< px */
#define FLASHCARD_WORD_VIEW_HEAD_LANDSCAPE_WIDTH  239 /**< px */
#define FLASHCARD_WORD_VIEW_HEAD_LANDSCAPE_HEIGHT 75  /**< px */

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t      header;
    ink_kit_word_head_t   head;
    bool                  show_answer;
    ink_kit_card_answer_t answer;
    bool                  show_hint;
    ink_kit_hint_t        hint;
    bool                  show_rating;
    ink_kit_rating_grid_t rating;
} flashcard_word_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void flashcard_word_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_word_view_data_t *data);

#ifdef __cplusplus
}
#endif
