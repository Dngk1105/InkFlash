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

#include <array>
#include <cstdint>
#include <span>

namespace ink::system {

/** Text of the sleep screen, kept in RTC memory so the same pixels can be drawn again after wake.
 * WARN: a change needs a new kCoverSlotVersion (ink_system_sleep.cpp). */
struct SleepCover {
    uint16_t              tomorrow; /**< cards due tomorrow */
    uint8_t               has_card; /**< 0 = only the number of cards is shown */
    uint8_t               reserved;
    std::array<char, 64>  word;    /**< UTF-8, terminated; U+00AD where the word may be broken */
    std::array<char, 64>  ipa;     /**< part of speech and pronunciation */
    std::array<char, 128> meaning; /**< UTF-8, terminated */
    std::array<char, 192> example; /**< UTF-8, terminated */
};

/** What app_main gives system at boot. */
struct Config {
    std::span<const ink_hal_button_device_t> buttons; /**< index 0 = A, 1 = B; must live for the whole program (input resyncs from it) */
    const ink_hal_display_device_t          *display         = nullptr;
    const ink_display_options_t             *display_options = nullptr; /**< stored display options; nullptr = defaults */
    std::span<App *const>                    apps; /**< fixed list of apps; apps[0] is Home; must live for the whole program */
    const Services                          *services      = nullptr; /**< shared services; must live for the whole program */
    uint32_t                                 idle_ms       = 0;       /**< no gesture for this long -> sleep; 0 = the user's setting */
    uint64_t                                 wake_pin_mask = 0; /**< pins that wake the chip from deep sleep (ink_bsp_wake_pin_mask()) */
    uint8_t                       wake_buttons      = 0;  /**< the same as buttons, bit 0 = A, bit 1 = B (ink_bsp_wake_button_mask()) */
    int                           vbus_wake_pin     = -1; /**< RTC GPIO high while USB is plugged (ink_bsp_vbus_wake_pin()); -1 = none */
    const ink_hal_power_device_t *power             = nullptr; /**< board power HAL; nullptr = battery unknown */
    void (*sleep_cover)(SleepCover &cover) noexcept = nullptr; /**< fills a zeroed cover before sleep; nullptr = no card, 0 cards */
};

/**
 * @brief Create the main queue and the main task, then start input (button interrupts on) and display.
 * @par Called from
 * app_main, once, after ink_bsp_init().
 * @retval ESP_ERR_INVALID_ARG display or services is nullptr, wake_pin_mask is 0, there are not 2 buttons, display
 * options are invalid, or the app list is empty or has an app with no scene or a table that cannot reach BACK.
 * @retval ESP_ERR_NOT_SUPPORTED a button has no interrupt.
 * @retval ESP_ERR_INVALID_STATE already started.
 * @retval ESP_ERR_NO_MEM the main queue, a task or the frames could not be allocated.
 */
[[nodiscard]] esp_err_t start(const Config &config) noexcept;

} // namespace ink::system
