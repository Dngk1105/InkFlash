/* Generated from Figma: design/figma/snapshot.json; hash: sha256:b6439721d7acf042 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout settings_connect. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define SETTINGS_CONNECT_VIEW_ROWS_PORTRAIT   3 /**< items drawn in the portrait layout */
#define SETTINGS_CONNECT_VIEW_ROWS_LANDSCAPE  3 /**< items drawn in the landscape layout */
#define SETTINGS_CONNECT_VIEW_ROWS_MAX        3
#define SETTINGS_CONNECT_VIEW_INFOS_PORTRAIT  2 /**< items drawn in the portrait layout */
#define SETTINGS_CONNECT_VIEW_INFOS_LANDSCAPE 1 /**< items drawn in the landscape layout */
#define SETTINGS_CONNECT_VIEW_INFOS_MAX       2

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t       header;
    ink_kit_list_row_t     rows[SETTINGS_CONNECT_VIEW_ROWS_MAX];
    uint8_t                rows_count;
    bool                   show_progress;
    ink_kit_segment_edit_t progress;
    ink_kit_info_row_t     infos[SETTINGS_CONNECT_VIEW_INFOS_MAX];
    uint8_t                infos_count;
} settings_connect_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void settings_connect_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_connect_view_data_t *data);

#ifdef __cplusplus
}
#endif
