/* Design: docs/design/app-framework.md */
#include "ink_bar.h"

static ink_bar_button_t button_of_type(ink_gesture_type_t type) {
    switch (type) {
        case INK_GESTURE_TYPE_PRESS:
            return INK_BAR_BUTTON_PRESS;
        case INK_GESTURE_TYPE_DOUBLE_PRESS:
            return INK_BAR_BUTTON_DOUBLE_PRESS;
        case INK_GESTURE_TYPE_HOLD_SHORT:
            return INK_BAR_BUTTON_HOLD_SHORT;
        case INK_GESTURE_TYPE_HOLD:
            return INK_BAR_BUTTON_HOLD;
        case INK_GESTURE_TYPE_HOLD_LONG:
            return INK_BAR_BUTTON_HOLD_LONG;
        case INK_GESTURE_TYPE_HOLD_AB_SHORT:
        case INK_GESTURE_TYPE_HOLD_AB_LONG:
            break; /* drawn as hug, not per button */
    }
    return INK_BAR_BUTTON_IDLE;
}

static ink_bar_look_t look_of(uint8_t modifier, uint8_t button, ink_gesture_type_t type) {
    ink_bar_look_t look = {0};
    if (button == INK_GESTURE_BUTTON_AB) {
        look.hug = type != INK_GESTURE_TYPE_PRESS;
        for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) { look.buttons[i] = INK_BAR_BUTTON_REACH; }
        return look;
    }
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const uint8_t bit = (uint8_t)(1u << i);
        if (button == bit) {
            look.buttons[i] = button_of_type(type);
        } else if (modifier == bit) {
            look.buttons[i] = INK_BAR_BUTTON_MODIFIER;
        }
    }
    return look;
}

void ink_bar_init(ink_bar_state_t *state) {
    if (state == nullptr) { return; }
    *state = (ink_bar_state_t){0};
}

void ink_bar_gesture(ink_bar_state_t *state, const ink_gesture_t *gesture, uint32_t now_ms) {
    if (state == nullptr || gesture == nullptr) { return; }
    state->priv.look         = look_of(gesture->modifier, gesture->button, gesture->type);
    state->priv.has_deadline = true;
    state->priv.deadline_ms  = now_ms + INK_BAR_REVERT_MS;
}

void ink_bar_progress(ink_bar_state_t *state, const ink_gesture_progress_t *progress) {
    if (state == nullptr) { return; }
    if (progress == nullptr) {
        if (state->priv.look.is_held) { state->priv.look = (ink_bar_look_t){0}; } /* released without a gesture */
        return;
    }
    if (progress->on_release == INK_GESTURE_TYPE_PRESS) { return; }
    ink_bar_look_t look = look_of(progress->modifier, progress->button, progress->on_release);
    look.is_held        = true;
    look.held           = (ink_gesture_t){
                  .modifier = progress->modifier,
                  .source   = INK_GESTURE_SOURCE_BUTTON,
                  .button   = progress->button,
                  .type     = progress->on_release,
    };
    state->priv.look         = look;
    state->priv.has_deadline = false;
}

void ink_bar_tick(ink_bar_state_t *state, uint32_t now_ms) {
    if (state == nullptr || !state->priv.has_deadline) { return; }
    if ((int32_t)(now_ms - state->priv.deadline_ms) < 0) { return; }
    state->priv.look         = (ink_bar_look_t){0};
    state->priv.has_deadline = false;
}

bool ink_bar_next_deadline(const ink_bar_state_t *state, uint32_t *out_ms) {
    if (state == nullptr || out_ms == nullptr || !state->priv.has_deadline) { return false; }
    *out_ms = state->priv.deadline_ms;
    return true;
}

ink_bar_look_t ink_bar_look(const ink_bar_state_t *state) {
    return state == nullptr ? (ink_bar_look_t){0} : state->priv.look;
}
