/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Which gesture pictures the bar shows: emitted gestures and the gesture being held in, one look out. A look from an
 * emitted gesture goes back to idle kBarRevertMs later; a held look lasts until the buttons are released.
 * Pure C++23, zero ESP-IDF include, zero heap allocation; the caller owns the Bar instance.
 */
#include "ink_gesture_types.h"
#include <array>
#include <cstdint>
#include <optional>

namespace ink {

inline constexpr uint32_t kBarRevertMs = 1000; /**< idle look this long after the last emitted gesture, ms */

/** Picture of one button. */
enum class BarButton : uint8_t {
    Idle = 0,
    Press,
    DoublePress,
    HoldShort,
    Hold,
    HoldLong,
    Reach,    /**< one half of A+B */
    Modifier, /**< held while the other button made the gesture */
};

/** What the bar shows. */
struct BarLook {
    std::array<BarButton, INK_GESTURE_BUTTON_COUNT> buttons{};       /**< index 0 = A, 1 = B */
    bool                                            hug     = false; /**< A+B held: covers both buttons and the middle */
    bool                                            is_held = false; /**< look of a gesture still held */
    ink_gesture_t                                   held{};          /**< gesture emitted if released now; valid when is_held */
};

/** Pure C++23 state machine deciding which gesture picture the bar shows. */
class Bar {
  public:
    /**
     * @brief Reset to idle look with no deadline.
     * @par Called from
     * Main task, once at boot.
     */
    void reset() noexcept;

    /**
     * @brief Show an emitted gesture and start the revert deadline.
     * @par Called from
     * Main task, before the command of the gesture runs.
     */
    void on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept;

    /**
     * @brief Show the gesture being held. A press shorter than the first hold threshold changes nothing.
     * @par Called from
     * Main task, after every input message.
     * @param progress nullptr = nothing is held.
     */
    void on_progress(const ink_gesture_progress_t *progress) noexcept;

    /**
     * @brief Go back to the idle look if the deadline is due.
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
     * @brief Current look.
     * @par Called from
     * Main task.
     */
    [[nodiscard]] const BarLook &look() const noexcept;

  private:
    BarLook  look_{};
    bool     has_deadline_ = false;
    uint32_t deadline_ms_  = 0;
};

} // namespace ink
