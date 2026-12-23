/* Design: docs/design/tasks.md */
#include "ink_platform.h"

#include "esp_attr.h"
#include "esp_check.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "esp_rom_crc.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "ink_platform";

/* ---- Time ---- */

uint32_t IRAM_ATTR ink_platform_now_ms(void) {
    return (uint32_t)(esp_timer_get_time() / 1000);
}

/* ---- One-shot timer ---- */
/* ink_platform_timer_t is an esp_timer_handle_t, cast both ways. */

esp_err_t ink_platform_timer_create(ink_platform_timer_callback_t callback, void *user_data, const char *name,
                                    ink_platform_timer_t *out_timer) {
    ESP_RETURN_ON_FALSE(callback && out_timer, ESP_ERR_INVALID_ARG, TAG, "null arg");
    const esp_timer_create_args_t timer_args = {
        .callback        = callback,
        .arg             = user_data,
        .dispatch_method = ESP_TIMER_TASK,
        .name            = name,
    };
    esp_timer_handle_t handle = nullptr;
    ESP_RETURN_ON_ERROR(esp_timer_create(&timer_args, &handle), TAG, "esp_timer_create");
    *out_timer = (ink_platform_timer_t)handle;
    return ESP_OK;
}

esp_err_t ink_platform_timer_start(ink_platform_timer_t timer, uint32_t delay_ms) {
    ESP_RETURN_ON_FALSE(timer, ESP_ERR_INVALID_ARG, TAG, "null timer");
    ESP_RETURN_ON_ERROR(ink_platform_timer_stop(timer), TAG, "stop");
    return esp_timer_start_once((esp_timer_handle_t)timer, (uint64_t)delay_ms * 1000);
}

esp_err_t ink_platform_timer_stop(ink_platform_timer_t timer) {
    ESP_RETURN_ON_FALSE(timer, ESP_ERR_INVALID_ARG, TAG, "null timer");
    const esp_err_t error = esp_timer_stop((esp_timer_handle_t)timer);
    /* ESP_ERR_INVALID_STATE: the timer is not running */
    return error == ESP_ERR_INVALID_STATE ? ESP_OK : error;
}

/* ---- RTC slots ---- */
/* Based on: templates/components/ink_periph_examples/deep_sleep.c (RTC_DATA_ATTR, ext1 _io, reset reason). */

/* REVIEW(platform): sizes picked by hand; header 12 B, scene snapshot 40 B, the rest of APP is app-level state. */
#define RTC_SLOT_SYSTEM_BYTES 32
#define RTC_SLOT_APP_BYTES    256
#define RTC_SLOT_COVER_BYTES  512
#define RTC_BYTES             (RTC_SLOT_SYSTEM_BYTES + RTC_SLOT_APP_BYTES + RTC_SLOT_COVER_BYTES)

static const uint16_t s_rtc_slot_sizes[INK_PLATFORM_RTC_SLOT_COUNT] = {
    [INK_PLATFORM_RTC_SLOT_SYSTEM] = RTC_SLOT_SYSTEM_BYTES,
    [INK_PLATFORM_RTC_SLOT_APP]    = RTC_SLOT_APP_BYTES,
    [INK_PLATFORM_RTC_SLOT_COVER]  = RTC_SLOT_COVER_BYTES,
};

static_assert(RTC_BYTES <= 8192, "snapshots must fit RTC slow memory (8 KB)");

static RTC_DATA_ATTR uint32_t s_rtc_words[RTC_BYTES / 4]; /* uint32_t: every slot starts 4-byte aligned */

esp_err_t ink_platform_rtc_slot(ink_platform_rtc_slot_t slot, uint8_t **out_bytes, size_t *out_size) {
    ESP_RETURN_ON_FALSE(slot < INK_PLATFORM_RTC_SLOT_COUNT && out_bytes && out_size, ESP_ERR_INVALID_ARG, TAG, "bad arg");
    size_t offset = 0;
    for (uint8_t i = 0; i < slot; i++) { offset += s_rtc_slot_sizes[i]; }
    *out_bytes = (uint8_t *)s_rtc_words + offset;
    *out_size  = s_rtc_slot_sizes[slot];
    return ESP_OK;
}

uint32_t ink_platform_crc32(const uint8_t *data, size_t length) {
    return esp_rom_crc32_le(0, data, (uint32_t)length);
}

/* ---- Reset reason and deep sleep ---- */

bool ink_platform_woke_from_deep_sleep(void) {
    return esp_reset_reason() == ESP_RST_DEEPSLEEP;
}

/* REVIEW(platform): 5 s picked by hand; a hold kept longer on every wake button wakes the machine again at release. */
#define RELEASE_TIMEOUT_MS 5000
#define RELEASE_POLL_MS    20

