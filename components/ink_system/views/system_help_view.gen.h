/* Generated from Figma: design/figma/snapshot.json; hash: sha256:84399c895e30982b */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout system_help. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define SYSTEM_HELP_VIEW_FIRST_PORTRAIT   4 /**< items drawn in the portrait layout */
#define SYSTEM_HELP_VIEW_FIRST_LANDSCAPE  4 /**< items drawn in the landscape layout */
#define SYSTEM_HELP_VIEW_FIRST_MAX        4
#define SYSTEM_HELP_VIEW_SECOND_PORTRAIT  4 /**< items drawn in the portrait layout */
#define SYSTEM_HELP_VIEW_SECOND_LANDSCAPE 4 /**< items drawn in the landscape layout */
#define SYSTEM_HELP_VIEW_SECOND_MAX       4

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t   header;
    ink_kit_help_row_t first[SYSTEM_HELP_VIEW_FIRST_MAX];
    uint8_t            first_count;
    ink_kit_help_row_t second[SYSTEM_HELP_VIEW_SECOND_MAX];
    uint8_t            second_count;
} system_help_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void system_help_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const system_help_view_data_t *data);

#ifdef __cplusplus
}
#endif
