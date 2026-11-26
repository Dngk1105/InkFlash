/* Design: docs/design/input/input.md */
#include "ink_gesture.h"

#include <array>
#include <optional>

/* Two layers: debounce per button, then the gesture state machine. Every deadline is computed in
 * earliest_deadline(); tick runs the earliest one first, so gestures come out in time order. */

/* ---- Internal state ---- */

namespace {

/* Inside, buttons are indexes 0..INK_GESTURE_BUTTON_COUNT-1; the API uses bit codes (index i = bit i). */

using Button = ink_gesture_button_state_t;
using State  = ink_gesture_state_t;
using Output = ink_gesture_output_t;

constexpr uint8_t PHASE_IDLE         = 0; /* released, nothing in progress */
constexpr uint8_t PHASE_DOWN         = 1; /* pressed; gesture type not decided yet */
constexpr uint8_t PHASE_UP_WAIT      = 2; /* released, waiting for a second press */
constexpr uint8_t PHASE_WAIT_RELEASE = 3; /* waiting for release; emits nothing */

constexpr uint8_t MODE_NORMAL  = 0;
constexpr uint8_t MODE_AB      = 1; /* A+B held */
constexpr uint8_t MODE_AB_DONE = 2; /* HOLD_AB_LONG emitted; waiting until both are released */
constexpr uint8_t MODE_BLOCK   = 3; /* ignore everything until both are released */

/* ---- Helpers ---- */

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

uint8_t button_bit(uint8_t button_index) {
    return static_cast<uint8_t>(1u << button_index);
}

int button_index_of(ink_gesture_button_t button) {
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        if (button == button_bit(i)) { return i; }
    }
    return -1;
}

/* Callers keep one free item per call: run_due_deadlines() stops when out is full, and feed() defers its edge
 * instead of accepting it into a full out. The check below only guards the array. */
void emit(Output &out, uint8_t modifier, uint8_t button, ink_gesture_type_t type) {
    if (out.count < INK_GESTURE_OUTPUT_MAX) {
        out.items[out.count++] = {
            .modifier = static_cast<ink_gesture_modifier_t>(modifier),
            .source   = INK_GESTURE_SOURCE_BUTTON,
            .button   = static_cast<ink_gesture_button_t>(button),
            .type     = type,
        };
    }
}

/* Emit a gesture of one button, with the modifier it latched at press. */
void emit_for(Output &out, const Button &button, uint8_t button_index, ink_gesture_type_t type) {
    emit(out, button.modifier, button_bit(button_index), type);
}

/* ---- State machine: press, release ---- */

/* The other button is `1 - index`: rule of three before generalizing to more buttons. */
static_assert(INK_GESTURE_BUTTON_COUNT == 2, "press/release pair buttons as 1 - index");

void clear_gesture(Button &button) {
    button.phase            = button.stable ? PHASE_WAIT_RELEASE : PHASE_IDLE;
    button.modifier         = INK_GESTURE_MODIFIER_NONE;
    button.used_as_modifier = false;
}

/* This press does not make a double press: emit the PRESS still waiting first. */
void flush_pending_press(Button &button, uint8_t button_index, Output &out) {
    if (button.phase == PHASE_UP_WAIT) { emit_for(out, button, button_index, INK_GESTURE_TYPE_PRESS); }
    button.phase    = PHASE_IDLE;
    button.modifier = INK_GESTURE_MODIFIER_NONE;
}

void press_single(Button &button, uint8_t button_index, uint32_t time_ms, uint8_t modifier, Output &out) {
    if (button.phase == PHASE_UP_WAIT) {
        emit_for(out, button, button_index, INK_GESTURE_TYPE_DOUBLE_PRESS);
        button.phase = PHASE_WAIT_RELEASE;
        return;
    }
    button.phase         = PHASE_DOWN;
    button.pressed_at_ms = time_ms;
    button.modifier      = modifier;
}

