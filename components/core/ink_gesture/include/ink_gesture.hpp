/* Design: docs/design/input/input.md */
#pragma once

/*
 * Button edges -> gestures. Never reads the clock: the caller passes time in every call and ticks at next_deadline().
 * Pure C++23, zero ESP-IDF include, zero heap allocation; the caller owns the GestureMachine instance.
 * C callers (input) use the C facade in ink_gesture.h, which wraps this class.
 */
#include "ink_gesture_types.h"
#include <array>
#include <cstdint>
#include <expected>
#include <optional>
#include <span>

namespace ink {

/** Result of GestureMachine::feed(): the gestures emitted, or why the edge was rejected. */
using GestureResult = std::expected<ink_gesture_output_t, ink_gesture_error_t>;

/** Result of a GestureMachine call that returns nothing on success. */
using GestureStatus = std::expected<void, ink_gesture_error_t>;

/** Gestures of one feed() or tick() call, in time order. */
[[nodiscard]] inline std::span<const ink_gesture_t> gesture_items(const ink_gesture_output_t &out) noexcept {
    return {out.items, out.count};
}

/**
 * @brief Convert a button index (0 = A, 1 = B; the order bsp lists buttons in) to its button code.
 * @return std::nullopt if index >= INK_GESTURE_BUTTON_COUNT.
 */
[[nodiscard]] constexpr std::optional<ink_gesture_button_t> gesture_button_of_index(std::size_t index) noexcept {
    if (index >= INK_GESTURE_BUTTON_COUNT) { return std::nullopt; }
    return static_cast<ink_gesture_button_t>(1u << index);
}

/**
 * @brief Convert a button code to its index (A -> 0, B -> 1).
 * @return std::nullopt unless button is exactly one known button.
 */
[[nodiscard]] constexpr std::optional<uint8_t> gesture_index_of_button(ink_gesture_button_t button) noexcept {
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        if (button == (1u << i)) { return i; }
    }
    return std::nullopt;
}

/** Pure C++23 state machine: debounce per button, then gestures per button and A+B. */
class GestureMachine {
  public:
    /**
     * @brief Build a machine with every button idle.
     * @par Called from
     * Input, at boot.
     * @return The machine.
     * @retval INK_GESTURE_ERROR_CONFIG config is invalid.
     */
    [[nodiscard]] static std::expected<GestureMachine, ink_gesture_error_t> create(const ink_gesture_config_t &config) noexcept;

    /**
     * @brief Change thresholds at run time; gestures in progress use the new values at once.
     * @par Called from
     * Main task (input, from the Settings app).
     * @retval INK_GESTURE_ERROR_CONFIG config is invalid; the old config stays.
     */
    [[nodiscard]] GestureStatus set_config(const ink_gesture_config_t &config) noexcept;

    /** @brief Current thresholds. */
    [[nodiscard]] const ink_gesture_config_t &config() const noexcept {
        return config_;
    }

    /**
     * @brief Set the wait mask of one button.
     *
     * A changed mask drops the gesture in progress on that button; the button must be released before the next gesture.
     * @par Called from
     * Main task (system, when an app opens or the scene changes).
     * @retval INK_GESTURE_ERROR_ARGUMENT button is not A or B, or wait_mask has unknown bits.
     */
    [[nodiscard]] GestureStatus set_wait_mask(ink_gesture_button_t button, ink_gesture_wait_mask_t wait_mask) noexcept;

    /**
     * @brief Feed one edge.
     *
     * Runs deadlines due before event.time_ms first, so gestures come out in time order.
     * @par Called from
     * Main task, on every edge.
     * @return Gestures emitted; count may be 0.
     * @retval INK_GESTURE_ERROR_ARGUMENT button is not A or B, or level is unknown.
     */
    [[nodiscard]] GestureResult feed(const ink_gesture_event_t &event) noexcept;

