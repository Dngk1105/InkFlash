/* Design: docs/design/app-framework.md */
#pragma once

/*
 * RAII lease over one acquired frame and its bound canvas. Acquires on construction, binds the canvas when acquired,
 * unbinds automatically on scope exit if not already submitted. Main task only.
 */
extern "C" {
#include "esp_err.h"
#include "ink_display_frame.h"
#include "ink_ui.h"
}

#include <cstdint>

namespace ink {

/** Scoped frame lease binding `canvas` on construction and unbinding on destruction. */
class FrameLease {
  public:
    /**
     * @brief Acquire a frame and bind `canvas` to it.
     * @par Called from
     * Main task.
     */
    explicit FrameLease(ink_ui_canvas_t &canvas) noexcept : canvas_(&canvas), frame_(ink_display_acquire()) {
        if (frame_ != nullptr) { ink_ui_canvas_bind(canvas_, frame_); }
    }

    FrameLease(const FrameLease &)            = delete;
    FrameLease &operator=(const FrameLease &) = delete;

    /**
     * @brief Unbind `canvas` if a frame is still bound.
     * @par Called from
     * Main task.
     */
    ~FrameLease() {
        if (frame_ != nullptr) { ink_ui_canvas_bind(canvas_, nullptr); }
    }

    /** @brief True when a frame was acquired. */
    [[nodiscard]] explicit operator bool() const noexcept {
        return frame_ != nullptr;
    }

    /**
     * @brief Unbind `canvas` and submit the acquired frame.
     * @par Called from
     * Main task.
     * @retval ESP_ERR_INVALID_STATE no frame acquired or already submitted.
     * @retval ESP_ERR_INVALID_ARG intent is out of range.
     */
    [[nodiscard]] esp_err_t submit(uint32_t input_ms, ink_display_intent_t intent, uint8_t flags = 0) noexcept {
        if (frame_ == nullptr) { return ESP_ERR_INVALID_STATE; }
        uint8_t *buffer = frame_;
        frame_          = nullptr;
        ink_ui_canvas_bind(canvas_, nullptr);
        return ink_display_submit(buffer, input_ms, intent, flags);
    }

  private:
    ink_ui_canvas_t *canvas_;
    uint8_t         *frame_;
};

} // namespace ink