void on_press(State &state, uint8_t button_index, uint32_t time_ms, Output &out) {
    Button &button = state.priv.buttons[button_index];
    Button &other  = state.priv.buttons[1 - button_index];
    if (state.priv.mode != MODE_NORMAL) { return; }
    if (!other.stable) {
        press_single(button, button_index, time_ms, INK_GESTURE_MODIFIER_NONE, out);
        return;
    }
    const bool other_fresh = other.phase == PHASE_DOWN && other.modifier == INK_GESTURE_MODIFIER_NONE && !other.used_as_modifier;
    if (other_fresh && time_ms - other.pressed_at_ms <= state.priv.config.combo_ms) {
        flush_pending_press(button, button_index, out);
        other.phase                 = PHASE_IDLE;
        state.priv.mode             = MODE_AB;
        state.priv.ab_pressed_at_ms = time_ms;
        return;
    }
    if (other.phase == PHASE_DOWN && (other.wait_mask & INK_GESTURE_WAIT_MODIFIER)) {
        other.used_as_modifier = true;
        press_single(button, button_index, time_ms, button_bit(1 - button_index), out);
        return;
    }
    flush_pending_press(button, button_index, out);
    clear_gesture(other);
    state.priv.mode = MODE_BLOCK;
}

/* Gesture a button makes when released after held_ms; nothing when it is a short press. */
std::optional<ink_gesture_type_t> held_type(uint32_t held_ms, const ink_gesture_config_t &config) {
    if (held_ms >= config.hold_long_ms) { return INK_GESTURE_TYPE_HOLD_LONG; }
    if (held_ms >= config.hold_ms) { return INK_GESTURE_TYPE_HOLD; }
    if (held_ms >= config.hold_short_ms) { return INK_GESTURE_TYPE_HOLD_SHORT; }
    return std::nullopt;
}

void on_release(State &state, uint8_t button_index, uint32_t time_ms, Output &out) {
    const ink_gesture_config_t &config = state.priv.config;
    Button                     &button = state.priv.buttons[button_index];
    Button                     &other  = state.priv.buttons[1 - button_index];
    if (state.priv.mode != MODE_NORMAL) {
        if (other.stable) { return; }
        if (state.priv.mode == MODE_AB) {
            const bool held_short = time_ms - state.priv.ab_pressed_at_ms >= config.ab_short_ms;
            emit(out, INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB,
                 held_short ? INK_GESTURE_TYPE_HOLD_AB_SHORT : INK_GESTURE_TYPE_PRESS);
        }
        state.priv.mode = MODE_NORMAL;
        clear_gesture(button);
        clear_gesture(other);
        return;
    }
    if (button.used_as_modifier) {
        clear_gesture(button);
        return;
    }
    if (button.phase == PHASE_DOWN) {
        if (const auto type = held_type(time_ms - button.pressed_at_ms, config)) {
            emit_for(out, button, button_index, *type);
        } else if (button.wait_mask & INK_GESTURE_WAIT_DOUBLE) {
            button.phase          = PHASE_UP_WAIT;
            button.released_at_ms = time_ms;
            return;
        } else {
            emit_for(out, button, button_index, INK_GESTURE_TYPE_PRESS);
        }
    }
    clear_gesture(button);
}

/* ---- Debounce ---- */

void accept_edge(State &state, uint8_t button_index, bool pressed, uint32_t time_ms, Output &out) {
    Button &button       = state.priv.buttons[button_index];
    button.stable        = pressed;
    button.locked        = true;
    button.lock_until_ms = time_ms + state.priv.config.debounce_ms;
    if (pressed) {
        on_press(state, button_index, time_ms, out);
    } else {
        on_release(state, button_index, time_ms, out);
    }
}

/* ---- Deadline ---- */

enum class DeadlineKind : uint8_t {
    Debounce,
    Hold, /* REVIEW(gesture): earliest_deadline() never returns it; drop it with its case in run_deadline()? */
    Double,
    AbLong,
    HoldLong,
};

struct Deadline {
    DeadlineKind kind;
    uint8_t      button_index;
    uint32_t     time_ms;
};

void keep_earlier(std::optional<Deadline> &deadline, uint32_t time_ms, DeadlineKind kind, uint8_t button_index) {
    if (!deadline || static_cast<int32_t>(time_ms - deadline->time_ms) < 0) { deadline = Deadline{kind, button_index, time_ms}; }
}

std::optional<Deadline> earliest_deadline(const State &state) {
    const ink_gesture_config_t &config = state.priv.config;
    std::optional<Deadline>     deadline;
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const Button &button = state.priv.buttons[i];
        if (button.locked) { keep_earlier(deadline, button.lock_until_ms, DeadlineKind::Debounce, i); }
        if (state.priv.mode != MODE_NORMAL) { continue; }
        if (button.phase == PHASE_DOWN && !button.used_as_modifier && !(button.wait_mask & INK_GESTURE_WAIT_MODIFIER)) {
            keep_earlier(deadline, button.pressed_at_ms + config.hold_long_ms, DeadlineKind::HoldLong, i);
        }
        if (button.phase == PHASE_UP_WAIT) { keep_earlier(deadline, button.released_at_ms + config.double_ms, DeadlineKind::Double, i); }
    }
    if (state.priv.mode == MODE_AB) { keep_earlier(deadline, state.priv.ab_pressed_at_ms + config.ab_long_ms, DeadlineKind::AbLong, 0); }
    return deadline;
}

