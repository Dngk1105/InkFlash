/* Generated from Figma: design/figma/snapshot.json; hash: sha256:0ac9976b4f6346f5 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout flashcard_deck. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define FLASHCARD_DECK_VIEW_STATS_PORTRAIT  3 /**< items drawn in the portrait layout */
#define FLASHCARD_DECK_VIEW_STATS_LANDSCAPE 3 /**< items drawn in the landscape layout */
#define FLASHCARD_DECK_VIEW_STATS_MAX       3

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t    header;
    ink_kit_stat_hero_t due;
    ink_kit_stat_t      stats[FLASHCARD_DECK_VIEW_STATS_MAX];
    uint8_t             stats_count;
    const char         *last;
    ink_kit_hint_t      hint;
} flashcard_deck_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void flashcard_deck_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_deck_view_data_t *data);

#ifdef __cplusplus
}
#endif
