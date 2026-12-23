/* Generated from Figma: design/figma/snapshot.json; hash: sha256:57f1fa8f9a346585 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout flashcard_summary. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define FLASHCARD_SUMMARY_VIEW_STATS_PORTRAIT  4 /**< items drawn in the portrait layout */
#define FLASHCARD_SUMMARY_VIEW_STATS_LANDSCAPE 4 /**< items drawn in the landscape layout */
#define FLASHCARD_SUMMARY_VIEW_STATS_MAX       4

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t    header;
    ink_kit_stat_hero_t total;
    ink_kit_stat_t      stats[FLASHCARD_SUMMARY_VIEW_STATS_MAX];
    uint8_t             stats_count;
    const char         *next;
    ink_kit_hint_t      hint;
} flashcard_summary_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void flashcard_summary_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const flashcard_summary_view_data_t *data);

#ifdef __cplusplus
}
#endif
