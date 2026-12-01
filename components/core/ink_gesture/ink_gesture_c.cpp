/* Design: docs/design/input/input.md */
/* C facade: checks pointers, then forwards to ink::GestureMachine stored in ink_gesture_state_t::priv. */
#include "ink_gesture.h"
#include "ink_gesture.hpp"

#include <type_traits>

using ink::GestureMachine;
using ink::GestureResult;
using ink::GestureStatus;

/* GestureMachine is trivially copyable, so its bytes may live in the C storage and be assigned in place. */
static_assert(std::is_trivially_copyable_v<GestureMachine>);
static_assert(sizeof(GestureMachine) <= INK_GESTURE_STATE_SIZE, "raise INK_GESTURE_STATE_SIZE");
static_assert(alignof(GestureMachine) <= alignof(uint32_t), "raise the alignas of ink_gesture_state_t::priv");

namespace {

GestureMachine &machine(ink_gesture_state_t &state) {
    return *reinterpret_cast<GestureMachine *>(state.priv);
}

const GestureMachine &machine(const ink_gesture_state_t &state) {
    return *reinterpret_cast<const GestureMachine *>(state.priv);
}

} // namespace

ink_gesture_error_t ink_gesture_init(ink_gesture_state_t *state, const ink_gesture_config_t *config) {
    if (state == nullptr || config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    const std::expected<GestureMachine, ink_gesture_error_t> created = GestureMachine::create(*config);
    if (!created) { return created.error(); }
    *state          = {};
    machine(*state) = *created;
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_set_config(ink_gesture_state_t *state, const ink_gesture_config_t *config) {
    if (state == nullptr || config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    const GestureStatus result = machine(*state).set_config(*config);
    return result ? INK_GESTURE_OK : result.error();
}

ink_gesture_error_t ink_gesture_get_config(const ink_gesture_state_t *state, ink_gesture_config_t *out_config) {
    if (state == nullptr || out_config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    *out_config = machine(*state).config();
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_set_wait_mask(ink_gesture_state_t *state, ink_gesture_button_t button, ink_gesture_wait_mask_t wait_mask) {
    if (state == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    const GestureStatus result = machine(*state).set_wait_mask(button, wait_mask);
    return result ? INK_GESTURE_OK : result.error();
}

ink_gesture_error_t ink_gesture_feed(ink_gesture_state_t *state, const ink_gesture_event_t *event, ink_gesture_output_t *out) {
    if (state == nullptr || event == nullptr || out == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    const GestureResult result = machine(*state).feed(*event);
    if (!result) { return result.error(); }
    *out = *result;
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_tick(ink_gesture_state_t *state, uint32_t now_ms, ink_gesture_output_t *out) {
    if (state == nullptr || out == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    *out = machine(*state).tick(now_ms);
    return INK_GESTURE_OK;
}

bool ink_gesture_next_deadline(const ink_gesture_state_t *state, uint32_t *out_ms) {
    if (state == nullptr || out_ms == nullptr) { return false; }
    const std::optional<uint32_t> deadline = machine(*state).next_deadline();
    if (deadline) { *out_ms = *deadline; }
    return deadline.has_value();
}

ink_gesture_button_t ink_gesture_button_of_index(uint8_t index) {
    return ink::gesture_button_of_index(index).value_or(static_cast<ink_gesture_button_t>(0));
}

int8_t ink_gesture_index_of_button(ink_gesture_button_t button) {
    const std::optional<uint8_t> index = ink::gesture_index_of_button(button);
    return index ? static_cast<int8_t>(*index) : int8_t{-1};
}

bool ink_gesture_progress(const ink_gesture_state_t *state, uint32_t now_ms, ink_gesture_progress_t *out) {
    if (state == nullptr || out == nullptr) { return false; }
    const std::optional<ink_gesture_progress_t> progress = machine(*state).progress(now_ms);
    if (progress) { *out = *progress; }
    return progress.has_value();
}
