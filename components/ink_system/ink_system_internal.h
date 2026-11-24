/* Design: docs/design/app-framework.md */
#pragma once

/* Bar of the open app: ink_bar decides the look, this part turns it into pixels. Main task only. */
#include "ink_display_types.h"
#include "ink_gesture_types.h"
#include "ink_keymap.h"
#include "ink_ui.h"

/** Where the labels of the bar come from: the scene on top and the open app. */
typedef struct {
    const ink_keymap_table_t *scene_table; /**< may be NULL */
    const ink_keymap_table_t *app_table;
    const char *(*command_label)(ink_keymap_command_t command); /**< may be NULL: no labels */
} system_bar_labels_t;

/** Canvas of the bar; false if the frame info is not supported. */
bool system_bar_init(const ink_display_frame_info_t *info);

/** Show an emitted gesture; clears the notice of the previous one. */
void system_bar_gesture(const ink_gesture_t *gesture, uint32_t now_ms);

/** Show the gesture being held; NULL = nothing is held. */
void system_bar_progress(const ink_gesture_progress_t *progress);

void system_bar_tick(uint32_t now_ms);

/** Revert deadline, to set the timer; false = none. */
bool system_bar_next_deadline(uint32_t *out_ms);

/** Text in place of the button labels until the next gesture; NULL = none. Must live until then. */
void system_bar_set_notice(const char *text);

/** Draw the bar into the frame `canvas` is bound to, and remember it as drawn. */
void system_bar_draw(ink_ui_canvas_t *canvas, const system_bar_labels_t *labels);

/** Acquire a frame, draw only the bar and submit it, if the bar differs from what was drawn last. */
void system_bar_refresh(const system_bar_labels_t *labels);
