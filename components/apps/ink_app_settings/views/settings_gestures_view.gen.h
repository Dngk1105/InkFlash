/* Generated from Figma: design/figma/snapshot.json; hash: sha256:f8aaeb2d43012c71 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout settings_gestures. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#define SETTINGS_GESTURES_VIEW_GESTURES_PORTRAIT  5 /**< items drawn in the portrait layout */
#define SETTINGS_GESTURES_VIEW_GESTURES_LANDSCAPE 1 /**< items drawn in the landscape layout */
#define SETTINGS_GESTURES_VIEW_GESTURES_MAX       5
#define SETTINGS_GESTURES_VIEW_OPTIONS_PORTRAIT   2 /**< items drawn in the portrait layout */
#define SETTINGS_GESTURES_VIEW_OPTIONS_LANDSCAPE  2 /**< items drawn in the landscape layout */
#define SETTINGS_GESTURES_VIEW_OPTIONS_MAX        2

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t      header;
    ink_kit_gesture_row_t gestures[SETTINGS_GESTURES_VIEW_GESTURES_MAX];
    uint8_t               gestures_count;
    ink_kit_list_row_t    options[SETTINGS_GESTURES_VIEW_OPTIONS_MAX];
    uint8_t               options_count;
} settings_gestures_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void settings_gestures_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_gestures_view_data_t *data);

#ifdef __cplusplus
}
#endif
