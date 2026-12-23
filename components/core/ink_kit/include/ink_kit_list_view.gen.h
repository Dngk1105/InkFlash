/* Generated from Figma: design/figma/snapshot.json; hash: sha256:036e6998af3f69a1 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout kit_list. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define INK_KIT_LIST_VIEW_ROWS_PORTRAIT  7 /**< items drawn in the portrait layout */
#define INK_KIT_LIST_VIEW_ROWS_LANDSCAPE 4 /**< items drawn in the landscape layout */
#define INK_KIT_LIST_VIEW_ROWS_MAX       7

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t   header;
    ink_kit_list_row_t rows[INK_KIT_LIST_VIEW_ROWS_MAX];
    uint8_t            rows_count;
} ink_kit_list_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void ink_kit_list_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_list_view_data_t *data);

#ifdef __cplusplus
}
#endif