void run_deadline(State &state, const Deadline &deadline, Output &out) {
    Button &button = state.priv.buttons[deadline.button_index];
    switch (deadline.kind) {
        case DeadlineKind::Debounce:
            button.locked = false;
            if (button.raw != button.stable) { accept_edge(state, deadline.button_index, button.raw, deadline.time_ms, out); }
            break;
        case DeadlineKind::Hold:
            emit_for(out, button, deadline.button_index, INK_GESTURE_TYPE_HOLD);
            button.phase = PHASE_WAIT_RELEASE;
            break;
        case DeadlineKind::Double:
            emit_for(out, button, deadline.button_index, INK_GESTURE_TYPE_PRESS);
            clear_gesture(button);
            break;
        case DeadlineKind::AbLong:
            emit(out, INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_LONG);
            state.priv.mode = MODE_AB_DONE;
            break;
        case DeadlineKind::HoldLong:
            emit_for(out, button, deadline.button_index, INK_GESTURE_TYPE_HOLD_LONG);
            button.phase = PHASE_WAIT_RELEASE;
            break;
    }
}

/* Each deadline emits at most one gesture. Stops when out is full; the rest run on the next call. */
void run_due_deadlines(State &state, uint32_t now_ms, Output &out) {
    while (out.count < INK_GESTURE_OUTPUT_MAX) {
        const auto deadline = earliest_deadline(state);
        if (!deadline || !time_reached(now_ms, deadline->time_ms)) { return; }
        run_deadline(state, *deadline, out);
    }
}

/* ---- Progress ---- */

/* While A+B is held: PRESS before ab_short_ms, HOLD_AB_SHORT before ab_long_ms. */
ink_gesture_progress_t ab_progress(const State &state, uint32_t now_ms) {
    const ink_gesture_config_t &config           = state.priv.config;
    const uint32_t              ab_pressed_at_ms = state.priv.ab_pressed_at_ms;
    const bool                  past_short       = time_reached(now_ms, ab_pressed_at_ms + config.ab_short_ms);
    return {
        .modifier   = INK_GESTURE_MODIFIER_NONE,
        .button     = INK_GESTURE_BUTTON_AB,
        .on_release = past_short ? INK_GESTURE_TYPE_HOLD_AB_SHORT : INK_GESTURE_TYPE_PRESS,
        .has_next   = true,
        .next       = past_short ? INK_GESTURE_TYPE_HOLD_AB_LONG : INK_GESTURE_TYPE_HOLD_AB_SHORT,
        .start_ms   = ab_pressed_at_ms,
        .next_ms    = ab_pressed_at_ms + (past_short ? config.ab_long_ms : config.ab_short_ms),
    };
}

