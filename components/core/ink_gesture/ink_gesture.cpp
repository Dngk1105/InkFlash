/* Design: docs/design/input/input.md */
#include "ink_gesture.hpp"

/* Two layers: debounce per button, then the gesture state machine. Every deadline is computed in
 * earliest_deadline(); tick runs the earliest one first, so gestures come out in time order. */

namespace ink {

namespace {

/* Inside, buttons are indexes 0..INK_GESTURE_BUTTON_COUNT-1; the API uses bit codes (index i = bit i). */

/* Wrap-safe: valid while the two times are less than 2^31 ms apart. */
bool time_reached(uint32_t now_ms, uint32_t time_ms) {
    return static_cast<int32_t>(now_ms - time_ms) >= 0;
}

bool config_valid(const ink_gesture_config_t &config) {
    return config.debounce_ms < config.double_ms
        && config.debounce_ms < config.hold_short_ms
        && config.hold_short_ms < config.hold_ms
        && config.hold_ms < config.hold_long_ms
        && config.combo_ms < config.hold_short_ms
        && config.ab_short_ms > 0
        && config.ab_short_ms < config.ab_long_ms;
}

uint8_t button_bit(uint8_t index) {
    return static_cast<uint8_t>(1u << index);
}

/* Gesture a button makes when released after held_ms; nothing when it is a short press. */
std::optional<ink_gesture_type_t> held_type(uint32_t held_ms, const ink_gesture_config_t &config) {
    if (held_ms >= config.hold_long_ms) { return INK_GESTURE_TYPE_HOLD_LONG; }
    if (held_ms >= config.hold_ms) { return INK_GESTURE_TYPE_HOLD; }
    if (held_ms >= config.hold_short_ms) { return INK_GESTURE_TYPE_HOLD_SHORT; }
    return std::nullopt;
}

} // namespace

/* The other button is `1 - index`: rule of three before generalizing to more buttons. */
static_assert(INK_GESTURE_BUTTON_COUNT == 2, "press/release pair buttons as 1 - index");

/* ---- Config ---- */

std::expected<GestureMachine, ink_gesture_error_t> GestureMachine::create(const ink_gesture_config_t &config) noexcept {
    if (!config_valid(config)) { return std::unexpected(INK_GESTURE_ERROR_CONFIG); }
    return GestureMachine(config);
}

GestureStatus GestureMachine::set_config(const ink_gesture_config_t &config) noexcept {
    if (!config_valid(config)) { return std::unexpected(INK_GESTURE_ERROR_CONFIG); }
    config_ = config;
    return {};
}

GestureStatus GestureMachine::set_wait_mask(ink_gesture_button_t button, ink_gesture_wait_mask_t wait_mask) noexcept {
    const std::optional<uint8_t> index = gesture_index_of_button(button);
    if (!index || (wait_mask & ~(INK_GESTURE_WAIT_DOUBLE | INK_GESTURE_WAIT_MODIFIER)) != 0) {
        return std::unexpected(INK_GESTURE_ERROR_ARGUMENT);
    }
    ButtonState &state = buttons_[*index];
    if (state.wait_mask == wait_mask) { return {}; }
    state.wait_mask = wait_mask;
    if (mode_ == Mode::Normal && (state.phase != Phase::Idle || state.used_as_modifier)) { clear_gesture(state); }
    return {};
}

/* ---- Press, release ---- */

void GestureMachine::clear_gesture(ButtonState &button) noexcept {
    button.phase            = button.stable ? Phase::WaitRelease : Phase::Idle;
    button.modifier         = INK_GESTURE_MODIFIER_NONE;
    button.used_as_modifier = false;
}

/* Callers keep one free item per call: run_due_deadlines() stops when pending_ is full, and feed() defers its edge
 * instead of accepting it into a full pending_. The check below only guards the array. */
void GestureMachine::emit(uint8_t modifier, uint8_t button, ink_gesture_type_t type) noexcept {
    if (pending_.count < INK_GESTURE_OUTPUT_MAX) {
        pending_.items[pending_.count++] = {
            .modifier = static_cast<ink_gesture_modifier_t>(modifier),
            .source   = INK_GESTURE_SOURCE_BUTTON,
            .button   = static_cast<ink_gesture_button_t>(button),
            .type     = type,
        };
    }
}

/* Emit a gesture of one button, with the modifier it latched at press. */
void GestureMachine::emit_for(uint8_t index, ink_gesture_type_t type) noexcept {
    emit(buttons_[index].modifier, button_bit(index), type);
}

/* This press does not make a double press: emit the PRESS still waiting first. */
void GestureMachine::flush_pending_press(uint8_t index) noexcept {
    ButtonState &button = buttons_[index];
    if (button.phase == Phase::UpWait) { emit_for(index, INK_GESTURE_TYPE_PRESS); }
    button.phase    = Phase::Idle;
    button.modifier = INK_GESTURE_MODIFIER_NONE;
}

void GestureMachine::press_single(uint8_t index, uint32_t time_ms, uint8_t modifier) noexcept {
    ButtonState &button = buttons_[index];
    if (button.phase == Phase::UpWait) {
        emit_for(index, INK_GESTURE_TYPE_DOUBLE_PRESS);
        button.phase = Phase::WaitRelease;
        return;
    }
    button.phase         = Phase::Down;
    button.pressed_at_ms = time_ms;
    button.modifier      = modifier;
}

void GestureMachine::on_press(uint8_t index, uint32_t time_ms) noexcept {
    const uint8_t other_index = 1 - index;
    ButtonState  &other       = buttons_[other_index];
    if (mode_ != Mode::Normal) { return; }
    if (!other.stable) {
        press_single(index, time_ms, INK_GESTURE_MODIFIER_NONE);
        return;
    }
    const bool other_fresh = other.phase == Phase::Down && other.modifier == INK_GESTURE_MODIFIER_NONE && !other.used_as_modifier;
    if (other_fresh && time_ms - other.pressed_at_ms <= config_.combo_ms) {
        flush_pending_press(index);
        other.phase       = Phase::Idle;
        mode_             = Mode::Ab;
        ab_pressed_at_ms_ = time_ms;
        return;
    }
    if (other.phase == Phase::Down && (other.wait_mask & INK_GESTURE_WAIT_MODIFIER)) {
        other.used_as_modifier = true;
        press_single(index, time_ms, button_bit(other_index));
        return;
    }
    flush_pending_press(index);
    clear_gesture(other);
    mode_ = Mode::Block;
}

void GestureMachine::on_release(uint8_t index, uint32_t time_ms) noexcept {
    ButtonState &button = buttons_[index];
    ButtonState &other  = buttons_[1 - index];
    if (mode_ != Mode::Normal) {
        if (other.stable) { return; }
        if (mode_ == Mode::Ab) {
            const bool held_short = time_ms - ab_pressed_at_ms_ >= config_.ab_short_ms;
            emit(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, held_short ? INK_GESTURE_TYPE_HOLD_AB_SHORT : INK_GESTURE_TYPE_PRESS);
        }
        mode_ = Mode::Normal;
        clear_gesture(button);
        clear_gesture(other);
        return;
    }
    if (button.used_as_modifier) {
        clear_gesture(button);
        return;
    }
    if (button.phase == Phase::Down) {
        if (const std::optional<ink_gesture_type_t> type = held_type(time_ms - button.pressed_at_ms, config_)) {
            emit_for(index, *type);
        } else if (button.wait_mask & INK_GESTURE_WAIT_DOUBLE) {
            button.phase          = Phase::UpWait;
            button.released_at_ms = time_ms;
            return;
        } else {
            emit_for(index, INK_GESTURE_TYPE_PRESS);
        }
    }
    clear_gesture(button);
}

/* ---- Debounce ---- */

void GestureMachine::accept_edge(uint8_t index, bool pressed, uint32_t time_ms) noexcept {
    ButtonState &button  = buttons_[index];
    button.stable        = pressed;
    button.locked        = true;
    button.lock_until_ms = time_ms + config_.debounce_ms;
    if (pressed) {
        on_press(index, time_ms);
    } else {
        on_release(index, time_ms);
    }
}

/* ---- Deadline ---- */

std::optional<GestureMachine::Deadline> GestureMachine::earliest_deadline() const noexcept {
    std::optional<Deadline> deadline;
    const auto              keep_earlier = [&deadline](uint32_t time_ms, DeadlineKind kind, uint8_t index) {
        if (!deadline || static_cast<int32_t>(time_ms - deadline->time_ms) < 0) { deadline = Deadline{kind, index, time_ms}; }
    };
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const ButtonState &button = buttons_[i];
        if (button.locked) { keep_earlier(button.lock_until_ms, DeadlineKind::Debounce, i); }
        if (mode_ != Mode::Normal) { continue; }
        if (button.phase == Phase::Down && !button.used_as_modifier && !(button.wait_mask & INK_GESTURE_WAIT_MODIFIER)) {
            keep_earlier(button.pressed_at_ms + config_.hold_long_ms, DeadlineKind::HoldLong, i);
        }
        if (button.phase == Phase::UpWait) { keep_earlier(button.released_at_ms + config_.double_ms, DeadlineKind::Double, i); }
    }
    if (mode_ == Mode::Ab) { keep_earlier(ab_pressed_at_ms_ + config_.ab_long_ms, DeadlineKind::AbLong, 0); }
    return deadline;
}

