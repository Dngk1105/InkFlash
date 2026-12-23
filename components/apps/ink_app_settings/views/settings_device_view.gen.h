/* Generated from Figma: design/figma/snapshot.json; hash: sha256:20900496b9dc627e */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout settings_device. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define SETTINGS_DEVICE_VIEW_INFOS_PORTRAIT  5 /**< items drawn in the portrait layout */
#define SETTINGS_DEVICE_VIEW_INFOS_LANDSCAPE 5 /**< items drawn in the landscape layout */
#define SETTINGS_DEVICE_VIEW_INFOS_MAX       5

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t   header;
    ink_kit_info_row_t infos[SETTINGS_DEVICE_VIEW_INFOS_MAX];
    uint8_t            infos_count;
    ink_kit_list_row_t erase;
} settings_device_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void settings_device_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_device_view_data_t *data);

#ifdef __cplusplus
}
#endif
