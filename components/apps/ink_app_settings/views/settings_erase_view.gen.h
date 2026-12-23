/* Generated from Figma: design/figma/snapshot.json; hash: sha256:6088c382c1e12183 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Layout settings_erase. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_kit.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Dynamic content of the screen. */
typedef struct {
    ink_kit_header_t header;
    ink_kit_hint_t   cancel;
    ink_kit_hint_t   confirm;
} settings_erase_view_data_t;

/** @brief Clear `rect` and draw the screen into it, portrait or landscape as the canvas is. Main task only. */
void settings_erase_view_draw(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const settings_erase_view_data_t *data);

#ifdef __cplusplus
}
#endif
