/* Design: docs/design/display/display.md */
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ink_display_internal.h"
#include "ink_frame_slots.h"
#include <string.h>

static const char *TAG = "ink_display";

#define TASK_STACK_BYTES 4096 /* stack in internal RAM (xTaskCreatePinnedToCore default) */
#define TASK_PRIORITY    5

/* ---- State ---- */

static frame_t s_frames[INK_FRAME_SLOTS_COUNT];

/* Written by ink_display_start() before the display task exists; read only afterwards. task != nullptr means started. */
static struct {
    ink_hal_display_device_t      device;
    size_t                        frame_bytes;
    ink_display_report_callback_t on_report;
    void                         *user_data;
    TaskHandle_t                  task;
} s_setup;

/* Main task and display task: every access holds s_lock. */
static portMUX_TYPE s_lock = portMUX_INITIALIZER_UNLOCKED;

static struct {
    ink_frame_slots_state_t slots;
    ink_display_options_t   requested_options;
} s_shared;

/* Buffers allocated in ink_display_start() and handed to the display task (display_task_init); kept here to free them
 * on the failure path. */
static struct {
    uint8_t *old_plane; /* separate old plane (cleanup) */
    uint8_t *pixels;    /* policy pixel_state, PSRAM */
} s_buffers;

static void lock(void) {
    taskENTER_CRITICAL(&s_lock);
}

static void unlock(void) {
    taskEXIT_CRITICAL(&s_lock);
}

/* ---- Options ---- */