/* Pins of the mask that read low (a button to GND still pressed). */
static uint64_t pins_low(uint64_t pin_mask) {
    uint64_t low_mask = 0;
    for (int pin = 0; pin < GPIO_NUM_MAX; pin++) {
        if ((pin_mask & (1ULL << pin)) && gpio_get_level(pin) == 0) { low_mask |= 1ULL << pin; }
    }
    return low_mask;
}

/* HOLD_AB_LONG fires before the buttons are released, so wait for that. The wait is bounded: a stuck button (shorted,
 * jammed in a bag) must not keep the machine awake until the battery is empty. Returns the pins still low. */
static uint64_t wait_for_release(uint64_t pin_mask) {
    const uint32_t start_ms = ink_platform_now_ms();
    uint64_t       low_mask = pins_low(pin_mask);
    if (low_mask != 0) { ESP_LOGI(TAG, "deep sleep: waiting for the wake buttons to be released"); }
    while (low_mask != 0 && ink_platform_now_ms() - start_ms < RELEASE_TIMEOUT_MS) {
        vTaskDelay(pdMS_TO_TICKS(RELEASE_POLL_MS));
        low_mask = pins_low(pin_mask);
    }
    return low_mask;
}

/* ext1 is level triggered with one level for all its pins (no per-pin mode on ESP32-S3), so a stuck pin armed on
 * ANY_LOW wakes the chip at once. Arm the released buttons on ANY_LOW; with none released, arm all on ANY_HIGH so that
 * letting go wakes the machine. An armed button that changes between the check and sleep entry is at its wake level when
 * the chip sleeps, so it wakes at once.
 * TODO(platform): test a stuck button on BB0 (ANY_HIGH) and BB1 (one stuck, both stuck); measure the sleep current. */
static void arm_wake_buttons(uint64_t pin_mask, uint64_t stuck_mask) {
    const uint64_t                     released_mask = pin_mask & ~stuck_mask;
    const uint64_t                     armed_mask    = released_mask != 0 ? released_mask : pin_mask;
    const esp_sleep_ext1_wakeup_mode_t level         = released_mask != 0 ? ESP_EXT1_WAKEUP_ANY_LOW : ESP_EXT1_WAKEUP_ANY_HIGH;
    /* unsigned long: RTC GPIOs are GPIO0-21 */
    if (stuck_mask != 0) { ESP_LOGW(TAG, "wake buttons stuck low: pin mask 0x%lx", (unsigned long)stuck_mask); }
    for (int pin = 0; pin < GPIO_NUM_MAX; pin++) {
        if (!(pin_mask & (1ULL << pin))) { continue; }
        rtc_gpio_init(pin); /* first: it turns on the RTC IO clock that the pull settings need */
        rtc_gpio_pulldown_dis(pin);
        if (armed_mask & (1ULL << pin)) {
            rtc_gpio_pullup_en(pin); /* button to GND: holds the pin high during sleep once released */
        } else {
            /* A pull-up into a shorted pin draws about 73 uA (3.3 V / 45 kOhm typ), against 8 uA for the sleeping chip
             * (docs/hardware/parts/esp32-s3-wroom-1/). */
            /* WARN: not rtc_gpio_isolate(): boot releases the hold of ext1 pins only, so this button would stay dead
             * after wake. */
            rtc_gpio_pullup_dis(pin);
        }
    }
    ESP_ERROR_CHECK_WITHOUT_ABORT(esp_sleep_enable_ext1_wakeup_io(armed_mask, level));
}

/* VBUS is active high and ext1 is taken by the buttons, so it uses ext0. ext0 is level triggered: arm the level opposite
 * to now, or sleeping with USB plugged wakes the chip at once. Plug in wakes, and unplug wakes once so the next plug in
 * is armed again. */
static void arm_wake_vbus(int vbus_pin) {
    const int wake_level = gpio_get_level(vbus_pin) != 0 ? 0 : 1;
    rtc_gpio_pullup_dis(vbus_pin);
    rtc_gpio_pulldown_dis(vbus_pin);
    ESP_ERROR_CHECK_WITHOUT_ABORT(esp_sleep_enable_ext0_wakeup(vbus_pin, wake_level));
}

void ink_platform_deep_sleep(uint64_t wake_pin_mask, int vbus_pin) {
    const uint64_t stuck_mask = wait_for_release(wake_pin_mask);
    arm_wake_buttons(wake_pin_mask, stuck_mask);
    if (vbus_pin >= 0) { arm_wake_vbus(vbus_pin); }
    esp_deep_sleep_start();
}