void GestureMachine::run_deadline(const Deadline &deadline) noexcept {
    ButtonState &button = buttons_[deadline.button_index];
    switch (deadline.kind) {
        case DeadlineKind::Debounce:
            button.locked = false;
            if (button.raw != button.stable) { accept_edge(deadline.button_index, button.raw, deadline.time_ms); }
            break;
        case DeadlineKind::Double:
            emit_for(deadline.button_index, INK_GESTURE_TYPE_PRESS);
            clear_gesture(button);
            break;
        case DeadlineKind::AbLong:
            emit(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_LONG);
            mode_ = Mode::AbDone;
            break;
        case DeadlineKind::HoldLong:
            emit_for(deadline.button_index, INK_GESTURE_TYPE_HOLD_LONG);
            button.phase = Phase::WaitRelease;
            break;
    }
}

/* Each deadline emits at most one gesture. Stops when pending_ is full; the rest run on the next call. */
void GestureMachine::run_due_deadlines(uint32_t now_ms) noexcept {
    while (pending_.count < INK_GESTURE_OUTPUT_MAX) {
        const std::optional<Deadline> deadline = earliest_deadline();
        if (!deadline || !time_reached(now_ms, deadline->time_ms)) { return; }
        run_deadline(*deadline);
    }
}

std::optional<uint32_t> GestureMachine::next_deadline() const noexcept {
    if (const std::optional<Deadline> deadline = earliest_deadline()) { return deadline->time_ms; }
    return std::nullopt;
}

