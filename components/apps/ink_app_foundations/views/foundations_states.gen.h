/* Generated from Figma: design/figma/snapshot.json; hash: sha256:651563a8b96a6ead */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* States of the ink_kit views (design/figma/states). Do not edit: run tools/figma2ink.py build. */
#include "ink_kit.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    const char *name;
    bool        landscape;
    void (*draw)(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data);
    const void *data;
} foundations_state_t;

extern const foundations_state_t foundations_states[];
extern const uint8_t             foundations_states_count;

#ifdef __cplusplus
}
#endif
