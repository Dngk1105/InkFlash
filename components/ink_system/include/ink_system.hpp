/* Design: docs/design/tasks.md */
#pragma once

/*
 * Main task: holds state, receives messages from the main queue and hands each to its owner part.
 * ISRs and timer callbacks of every module only post messages to this queue.
 */
#include "esp_err.h"
#include "ink_display.h"
#include "ink_hal.h"
#include "ink_system_app.hpp"
#include "ink_system_services.hpp"

#include <cstdint>
#include <span>

namespace ink::system {

/** What app_main gives system at boot. */
struct Config {
    std::span<const ink_hal_button_device_t> buttons; /**< index 0 = A, 1 = B; must live for the whole program (input resyncs from it) */
    const ink_hal_display_device_t          *display         = nullptr;
    const ink_display_options_t             *display_options = nullptr; /**< stored display options; nullptr = defaults */
    std::span<App *const>                    apps; /**< fixed list of apps; apps[0] is Home; must live for the whole program */
    const Services                          *services      = nullptr; /**< shared services; must live for the whole program */
    uint32_t                                 idle_ms       = 0;       /**< no gesture for this long -> save and deep sleep; must not be 0 */
    uint64_t                                 wake_pin_mask = 0; /**< pins that wake the chip from deep sleep (ink_bsp_wake_pin_mask()) */
    int                           vbus_wake_pin = -1;      /**< RTC GPIO high while USB is plugged (ink_bsp_vbus_wake_pin()); -1 = none */
    const ink_hal_power_device_t *power         = nullptr; /**< board power HAL; nullptr = battery unknown */
    uint16_t (*due_count)() noexcept            = nullptr; /**< optional callback for due card count on sleep screen */
};

/**
 * @brief Create the main queue and the main task, then start input (button interrupts on) and display.
 * @par Called from
 * app_main, once, after ink_bsp_init().
 * @retval ESP_ERR_INVALID_ARG display or services is nullptr, idle_ms or wake_pin_mask is 0, there are not 2 buttons, display
 * options are invalid, or the app list is empty or has an app with no scene or a table that cannot reach BACK.
 * @retval ESP_ERR_NOT_SUPPORTED a button has no interrupt.
 * @retval ESP_ERR_INVALID_STATE already started.
 * @retval ESP_ERR_NO_MEM the main queue, a task or the frames could not be allocated.
 */
[[nodiscard]] esp_err_t start(const Config &config) noexcept;

} // namespace ink::system
