/* Generated from Figma: design/figma/snapshot.json; hash: sha256:81fb20fb8165d108 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout system_sleep. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define SYSTEM_SLEEP_VIEW_WORD_PORTRAIT_WIDTH       208 /**< px */
#define SYSTEM_SLEEP_VIEW_WORD_PORTRAIT_HEIGHT      51  /**< px */
#define SYSTEM_SLEEP_VIEW_WORD_LANDSCAPE_WIDTH      384 /**< px */
#define SYSTEM_SLEEP_VIEW_WORD_LANDSCAPE_HEIGHT     51  /**< px */
#define SYSTEM_SLEEP_VIEW_WORD_TALL_PORTRAIT_WIDTH  208 /**< px */
#define SYSTEM_SLEEP_VIEW_WORD_TALL_PORTRAIT_HEIGHT 51  /**< px */

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    bool                 show_card;
    bool                 show_word;
    ink_kit_word_title_t word;
    bool                 show_word_tall;
    ink_kit_word_title_t word_tall;
    const char          *ipa;
    const char          *meaning;
    const char          *example;
    const char          *tomorrow;
    const char          *wake;
    bool                 show_none;
    ink_kit_stat_hero_t  total;
} system_sleep_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void system_sleep_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_sleep_view_data_t *data);

#ifdef __cplusplus
}
#endif
