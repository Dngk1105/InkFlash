/* Design: docs/design/hardware-variants.md */
#include "ink_bsp.h"

#include "esp_check.h"
#include "esp_log.h"
#include "ink_drv_gpio_button.h"
#include "ink_drv_uc8253.h"
#include "sdkconfig.h"

#if defined(CONFIG_INK_BOARD_BB1)
#include "driver/gpio.h"
#include "esp_adc/adc_cali.h"
#include "esp_adc/adc_cali_scheme.h"
#include "esp_adc/adc_oneshot.h"
#endif

static const char *TAG = "ink_bsp";

static bool s_initialized;

/* ---- Buttons ---- */

#define BUTTON_COUNT 2

#if defined(CONFIG_INK_BOARD_BB1)
/* BB1 (docs/hardware/boards/bb1.md): both A (GPIO8) and B (GPIO13) are RTC GPIOs. */
static const ink_drv_gpio_button_config_t s_button_pins[BUTTON_COUNT] = {
    {.pin = GPIO_NUM_8,  .active_low = true, .pull_up = true},
    {.pin = GPIO_NUM_13, .active_low = true, .pull_up = true},
};

uint64_t ink_bsp_wake_pin_mask(void) {
    return (1ULL << s_button_pins[0].pin) | (1ULL << s_button_pins[1].pin);
}

/* Active high, unlike the buttons: ext1 has one level for all its pins, so VBUS goes to ext0 (ink_platform). */
int ink_bsp_vbus_wake_pin(void) {
    return GPIO_NUM_2; /* same pin as POWER_VBUS_PIN below */
}
#else
/* BB0 (docs/hardware/boards/bb0.md). WARN: GPIO46 is a strapping pin; use the internal pull-up only. */
static const ink_drv_gpio_button_config_t s_button_pins[BUTTON_COUNT] = {
    {.pin = GPIO_NUM_8,  .active_low = true, .pull_up = true},
    {.pin = GPIO_NUM_46, .active_low = true, .pull_up = true},
};

uint64_t ink_bsp_wake_pin_mask(void) {
    return 1ULL << s_button_pins[0].pin; /* button A; GPIO46 (B) cannot wake (docs/hardware/boards/bb0.md) */
}

int ink_bsp_vbus_wake_pin(void) {
    return -1; /* DevKitC-1: no VBUS detect */
}
#endif

uint8_t ink_bsp_wake_button_mask(void) {
    const uint64_t pins = ink_bsp_wake_pin_mask();
    uint8_t        mask = 0;
    for (size_t i = 0; i < BUTTON_COUNT; i++) {
        if (pins & (1ULL << s_button_pins[i].pin)) { mask |= (uint8_t)(1U << i); }
    }
    return mask;
}

static ink_drv_gpio_button_t   s_button_drivers[BUTTON_COUNT];
static ink_hal_button_device_t s_button_devices[BUTTON_COUNT];

static esp_err_t init_buttons(void) {
    for (size_t i = 0; i < BUTTON_COUNT; i++) {
        ESP_RETURN_ON_ERROR(ink_drv_gpio_button_init(&s_button_drivers[i], &s_button_pins[i], &s_button_devices[i]), TAG, "button %u",
                            (unsigned)i);
    }
    return ESP_OK;
}

esp_err_t ink_bsp_buttons(const ink_hal_button_device_t **out_devices, size_t *out_count) {
    ESP_RETURN_ON_FALSE(out_devices && out_count, ESP_ERR_INVALID_ARG, TAG, "null arg");
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "not init");
    *out_devices = s_button_devices;
    *out_count   = BUTTON_COUNT;
    return ESP_OK;
}

/* ---- Display ---- */

#define DISPLAY_SPI_HOST SPI2_HOST

/* BB0 and BB1 share the same display pinout. The panel is write only: no MISO. */
static const gpio_num_t s_display_sclk = GPIO_NUM_4;
static const gpio_num_t s_display_mosi = GPIO_NUM_5;

static const ink_drv_uc8253_config_t s_display_pins = {
    .host  = DISPLAY_SPI_HOST,
    .cs    = GPIO_NUM_6,
    .dc    = GPIO_NUM_7,
    .reset = GPIO_NUM_15,
    .busy  = GPIO_NUM_16,
};

