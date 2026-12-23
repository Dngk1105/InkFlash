/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Which glyphs the bar shows for the buttons. A glyph appears as soon as a button goes down; while it is held, each
 * threshold adds its glyph and nothing is taken away, so the panel only gets more ink. After release the glyphs stay
 * for kBarRevertMs, then go back to idle in one step of their own.
 * Pure C++23, zero ESP-IDF include, zero heap allocation; the caller owns the Bar instance.
 */
#include "ink_gesture_types.h"
#include "ink_kit.h"

#include <cstdint>
#include <optional>

namespace ink {

inline constexpr uint32_t kBarRevertMs = 1000; /**< idle glyph this long after the last release, ms */

/** Pure C++23 state machine deciding which glyphs the bar shows. */
class Bar {
  public:
    /**
     * @brief Idle glyph, no deadline.
     * @par Called from
     * Main task, once at boot.
     */
    void reset() noexcept;

    /**
     * @brief Turn the glyph of a plain press on or off (Settings). Holds, double press and modifier always show.
     * @par Called from
     * Main task, at boot and when the settings change.
     */
    void set_show_press(bool show) noexcept;

    /**
     * @brief Add an emitted gesture. Most are on the bar already from on_progress(); this covers a double press, which
     *        is only known at its end.
     * @par Called from
     * Main task, before the command of the gesture runs.
     */
    void on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept;

    /**
     * @brief Follow the buttons. The first glyph of a hold replaces what is left of the previous one.
     * @par Called from
     * Main task, after every input message.
     * @param progress nullptr = nothing is held.
     */
    void on_progress(const ink_gesture_progress_t *progress, uint32_t now_ms) noexcept;

    /**
     * @brief Go back to the idle glyph if the deadline is due.
     * @par Called from
     * Main task, when the timer set from next_deadline() expires.
     */
    void tick(uint32_t now_ms) noexcept;

    /**
     * @brief Get the revert deadline, to set the timer.
     * @par Called from
     * Main task.
     * @return Revert deadline in ms, or std::nullopt if no deadline is pending.
     */
    [[nodiscard]] std::optional<uint32_t> next_deadline() const noexcept;

    /**
     * @brief Glyphs to draw on top of each other; the idle glyph is always one of them.
     * @par Called from
     * Main task.
     */
    [[nodiscard]] ink_kit_gesture_t glyphs() const noexcept;

  private:
    void show(const ink_gesture_t &gesture, bool starts_over) noexcept;

    ink_kit_gesture_t       glyphs_      = INK_KIT_GESTURE_IDLE;
    std::optional<uint32_t> deadline_ms_ = std::nullopt;
    bool                    is_held_     = false; /* a glyph of the hold in progress is shown */
    bool                    show_press_  = true;
};

} // namespace ink