/* ---- Edge and tick ---- */

GestureResult GestureMachine::feed(const ink_gesture_event_t &event) noexcept {
    const std::optional<uint8_t> index = gesture_index_of_button(event.button);
    if (!index || event.level > INK_GESTURE_LEVEL_PRESSED) { return std::unexpected(INK_GESTURE_ERROR_ARGUMENT); }
    pending_ = {};
    run_due_deadlines(event.time_ms);
    ButtonState &button  = buttons_[*index];
    const bool   pressed = event.level == INK_GESTURE_LEVEL_PRESSED;
    button.raw           = pressed;
    if (button.locked || pressed == button.stable) { return pending_; }
    if (pending_.count == INK_GESTURE_OUTPUT_MAX) {
        /* No room: let the debounce deadline accept the edge at time_ms on the next tick, after the due deadlines. */
        button.locked        = true;
        button.lock_until_ms = event.time_ms;
        return pending_;
    }
    accept_edge(*index, pressed, event.time_ms);
    return pending_;
}

ink_gesture_output_t GestureMachine::tick(uint32_t now_ms) noexcept {
    pending_ = {};
    run_due_deadlines(now_ms);
    return pending_;
}

/* ---- Progress ---- */

/* While A+B is held: PRESS before ab_short_ms, HOLD_AB_SHORT before ab_long_ms. */
ink_gesture_progress_t GestureMachine::ab_progress(uint32_t now_ms) const noexcept {
    const bool past_short = time_reached(now_ms, ab_pressed_at_ms_ + config_.ab_short_ms);
    return {
        .modifier   = INK_GESTURE_MODIFIER_NONE,
        .button     = INK_GESTURE_BUTTON_AB,
        .on_release = past_short ? INK_GESTURE_TYPE_HOLD_AB_SHORT : INK_GESTURE_TYPE_PRESS,
        .has_next   = true,
        .next       = past_short ? INK_GESTURE_TYPE_HOLD_AB_LONG : INK_GESTURE_TYPE_HOLD_AB_SHORT,
        .start_ms   = ab_pressed_at_ms_,
        .next_ms    = ab_pressed_at_ms_ + (past_short ? config_.ab_long_ms : config_.ab_short_ms),
    };
}

/* One pressed button: walk the hold ladder PRESS -> HOLD_SHORT -> HOLD -> HOLD_LONG up to now_ms. */
ink_gesture_progress_t GestureMachine::button_progress(uint8_t index, uint32_t now_ms) const noexcept {
    struct Stage {
        uint32_t           after_ms;
        ink_gesture_type_t type;
    };

    const ButtonState &button = buttons_[index];
    const std::array   ladder{
        Stage{config_.hold_short_ms, INK_GESTURE_TYPE_HOLD_SHORT},
        Stage{config_.hold_ms,       INK_GESTURE_TYPE_HOLD      },
        Stage{config_.hold_long_ms,  INK_GESTURE_TYPE_HOLD_LONG },
    };

    ink_gesture_progress_t progress = {
        .modifier   = static_cast<ink_gesture_modifier_t>(button.modifier),
        .button     = static_cast<ink_gesture_button_t>(button_bit(index)),
        .on_release = INK_GESTURE_TYPE_PRESS,
        .has_next   = false,
        .next       = INK_GESTURE_TYPE_HOLD_LONG,
        .start_ms   = button.pressed_at_ms,
        .next_ms    = button.pressed_at_ms + config_.hold_long_ms,
    };
    for (const Stage &stage : ladder) {
        const uint32_t at_ms = button.pressed_at_ms + stage.after_ms;
        if (!time_reached(now_ms, at_ms)) {
            progress.has_next = true;
            progress.next     = stage.type;
            progress.next_ms  = at_ms;
            break;
        }
        progress.on_release = stage.type;
    }
    return progress;
}

std::optional<ink_gesture_progress_t> GestureMachine::progress(uint32_t now_ms) const noexcept {
    if (mode_ == Mode::Ab) { return ab_progress(now_ms); }
    if (mode_ != Mode::Normal) { return std::nullopt; }
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const ButtonState &button = buttons_[i];
        if (button.phase == Phase::Down && !button.used_as_modifier) { return button_progress(i, now_ms); }
    }
    return std::nullopt;
}

} // namespace ink
