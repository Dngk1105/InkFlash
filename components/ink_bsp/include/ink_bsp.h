/* Design: docs/design/hardware-variants.md */
#pragma once

/* Pin map and drivers of the board. Upper layers get devices through the ink_hal interfaces only. */
#include "esp_err.h"
#include "ink_hal.h"
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief Init every driver from the pin map.
 * @par Called from
 * app_main, once, before any other ink_bsp function.
 * @retval ESP_ERR_INVALID_STATE already initialized.
 * @return Other codes come from the drivers, spi_bus_initialize() or gpio_install_isr_service(). Any error is fatal:
 *         nothing is rolled back, so the call cannot be retried.
 */
esp_err_t ink_bsp_init(void);

/**
 * @brief Get the board code printed on the PCB (docs/design/hardware-variants.md), e.g. "BB0".
 * @par Called from
 * app_main, for the boot log line.
 * @return Board code; never NULL.
 */
const char *ink_bsp_board_name(void);

/**
 * @brief Get the button devices of the board; index 0 = A, 1 = B.
 * @par Called from
 * app_main, after ink_bsp_init().
 * @retval ESP_ERR_INVALID_ARG a pointer is NULL.
 * @retval ESP_ERR_INVALID_STATE not initialized.
 */
esp_err_t ink_bsp_buttons(const ink_hal_button_device_t **out_devices, size_t *out_count);

/**
 * @brief Get the pins that wake the chip from deep sleep (bit n = GPIOn). BB0: button A only (GPIO46 is not an RTC
 *        GPIO). BB1: buttons A and B (both are RTC GPIOs).
 * @par Called from
 * app_main.
 * @return Pin mask; never 0.
 */
uint64_t ink_bsp_wake_pin_mask(void);

/**
 * @brief Which buttons ink_bsp_wake_pin_mask() stands for, so the sleep screen can name them.
 * @par Called from
 * app_main.
 * @return Bit 0 = A, bit 1 = B; never 0.
 */
uint8_t ink_bsp_wake_button_mask(void);

/**
 * @brief Get the RTC GPIO that reads high while USB VBUS is present, used as a second deep sleep wake source.
 *        BB0: none. BB1: GPIO2 (100 kOhm / 150 kOhm divider from VBUS).
 * @par Called from
 * app_main.
 * @return GPIO number, or -1 when the board has no VBUS wake.
 */
int ink_bsp_vbus_wake_pin(void);

/**
 * @brief Get the display device of the board.
 * @par Called from
 * app_main, after ink_bsp_init().
 * @retval ESP_ERR_INVALID_ARG out_device is NULL.
 * @retval ESP_ERR_INVALID_STATE not initialized.
 */
esp_err_t ink_bsp_display(const ink_hal_display_device_t **out_device);

/**
 * @brief Get the power device of the board.
 * @par Called from
 * app_main, after ink_bsp_init().
 * @retval ESP_ERR_INVALID_ARG out_device is NULL.
 * @retval ESP_ERR_INVALID_STATE not initialized.
 */
esp_err_t ink_bsp_power(const ink_hal_power_device_t **out_device);

#ifdef __cplusplus
}
#endif