static ink_drv_uc8253_t         s_display_driver;
static ink_hal_display_device_t s_display_device;

static esp_err_t init_display(void) {
    const spi_bus_config_t bus_config = {
        .sclk_io_num     = s_display_sclk,
        .mosi_io_num     = s_display_mosi,
        .miso_io_num     = -1,
        .quadwp_io_num   = -1,
        .quadhd_io_num   = -1,
        .max_transfer_sz = INK_DRV_UC8253_FRAME_BYTES,
    };
    ESP_RETURN_ON_ERROR(spi_bus_initialize(DISPLAY_SPI_HOST, &bus_config, SPI_DMA_CH_AUTO), TAG, "spi_bus_initialize");
    return ink_drv_uc8253_init(&s_display_driver, &s_display_pins, &s_display_device);
}

esp_err_t ink_bsp_display(const ink_hal_display_device_t **out_device) {
    ESP_RETURN_ON_FALSE(out_device, ESP_ERR_INVALID_ARG, TAG, "null arg");
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "not init");
    *out_device = &s_display_device;
    return ESP_OK;
}

/* ---- Power ---- */

#if defined(CONFIG_INK_BOARD_BB1)

#define POWER_BATTERY_PIN      GPIO_NUM_1  /* ADC1, 1 MOhm / 1 MOhm divider (BAT/2) */
#define POWER_VBUS_PIN         GPIO_NUM_2  /* external 100 kOhm / 150 kOhm divider */
#define POWER_PERIPH_EN_PIN    GPIO_NUM_14 /* active-low load switch for 3V3_PERIPH */
#define POWER_LED_DIN_PIN      GPIO_NUM_48 /* WS2812B data; drive low when VBUS is absent */
#define POWER_I2C_SDA_PIN      GPIO_NUM_17
#define POWER_I2C_SCL_PIN      GPIO_NUM_18
#define POWER_I2S_BCLK_PIN     GPIO_NUM_9
#define POWER_I2S_WS_PIN       GPIO_NUM_10
#define POWER_I2S_MIC_DIN_PIN  GPIO_NUM_11
#define POWER_I2S_SPK_DOUT_PIN GPIO_NUM_12

#define POWER_BATTERY_EMPTY_MV   3300
#define POWER_BATTERY_FULL_MV    4200
#define POWER_BATTERY_DIVIDER    2
#define POWER_ADC_FALLBACK_MV    3100
#define POWER_ADC_FALLBACK_SCALE 4095

typedef struct {
    adc_oneshot_unit_handle_t adc_unit;
    adc_channel_t             adc_channel;
    adc_cali_handle_t         adc_cali;
} bb1_power_state_t;

static bb1_power_state_t s_power_state;

