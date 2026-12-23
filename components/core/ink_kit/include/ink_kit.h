/* Design: docs/design/figma-to-code.md */
#pragma once

/*
 * Drawing kit of the UI: one C function per component of the Figma page Kit (ink_kit.gen.h, generated), plus what
 * Figma cannot describe (this file, written by hand). Views call it; apps only fill the data of a view.
 */
#include "ink_kit.gen.h"
#include "ink_ui.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/** Rect from its four edges, px; right and bottom are not part of it. */
static inline ink_ui_rect_t ink_kit_rect(int left, int top, int right, int bottom) {
    const ink_ui_rect_t rect = {(int16_t)left, (int16_t)top, (int16_t)(right - left), (int16_t)(bottom - top)};
    return rect;
}

/**
 * @brief Draw the glyph of every gesture in `gestures` at the same place; black pixels add up, nothing is cleared.
 *
 * Uses the landscape glyphs when the canvas is wider than high.
 * @par Called from
 * Main task.
 * @param size Glyph size, px: 15 or 20. Any other value draws nothing.
 */
void ink_kit_gesture_draw(ink_ui_canvas_t *canvas, int x, int y, int size, ink_kit_gesture_t gestures);

/**
 * @brief Pick how a word fits `width` and write the text to draw.
 *
 * One line in the large font, else one line in the small font, else two lines in the small font broken at the last
 * U+00AD (soft hyphen) whose first part fits. Without a usable soft hyphen the word stays on one line and is cut
 * with "…" when drawn.
 * @par Called from
 * Main task.
 * @param word UTF-8 text; U+00AD marks where it may be broken and is never drawn.
 * @param out Receives the text for the component, cut at a character boundary when too long. Needs strlen(word) + 2 bytes.
 * @return `fit` for ink_kit_word_title() and, with the same values, for ink_kit_word_head().
 */
ink_kit_word_title_fit_t ink_kit_word_layout(ink_ui_canvas_t *canvas, const char *word, int16_t width, char *out, size_t out_size);

#ifdef __cplusplus
}
#endif
