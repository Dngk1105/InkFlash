/* Design: docs/design/app-framework.md */
#pragma once

/*
 * RAII lease over one acquired frame and its bound canvas. Acquires on construction, binds the canvas when acquired,
 * unbinds and gives the frame back on scope exit if it was not submitted. Main task only.
 */
#include "esp_err.h"
#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_platform.h"
#include "ink_system_app.hpp"
#include "ink_ui.h"

#include <cstdint>
#include <utility>

namespace ink {

/** Scoped frame lease binding `canvas` on construction; destruction unbinds it and cancels an unsubmitted frame. */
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
     * @brief Unbind `canvas` and cancel the frame if it was not submitted.
     * @par Called from
     * Main task.
     */
    ~FrameLease() {
        if (frame_ == nullptr) { return; }
        ink_ui_canvas_bind(canvas_, nullptr);
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_display_cancel(frame_));
    }

    /** @brief True when a frame was acquired. */
    [[nodiscard]] explicit operator bool() const noexcept {
        return frame_ != nullptr;
    }

    /**
     * @brief Unbind `canvas` and submit the acquired frame. If submit fails, the destructor cancels the frame.
     * @par Called from
     * Main task.
     * @retval ESP_ERR_INVALID_STATE no frame acquired or already submitted.
     * @retval ESP_ERR_INVALID_ARG intent is out of range.
     */
    [[nodiscard]] esp_err_t submit(uint32_t input_ms, ink_display_intent_t intent, uint8_t flags = 0) noexcept {
        if (frame_ == nullptr) { return ESP_ERR_INVALID_STATE; }
        ink_ui_canvas_bind(canvas_, nullptr);
        const esp_err_t error = ink_display_submit(frame_, input_ms, intent, flags);
        if (error == ESP_OK) { frame_ = nullptr; }
        return error;
    }

  private:
    ink_ui_canvas_t *canvas_;
    uint8_t         *frame_;
};

/**
 * @brief Acquire a frame, call `draw()` with `canvas` bound to it, submit. Errors are logged under `tag`.
 * @par Called from
 * Main task.
 * @param draw Callable without arguments; runs before this function returns, so it can capture by reference.
 * @return ESP_ERR_INVALID_STATE if no frame was acquired (`draw` is not called), else the result of submit.
 */
template <class Draw>
esp_err_t draw_frame(ink_ui_canvas_t &canvas, const char *tag, ink_display_intent_t intent, uint8_t flags, Draw &&draw) noexcept {
    FrameLease lease{canvas};
    if (!lease) {
        ESP_LOGE(tag, "acquire");
        return ESP_ERR_INVALID_STATE;
    }
    std::forward<Draw>(draw)();
    const esp_err_t error = lease.submit(ink_platform_now_ms(), intent, flags);
    if (error != ESP_OK) { ESP_LOGE(tag, "submit: %s", esp_err_to_name(error)); }
    return error;
}

/**
 * @brief Draw one whole screen of an app: `draw(canvas, rect)` for the content, then the bar; submit.
 * @par Called from
 * Main task, from a scene.
 * @param intent PAGE for another screen, TEXT for new text on the same one, UI for a focus or a small value.
 * @return As draw_frame().
 */
template <class Draw> esp_err_t draw_screen(const char *tag, ink_display_intent_t intent, Draw &&draw) noexcept {
    const system::FrameOptions options = system::frame_options(intent);
    return draw_frame(system::canvas(), tag, options.intent, options.flags, [&] {
        std::forward<Draw>(draw)(&system::canvas(), system::content_rect());
        system::draw_bar();
    });
}

} // namespace ink
