/* Generated from Figma: design/figma/snapshot.json; hash: sha256:b0627def0220fe0c */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout flashcard_concept. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define FLASHCARD_CONCEPT_VIEW_TERM_PORTRAIT_WIDTH   208 /**< px */
#define FLASHCARD_CONCEPT_VIEW_TERM_PORTRAIT_HEIGHT  51  /**< px */
#define FLASHCARD_CONCEPT_VIEW_TERM_LANDSCAPE_WIDTH  239 /**< px */
#define FLASHCARD_CONCEPT_VIEW_TERM_LANDSCAPE_HEIGHT 51  /**< px */
#define FLASHCARD_CONCEPT_VIEW_BODY_PORTRAIT_WIDTH   208 /**< px */
#define FLASHCARD_CONCEPT_VIEW_BODY_PORTRAIT_HEIGHT  151 /**< px */
#define FLASHCARD_CONCEPT_VIEW_BODY_LANDSCAPE_WIDTH  239 /**< px */
#define FLASHCARD_CONCEPT_VIEW_BODY_LANDSCAPE_HEIGHT 110 /**< px */

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t       header;
    ink_kit_word_title_t   term;
    const char            *question;
    bool                   show_page;
    ink_kit_segment_page_t page;
    bool                   show_body;
    ink_kit_card_text_t    body;
    bool                   show_hint;
    ink_kit_hint_t         hint;
    bool                   show_next;
    ink_kit_hint_t         next;
    bool                   show_rating;
    ink_kit_rating_grid_t  rating;
} flashcard_concept_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void flashcard_concept_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_concept_view_data_t *data);

#ifdef __cplusplus
}
#endif
