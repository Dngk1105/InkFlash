/* Design: docs/design/hardware-variants.md */
#pragma once

/*
 * Interface between upper layers and board power hardware (battery ADC, VBUS detect, peripheral load switch).
 * Boards without a given feature report it as false in capabilities and return safe defaults.
 */
#include "esp_err.h"
#include <stdbool.h>
#include <stdint.h>

#define INK_HAL_POWER_BATTERY_UNKNOWN 0xFFu /**< battery level cannot be measured on this board */

/** What power hardware the board provides. */
typedef struct {
    bool has_battery_adc;  /**< battery level can be read through read_battery_percent */
    bool has_vbus_detect;  /**< USB VBUS presence can be read through is_vbus_present */
    bool has_periph_power; /**< peripheral rail can be switched through set_periph_power */
} ink_hal_power_capabilities_t;

/** Power operations; `context` is the board driver's own state. */
typedef struct {
    /**
     * @brief Read battery charge percentage, 0..100, or INK_HAL_POWER_BATTERY_UNKNOWN if unavailable.
     * @par Called from
     * Main task, after ink_bsp_init().
     * @param context Driver state pointer.
     * @param out_percent Output percentage, 0..100 or INK_HAL_POWER_BATTERY_UNKNOWN; must not be NULL.
     * @retval ESP_ERR_INVALID_ARG out_percent is NULL or device is not initialized.
     * @retval other ADC read error.
     */
    esp_err_t (*read_battery_percent)(void *context, uint8_t *out_percent);
    /**
     * @brief Check whether USB VBUS power is currently present.
     * @par Called from
     * Main task, after ink_bsp_init().
     * @param context Driver state pointer.
     * @param out_present Set true if VBUS is present (or assumed present on boards without detection); must not be NULL.
     * @retval ESP_ERR_INVALID_ARG out_present is NULL.
     */
    esp_err_t (*is_vbus_present)(void *context, bool *out_present);
    /**
     * @brief Enable or disable the switched peripheral power rail.
     * @par Called from
     * Main task, after ink_bsp_init().
     * @param context Driver state pointer.
     * @param enable true turns the rail on; false puts shared peripheral buses in safe state and turns the rail off.
     * @retval other GPIO configuration error.
     */
    esp_err_t (*set_periph_power)(void *context, bool enable);
} ink_hal_power_operations_t;

/** Power device handle exposed by the BSP. */
typedef struct {
    const ink_hal_power_operations_t *operations;
    void                             *context;
    ink_hal_power_capabilities_t      capabilities;
} ink_hal_power_device_t;
