/* Generated from Figma: design/figma/snapshot.json; hash: sha256:34eaf8bf6a370b9f */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout home_main. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define HOME_MAIN_VIEW_APPS_PORTRAIT  3 /**< items drawn in the portrait layout */
#define HOME_MAIN_VIEW_APPS_LANDSCAPE 3 /**< items drawn in the landscape layout */
#define HOME_MAIN_VIEW_APPS_MAX       3

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    bool                        show_count;
    ink_kit_home_slot_count_t   count;
    bool                        show_message;
    ink_kit_home_slot_message_t message;
    bool                        show_word;
    ink_kit_home_slot_word_t    word;
    ink_kit_menu_row_t          apps[HOME_MAIN_VIEW_APPS_MAX];
    uint8_t                     apps_count;
} home_main_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void home_main_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const home_main_view_data_t *data);

#ifdef __cplusplus
}
#endif