esp_err_t ink_display_set_options(const ink_display_options_t *options) {
    if (s_setup.task == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (options == nullptr || !display_options_valid(options, &s_setup.device.capabilities)) { return ESP_ERR_INVALID_ARG; }
    lock();
    s_shared.requested_options = *options;
    unlock();
    xTaskNotify(s_setup.task, NOTIFY_OPTIONS, eSetBits);
    return ESP_OK;
}

/* ---- Frame info, acquire and submit (main task) ---- */

static_assert(INK_DISPLAY_FLAG_DEFER_CLEANUP == INK_DISPLAY_POLICY_FLAG_DEFER_CLEANUP, "frame flag differs from policy flag");
static_assert(INK_DISPLAY_FLAG_BEFORE_SLEEP == INK_DISPLAY_POLICY_FLAG_BEFORE_SLEEP, "frame flag differs from policy flag");
static_assert(INK_DISPLAY_FLAG_REDRAW_WINDOW == INK_DISPLAY_POLICY_FLAG_REDRAW_WINDOW, "frame flag differs from policy flag");

esp_err_t ink_display_frame_info(ink_display_frame_info_t *out_info) {
    if (s_setup.task == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (out_info == nullptr) { return ESP_ERR_INVALID_ARG; }
    *out_info = (ink_display_frame_info_t){
        .width  = s_setup.device.capabilities.width,
        .height = s_setup.device.capabilities.height,
        .format = s_setup.device.capabilities.pixel_format,
    };
    return ESP_OK;
}

uint8_t *ink_display_acquire(void) {
    if (s_setup.task == nullptr) { return nullptr; }
    ink_frame_slots_lease_t lease;
    lock();
    const ink_frame_slots_error_t error = ink_frame_slots_acquire(&s_shared.slots, &lease);
    unlock();
    if (error != INK_FRAME_SLOTS_OK) { return nullptr; }

    frame_t *frame    = &s_frames[lease.frame];
    frame->acquire_us = esp_timer_get_time();
    /* Copy outside the lock: frame copy_from becomes free only after a newer frame is submitted. */
    if (lease.fill == INK_FRAME_SLOTS_FILL_WHITE) {
        memset(frame->buffer, 0xFF, s_setup.frame_bytes);
    } else if (lease.fill == INK_FRAME_SLOTS_FILL_COPY) {
        memcpy(frame->buffer, s_frames[lease.copy_from].buffer, s_setup.frame_bytes);
    }
    return frame->buffer;
}

esp_err_t ink_display_submit(uint8_t *buffer, uint32_t input_ms, ink_display_intent_t intent, uint8_t flags) {
    if (s_setup.task == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (intent >= INK_DISPLAY_INTENT_COUNT) { return ESP_ERR_INVALID_ARG; }
    lock();
    const int8_t acquired = ink_frame_slots_acquired(&s_shared.slots);
    unlock();
    if (acquired == INK_FRAME_SLOTS_NONE) { return ESP_ERR_INVALID_STATE; }
    frame_t *frame = &s_frames[acquired];
    if (buffer != frame->buffer) { return ESP_ERR_INVALID_ARG; }

    frame->input_ms  = input_ms;
    frame->intent    = intent;
    frame->flags     = flags;
    frame->submit_us = esp_timer_get_time();
    lock();
    const ink_frame_slots_error_t error = ink_frame_slots_submit(&s_shared.slots);
    unlock();
    if (error != INK_FRAME_SLOTS_OK) { return ESP_ERR_INVALID_STATE; }
    xTaskNotify(s_setup.task, NOTIFY_FRAME, eSetBits);
    return ESP_OK;
}

esp_err_t ink_display_cancel(uint8_t *buffer) {
    if (s_setup.task == nullptr) { return ESP_ERR_INVALID_STATE; }
    lock();
    const int8_t acquired = ink_frame_slots_acquired(&s_shared.slots);
    unlock();
    if (acquired == INK_FRAME_SLOTS_NONE) { return ESP_ERR_INVALID_STATE; }
    if (buffer != s_frames[acquired].buffer) { return ESP_ERR_INVALID_ARG; }
    lock();
    const ink_frame_slots_error_t error = ink_frame_slots_cancel(&s_shared.slots);
    unlock();
    return error == INK_FRAME_SLOTS_OK ? ESP_OK : ESP_ERR_INVALID_STATE;
}

bool ink_display_has_pending(void) {
    if (s_setup.task == nullptr) { return false; }
    lock();
    const int8_t pending = ink_frame_slots_pending(&s_shared.slots);
    unlock();
    return pending != INK_FRAME_SLOTS_NONE;
}

/* ---- Accessors for the display task ---- */

const ink_hal_display_device_t *display_device(void) {
    return &s_setup.device;
}

size_t display_frame_bytes(void) {
    return s_setup.frame_bytes;
}

void display_send_report(const ink_display_report_t *report) {
    if (s_setup.on_report != nullptr) { s_setup.on_report(report, s_setup.user_data); }
}

ink_display_options_t display_requested_options(void) {
    lock();
    const ink_display_options_t options = s_shared.requested_options;
    unlock();
    return options;
}

int8_t display_take_frame(void) {
    lock();
    const int8_t frame = ink_frame_slots_take(&s_shared.slots);
    unlock();
    return frame;
}

const frame_t *display_frame(int8_t index) {
    return &s_frames[index];
}

/* Image on the panel, or NULL when unknown. */
const uint8_t *display_shown_buffer(void) {
    lock();
    const int8_t shown = ink_frame_slots_shown(&s_shared.slots);
    unlock();
    return shown == INK_FRAME_SLOTS_NONE ? nullptr : s_frames[shown].buffer;
}

/* The taken frame becomes the shown frame (`show`), or is released. */
void display_finish_frame(int8_t frame, bool show) {
    lock();
    const ink_frame_slots_error_t error =
        show ? ink_frame_slots_show(&s_shared.slots, frame) : ink_frame_slots_release(&s_shared.slots, frame);
    unlock();
    if (error != INK_FRAME_SLOTS_OK) { ESP_LOGE(TAG, "frame_slots %s: %d", show ? "show" : "release", error); }
}

/* ---- Start ---- */

static esp_err_t check_config(const ink_display_config_t *config) {
    ESP_RETURN_ON_FALSE(config != nullptr && config->device != nullptr && config->device->operations != nullptr, ESP_ERR_INVALID_ARG, TAG,
                        "null device");
    const ink_hal_display_operations_t   *operations   = config->device->operations;
    const ink_hal_display_capabilities_t *capabilities = &config->device->capabilities;
    ESP_RETURN_ON_FALSE(operations->draw && operations->power_off && operations->read_temperature, ESP_ERR_INVALID_ARG, TAG,
                        "null operation");
    ESP_RETURN_ON_FALSE(
        capabilities->profile_count > 0 && capabilities->profiles && capabilities->draw_defaults && capabilities->cleanup_defaults,
        ESP_ERR_INVALID_ARG, TAG, "no profile");
    /* EXTEND(display): frames and policy assume K1; other pixel formats need their own frame size and policy. */
    ESP_RETURN_ON_FALSE(capabilities->pixel_format == INK_DISPLAY_PIXEL_FORMAT_K1, ESP_ERR_INVALID_ARG, TAG, "pixel format");
    const bool options_ok = config->options == nullptr || display_options_valid(config->options, capabilities);
    ESP_RETURN_ON_FALSE(options_ok, ESP_ERR_INVALID_ARG, TAG, "options");
    return ESP_OK;
}

static void free_buffers(void) {
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) {
        heap_caps_free(s_frames[i].buffer);
        s_frames[i].buffer = nullptr;
    }
    heap_caps_free(s_buffers.old_plane);
    heap_caps_free(s_buffers.pixels);
    s_buffers.old_plane = nullptr;
    s_buffers.pixels    = nullptr;
}

/* WARN: the 3 frames and the old plane stay in internal RAM (the driver sends them by SPI DMA); pixel_state in PSRAM (CPU only). */
static esp_err_t allocate_buffers(size_t pixel_count) {
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) {
        s_frames[i] = (frame_t){.buffer = heap_caps_malloc(s_setup.frame_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)};
    }
    s_buffers.old_plane = heap_caps_malloc(s_setup.frame_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    s_buffers.pixels    = heap_caps_malloc(pixel_count, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (s_buffers.pixels == nullptr) {
        ESP_LOGW(TAG, "no PSRAM: pixel_state goes to internal RAM");
        s_buffers.pixels = heap_caps_malloc(pixel_count, MALLOC_CAP_8BIT);
    }

    bool allocated = s_buffers.old_plane != nullptr && s_buffers.pixels != nullptr;
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) { allocated = allocated && s_frames[i].buffer != nullptr; }
    if (!allocated) {
        free_buffers();
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}

/* The caller draws the background frame straight into frame 0, which becomes the shown frame. */
static void restore_background(ink_display_background_callback_t draw_background, void *user_data) {
    draw_background(s_frames[0].buffer, user_data);
    if (ink_frame_slots_assume_shown(&s_shared.slots, 0) != INK_FRAME_SLOTS_OK) { ESP_LOGE(TAG, "frame_slots assume_shown"); }
    display_task_assume_shown();
}

esp_err_t ink_display_start(const ink_display_config_t *config) {
    if (s_setup.task != nullptr) { return ESP_ERR_INVALID_STATE; }
    ESP_RETURN_ON_ERROR(check_config(config), TAG, "config");
    const ink_hal_display_capabilities_t *capabilities = &config->device->capabilities;
    s_setup.device                                     = *config->device;
    s_setup.on_report                                  = config->on_report;
    s_setup.user_data                                  = config->user_data;
    const ink_display_options_t options = config->options != nullptr ? *config->options : ink_display_default_options(capabilities);
    s_setup.frame_bytes                 = ((size_t)capabilities->width + 7) / 8 * capabilities->height;
    if (ink_frame_slots_init(&s_shared.slots) != INK_FRAME_SLOTS_OK) { return ESP_ERR_INVALID_STATE; }
    ESP_RETURN_ON_ERROR(allocate_buffers((size_t)capabilities->width * capabilities->height), TAG, "buffers");

    if (display_task_init(&options, s_buffers.old_plane, s_buffers.pixels) != ESP_OK) {
        free_buffers();
        return ESP_ERR_INVALID_ARG;
    }
    if (config->draw_background != nullptr) { restore_background(config->draw_background, config->user_data); }

    const BaseType_t created = xTaskCreatePinnedToCore(display_task_main, "ink_display", TASK_STACK_BYTES, nullptr, TASK_PRIORITY,
                                                       &s_setup.task, config->task_core);
    if (created != pdPASS) {
        s_setup.task = nullptr;
        free_buffers();
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