/* One pressed button: walk the hold ladder PRESS -> HOLD_SHORT -> HOLD -> HOLD_LONG up to now_ms. */
ink_gesture_progress_t button_progress(const State &state, uint8_t index, uint32_t now_ms) {
    struct Stage {
        uint32_t           after_ms;
        ink_gesture_type_t type;
    };

    const ink_gesture_config_t &config = state.priv.config;
    const Button               &button = state.priv.buttons[index];
    const std::array            ladder{
        Stage{config.hold_short_ms, INK_GESTURE_TYPE_HOLD_SHORT},
        Stage{config.hold_ms,       INK_GESTURE_TYPE_HOLD      },
        Stage{config.hold_long_ms,  INK_GESTURE_TYPE_HOLD_LONG },
    };

    ink_gesture_progress_t progress = {
        .modifier   = static_cast<ink_gesture_modifier_t>(button.modifier),
        .button     = static_cast<ink_gesture_button_t>(button_bit(index)),
        .on_release = INK_GESTURE_TYPE_PRESS,
        .has_next   = false,
        .next       = INK_GESTURE_TYPE_HOLD_LONG,
        .start_ms   = button.pressed_at_ms,
        .next_ms    = button.pressed_at_ms + config.hold_long_ms,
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

} // namespace

/* ---- API: config ---- */

ink_gesture_error_t ink_gesture_init(ink_gesture_state_t *state, const ink_gesture_config_t *config) {
    if (state == nullptr || config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    if (!config_valid(*config)) { return INK_GESTURE_ERROR_CONFIG; }
    *state             = {};
    state->priv.config = *config;
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_set_config(ink_gesture_state_t *state, const ink_gesture_config_t *config) {
    if (state == nullptr || config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    if (!config_valid(*config)) { return INK_GESTURE_ERROR_CONFIG; }
    state->priv.config = *config;
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_get_config(const ink_gesture_state_t *state, ink_gesture_config_t *out_config) {
    if (state == nullptr || out_config == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    *out_config = state->priv.config;
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_set_wait_mask(ink_gesture_state_t *state, ink_gesture_button_t button, ink_gesture_wait_mask_t wait_mask) {
    const int button_index = button_index_of(button);
    if (state == nullptr || button_index < 0 || (wait_mask & ~(INK_GESTURE_WAIT_DOUBLE | INK_GESTURE_WAIT_MODIFIER)) != 0) {
        return INK_GESTURE_ERROR_ARGUMENT;
    }
    Button &button_state = state->priv.buttons[button_index];
    if (button_state.wait_mask == wait_mask) { return INK_GESTURE_OK; }
    button_state.wait_mask = wait_mask;
    if (state->priv.mode == MODE_NORMAL && (button_state.phase != PHASE_IDLE || button_state.used_as_modifier)) {
        clear_gesture(button_state);
    }
    return INK_GESTURE_OK;
}

/* ---- API: edge and tick ---- */

ink_gesture_error_t ink_gesture_feed(ink_gesture_state_t *state, const ink_gesture_event_t *event, ink_gesture_output_t *out) {
    if (state == nullptr || event == nullptr || out == nullptr || event->level > INK_GESTURE_LEVEL_PRESSED) {
        return INK_GESTURE_ERROR_ARGUMENT;
    }
    const int button_index = button_index_of(event->button);
    if (button_index < 0) { return INK_GESTURE_ERROR_ARGUMENT; }
    out->count = 0;
    run_due_deadlines(*state, event->time_ms, *out);
    Button    &button  = state->priv.buttons[button_index];
    const bool pressed = event->level == INK_GESTURE_LEVEL_PRESSED;
    button.raw         = pressed;
    if (button.locked || pressed == button.stable) { return INK_GESTURE_OK; }
    if (out->count == INK_GESTURE_OUTPUT_MAX) {
        /* No room: let the debounce deadline accept the edge at time_ms on the next tick, after the due deadlines. */
        button.locked        = true;
        button.lock_until_ms = event->time_ms;
        return INK_GESTURE_OK;
    }
    accept_edge(*state, static_cast<uint8_t>(button_index), pressed, event->time_ms, *out);
    return INK_GESTURE_OK;
}

ink_gesture_error_t ink_gesture_tick(ink_gesture_state_t *state, uint32_t now_ms, ink_gesture_output_t *out) {
    if (state == nullptr || out == nullptr) { return INK_GESTURE_ERROR_ARGUMENT; }
    out->count = 0;
    run_due_deadlines(*state, now_ms, *out);
    return INK_GESTURE_OK;
}

bool ink_gesture_next_deadline(const ink_gesture_state_t *state, uint32_t *out_ms) {
    if (state == nullptr || out_ms == nullptr) { return false; }
    const auto deadline = earliest_deadline(*state);
    if (!deadline) { return false; }
    *out_ms = deadline->time_ms;
    return true;
}

/* ---- API: button index <-> code ---- */

ink_gesture_button_t ink_gesture_button_of_index(uint8_t index) {
    return index < INK_GESTURE_BUTTON_COUNT ? static_cast<ink_gesture_button_t>(button_bit(index)) : static_cast<ink_gesture_button_t>(0);
}

int8_t ink_gesture_index_of_button(ink_gesture_button_t button) {
    return static_cast<int8_t>(button_index_of(button));
}

/* ---- API: progress ---- */

bool ink_gesture_progress(const ink_gesture_state_t *state, uint32_t now_ms, ink_gesture_progress_t *out) {
    if (state == nullptr || out == nullptr) { return false; }
    if (state->priv.mode == MODE_AB) {
        *out = ab_progress(*state, now_ms);
        return true;
    }
    if (state->priv.mode != MODE_NORMAL) { return false; }
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const Button &button = state->priv.buttons[i];
        if (button.phase != PHASE_DOWN || button.used_as_modifier) { continue; }
        *out = button_progress(*state, i, now_ms);
        return true;
    }
    return false;
}
