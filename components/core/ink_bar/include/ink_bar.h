/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Which gesture pictures the bar shows: emitted gestures and the gesture being held in, one look out. A look from an
 * emitted gesture goes back to idle INK_BAR_REVERT_MS later; a held look lasts until the buttons are released.
 * Pure C (C23); time is passed in, the caller owns the state.
 */
#include "ink_gesture_types.h"
#include <stdint.h>

#define INK_BAR_REVERT_MS 1000 /**< idle look this long after the last emitted gesture, ms */

/** Picture of one button. */
typedef enum : uint8_t {
    INK_BAR_BUTTON_IDLE = 0,
    INK_BAR_BUTTON_PRESS,
    INK_BAR_BUTTON_DOUBLE_PRESS,
    INK_BAR_BUTTON_HOLD_SHORT,
    INK_BAR_BUTTON_HOLD,
    INK_BAR_BUTTON_HOLD_LONG,
    INK_BAR_BUTTON_REACH,    /**< one half of A+B */
    INK_BAR_BUTTON_MODIFIER, /**< held while the other button made the gesture */
} ink_bar_button_t;

/** What the bar shows. */
typedef struct {
    ink_bar_button_t buttons[INK_GESTURE_BUTTON_COUNT]; /**< index 0 = A, 1 = B */
    bool             hug;                               /**< A+B held: covers both buttons and the middle */
    bool             is_held;                           /**< look of a gesture still held */
    ink_gesture_t    held;                              /**< gesture emitted if released now; valid when is_held */
} ink_bar_look_t;

/** The caller owns the struct but must not touch `priv`. */
typedef struct {
    struct {
        ink_bar_look_t look;
        bool           has_deadline;
        uint32_t       deadline_ms;
    } priv;
} ink_bar_state_t;

/**
 * @brief Idle look, no deadline.
 * @par Called from
 * Main task, once at boot.
 */
void ink_bar_init(ink_bar_state_t *state);

/**
 * @brief Show an emitted gesture and start the revert deadline.
 * @par Called from
 * Main task, before the command of the gesture runs.
 */
void ink_bar_gesture(ink_bar_state_t *state, const ink_gesture_t *gesture, uint32_t now_ms);

/**
 * @brief Show the gesture being held. A press shorter than the first hold threshold changes nothing.
 * @par Called from
 * Main task, after every input message.
 * @param progress NULL = nothing is held.
 */
void ink_bar_progress(ink_bar_state_t *state, const ink_gesture_progress_t *progress);

/**
 * @brief Go back to the idle look if the deadline is due.
 * @par Called from
 * Main task, when the timer set from ink_bar_next_deadline() expires.
 */
void ink_bar_tick(ink_bar_state_t *state, uint32_t now_ms);

/**
 * @brief Get the revert deadline, to set the timer.
 * @par Called from
 * Main task.
 * @return false if no deadline is pending, or a pointer is NULL.
 */
bool ink_bar_next_deadline(const ink_bar_state_t *state, uint32_t *out_ms);

/**
 * @brief Current look.
 * @par Called from
 * Main task.
 * @return Idle look if state is NULL.
 */
ink_bar_look_t ink_bar_look(const ink_bar_state_t *state);