/* WARN: call before cutting 3V3_PERIPH so I2C/I2S GPIOs do not back-power the breakouts. */
static esp_err_t set_periph_bus_hiz(void) {
    const uint64_t bus_mask = (1ULL << POWER_I2C_SDA_PIN)
        | (1ULL << POWER_I2C_SCL_PIN)
        | (1ULL << POWER_I2S_BCLK_PIN)
        | (1ULL << POWER_I2S_WS_PIN)
        | (1ULL << POWER_I2S_MIC_DIN_PIN)
        | (1ULL << POWER_I2S_SPK_DOUT_PIN);
    const gpio_config_t hiz_cfg = {
        .pin_bit_mask = bus_mask,
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    return gpio_config(&hiz_cfg);
}

static esp_err_t power_read_battery_percent(void *context, uint8_t *out_percent) {
    ESP_RETURN_ON_FALSE(context != nullptr && out_percent != nullptr, ESP_ERR_INVALID_ARG, TAG, "null arg");
    const bb1_power_state_t *state = (const bb1_power_state_t *)context;
    ESP_RETURN_ON_FALSE(state->adc_unit != nullptr, ESP_ERR_INVALID_STATE, TAG, "adc not init");

    int raw = 0;
    ESP_RETURN_ON_ERROR(adc_oneshot_read(state->adc_unit, state->adc_channel, &raw), TAG, "adc_oneshot_read");

    int adc_mv = 0;
    if (state->adc_cali != nullptr) {
        ESP_RETURN_ON_ERROR(adc_cali_raw_to_voltage(state->adc_cali, raw, &adc_mv), TAG, "adc_cali_raw_to_voltage");
    } else {
        adc_mv = (raw * POWER_ADC_FALLBACK_MV) / POWER_ADC_FALLBACK_SCALE;
    }

    const int vbat_mv = adc_mv * POWER_BATTERY_DIVIDER;
    if (vbat_mv <= POWER_BATTERY_EMPTY_MV) {
        *out_percent = 0;
    } else if (vbat_mv >= POWER_BATTERY_FULL_MV) {
        *out_percent = 100;
    } else {
        *out_percent = (uint8_t)(((vbat_mv - POWER_BATTERY_EMPTY_MV) * 100) / (POWER_BATTERY_FULL_MV - POWER_BATTERY_EMPTY_MV));
    }
    return ESP_OK;
}

static esp_err_t power_is_vbus_present(void *context, bool *out_present) {
    (void)context;
    ESP_RETURN_ON_FALSE(out_present != nullptr, ESP_ERR_INVALID_ARG, TAG, "null arg");
    const bool present = gpio_get_level(POWER_VBUS_PIN) != 0;
    if (!present) {
        /* WARN: keep WS2812B DIN low without VBUS to prevent back-powering through the ESD diode. */
        ESP_RETURN_ON_ERROR(gpio_set_level(POWER_LED_DIN_PIN, 0), TAG, "led din low");
    }
    *out_present = present;
    return ESP_OK;
}

static esp_err_t power_set_periph_power(void *context, bool enable) {
    (void)context;
    if (enable) { return gpio_set_level(POWER_PERIPH_EN_PIN, 0); }
    ESP_RETURN_ON_ERROR(set_periph_bus_hiz(), TAG, "periph bus hi-Z");
    ESP_RETURN_ON_ERROR(gpio_set_level(POWER_PERIPH_EN_PIN, 1), TAG, "periph rail off");
    if (gpio_get_level(POWER_VBUS_PIN) == 0) { ESP_RETURN_ON_ERROR(gpio_set_level(POWER_LED_DIN_PIN, 0), TAG, "led din low"); }
    return ESP_OK;
}

static const ink_hal_power_operations_t s_power_operations = {
    .read_battery_percent = power_read_battery_percent,
    .is_vbus_present      = power_is_vbus_present,
    .set_periph_power     = power_set_periph_power,
};

static ink_hal_power_device_t s_power_device = {
    .operations = &s_power_operations,
    .context    = &s_power_state,
    .capabilities =
        {
                       .has_battery_adc  = true,
                       .has_vbus_detect  = true,
                       .has_periph_power = true,
                       },
};

static esp_err_t init_power(void) {
    ESP_RETURN_ON_ERROR(set_periph_bus_hiz(), TAG, "periph bus hi-Z");

    /* Preset output latches before enabling output mode to avoid glitches. */
    ESP_RETURN_ON_ERROR(gpio_set_level(POWER_LED_DIN_PIN, 0), TAG, "led din low");
    const gpio_config_t led_cfg = {
        .pin_bit_mask = 1ULL << POWER_LED_DIN_PIN,
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&led_cfg), TAG, "led din cfg");

    ESP_RETURN_ON_ERROR(gpio_set_level(POWER_PERIPH_EN_PIN, 1), TAG, "periph rail off");
    const gpio_config_t periph_en_cfg = {
        .pin_bit_mask = 1ULL << POWER_PERIPH_EN_PIN,
        .mode         = GPIO_MODE_OUTPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&periph_en_cfg), TAG, "periph en cfg");

    const gpio_config_t vbus_cfg = {
        .pin_bit_mask = 1ULL << POWER_VBUS_PIN,
        .mode         = GPIO_MODE_INPUT,
        .pull_up_en   = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type    = GPIO_INTR_DISABLE,
    };
    ESP_RETURN_ON_ERROR(gpio_config(&vbus_cfg), TAG, "vbus cfg");

    adc_unit_t    unit    = ADC_UNIT_1;
    adc_channel_t channel = ADC_CHANNEL_0;
    ESP_RETURN_ON_ERROR(adc_oneshot_io_to_channel(POWER_BATTERY_PIN, &unit, &channel), TAG, "adc_oneshot_io_to_channel");
    ESP_RETURN_ON_FALSE(unit == ADC_UNIT_1, ESP_ERR_INVALID_STATE, TAG, "battery pin must be on ADC1");

    const adc_oneshot_unit_init_cfg_t unit_cfg = {
        .unit_id = unit,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_new_unit(&unit_cfg, &s_power_state.adc_unit), TAG, "adc_oneshot_new_unit");
    s_power_state.adc_channel = channel;

    const adc_oneshot_chan_cfg_t chan_cfg = {
        .atten    = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    ESP_RETURN_ON_ERROR(adc_oneshot_config_channel(s_power_state.adc_unit, channel, &chan_cfg), TAG, "adc_oneshot_config_channel");

    const adc_cali_curve_fitting_config_t cali_cfg = {
        .unit_id  = unit,
        .chan     = channel,
        .atten    = ADC_ATTEN_DB_12,
        .bitwidth = ADC_BITWIDTH_DEFAULT,
    };
    const esp_err_t cali_err = adc_cali_create_scheme_curve_fitting(&cali_cfg, &s_power_state.adc_cali);
    if (cali_err != ESP_OK) {
        ESP_LOGW(TAG, "ADC curve fitting unavailable (%s); using linear fallback", esp_err_to_name(cali_err));
        s_power_state.adc_cali = nullptr;
    }
    return ESP_OK;
}