    /**
     * @brief Run every deadline due at now_ms.
     * @par Called from
     * Main task, when the timer set from next_deadline() expires.
     */
    [[nodiscard]] ink_gesture_output_t tick(uint32_t now_ms) noexcept;

    /**
     * @brief Earliest deadline, to set the timer.
     * @par Called from
     * Main task, after every feed and tick.
     * @return std::nullopt if no deadline is pending (no timer needed).
     */
    [[nodiscard]] std::optional<uint32_t> next_deadline() const noexcept;

    /**
     * @brief Gesture being held at now_ms. Read only; emits nothing.
     * @par Called from
     * Main task.
     * @return std::nullopt if nothing is held.
     */
    [[nodiscard]] std::optional<ink_gesture_progress_t> progress(uint32_t now_ms) const noexcept;

  private:
    enum class Phase : uint8_t {
        Idle,        /**< released, nothing in progress */
        Down,        /**< pressed; gesture type not decided yet */
        UpWait,      /**< released, waiting for a second press */
        WaitRelease, /**< waiting for release; emits nothing */
    };

    enum class Mode : uint8_t {
        Normal,
        Ab,     /**< A+B held */
        AbDone, /**< HOLD_AB_LONG emitted; waiting until both are released */
        Block,  /**< ignore everything until both are released */
    };

    struct ButtonState {
        Phase    phase            = Phase::Idle;
        uint8_t  wait_mask        = INK_GESTURE_WAIT_NONE;
        uint8_t  modifier         = INK_GESTURE_MODIFIER_NONE; /**< modifier latched at press */
        bool     stable           = false;                     /**< level after debounce; true = pressed */
        bool     raw              = false;                     /**< level of the latest edge */
        bool     locked           = false;                     /**< within debounce_ms after an accepted edge */
        bool     used_as_modifier = false;                     /**< acting as modifier for the other button */
        uint32_t lock_until_ms    = 0;
        uint32_t pressed_at_ms    = 0;
        uint32_t released_at_ms   = 0;
    };

    enum class DeadlineKind : uint8_t {
        Debounce,
        Double,
        AbLong,
        HoldLong
    };

    struct Deadline {
        DeadlineKind kind;
        uint8_t      button_index;
        uint32_t     time_ms;
    };

    explicit GestureMachine(const ink_gesture_config_t &config) noexcept : config_(config) {
    }

    static void clear_gesture(ButtonState &button) noexcept;

    /* Private steps of feed() and tick() add their gestures to pending_ instead of taking an out parameter. */
    void on_press(uint8_t index, uint32_t time_ms) noexcept;
    void press_single(uint8_t index, uint32_t time_ms, uint8_t modifier) noexcept;
    void flush_pending_press(uint8_t index) noexcept;
    void on_release(uint8_t index, uint32_t time_ms) noexcept;
    void accept_edge(uint8_t index, bool pressed, uint32_t time_ms) noexcept;
    void run_deadline(const Deadline &deadline) noexcept;
    void run_due_deadlines(uint32_t now_ms) noexcept;
    void emit(uint8_t modifier, uint8_t button, ink_gesture_type_t type) noexcept;
    void emit_for(uint8_t index, ink_gesture_type_t type) noexcept;

    [[nodiscard]] std::optional<Deadline> earliest_deadline() const noexcept;
    [[nodiscard]] ink_gesture_progress_t  ab_progress(uint32_t now_ms) const noexcept;
    [[nodiscard]] ink_gesture_progress_t  button_progress(uint8_t index, uint32_t now_ms) const noexcept;

    ink_gesture_config_t                              config_;
    std::array<ButtonState, INK_GESTURE_BUTTON_COUNT> buttons_{};
    Mode                                              mode_             = Mode::Normal;
    uint32_t                                          ab_pressed_at_ms_ = 0; /**< press time of the second button of A+B */
    /** Gestures of the feed() or tick() in progress; each call clears it first. */
    ink_gesture_output_t pending_{};
};

} // namespace ink