#else

static esp_err_t power_read_battery_percent(void *context, uint8_t *out_percent) {
    (void)context;
    ESP_RETURN_ON_FALSE(out_percent != nullptr, ESP_ERR_INVALID_ARG, TAG, "null arg");
    *out_percent = INK_HAL_POWER_BATTERY_UNKNOWN;
    return ESP_OK;
}

static esp_err_t power_is_vbus_present(void *context, bool *out_present) {
    (void)context;
    ESP_RETURN_ON_FALSE(out_present != nullptr, ESP_ERR_INVALID_ARG, TAG, "null arg");
    *out_present = true;
    return ESP_OK;
}

static esp_err_t power_set_periph_power(void *context, bool enable) {
    (void)context;
    (void)enable;
    return ESP_OK;
}

static const ink_hal_power_operations_t s_power_operations = {
    .read_battery_percent = power_read_battery_percent,
    .is_vbus_present      = power_is_vbus_present,
    .set_periph_power     = power_set_periph_power,
};

static ink_hal_power_device_t s_power_device = {
    .operations = &s_power_operations,
    .context    = nullptr,
    .capabilities =
        {
                       .has_battery_adc  = false,
                       .has_vbus_detect  = false,
                       .has_periph_power = false,
                       },
};

static esp_err_t init_power(void) {
    return ESP_OK;
}

#endif

esp_err_t ink_bsp_power(const ink_hal_power_device_t **out_device) {
    ESP_RETURN_ON_FALSE(out_device, ESP_ERR_INVALID_ARG, TAG, "null arg");
    ESP_RETURN_ON_FALSE(s_initialized, ESP_ERR_INVALID_STATE, TAG, "not init");
    *out_device = &s_power_device;
    return ESP_OK;
}

/* ---- Board init ---- */

esp_err_t ink_bsp_init(void) {
    ESP_RETURN_ON_FALSE(!s_initialized, ESP_ERR_INVALID_STATE, TAG, "already init");
    ESP_RETURN_ON_ERROR(gpio_install_isr_service(0), TAG, "gpio_install_isr_service");
    ESP_RETURN_ON_ERROR(init_buttons(), TAG, "buttons");
    /* NOTE: a failure here leaves the ISR service, buttons or SPI bus installed; no retry, because a boot error is fatal
     * (app_main aborts through ESP_ERROR_CHECK). */
    ESP_RETURN_ON_ERROR(init_power(), TAG, "power");
    ESP_RETURN_ON_ERROR(init_display(), TAG, "display");
    s_initialized = true;
    return ESP_OK;
}

const char *ink_bsp_board_name(void) {
#if defined(CONFIG_INK_BOARD_BB1)
    return "BB1";
#else
    return "BB0";
#endif
}
