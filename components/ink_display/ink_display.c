/* Design: docs/design/display/display.md */
#include "ink_display.h"

#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ink_frame_slots.h"
#include "ink_platform.h"
#include <string.h>

static const char *TAG = "ink_display";

/* Default options (display.md, options and report section).
 * REVIEW(display): defaults are not measured yet; tune them with the bench firmware. */
#define DEFAULT_WEIGHT_TEXT      1
#define DEFAULT_WEIGHT_UI        2
#define DEFAULT_WEIGHT_PAGE      1
#define DEFAULT_AUTO_UI_PERCENT  10
#define DEFAULT_DEBT_LIGHT       2
#define DEFAULT_DEBT_PAGE        6
#define DEFAULT_DEBT_CEILING     8
#define DEFAULT_DEBT_CEILING_MAX 15
#define DEFAULT_ACTIVE_MS        2000
/* NOTE: stages 1-2 off by default: on BB0 (2026-11-12) cleanup edge left grey columns that cleanup strong did not fully erase. */
#define DEFAULT_EDGE_MS      0
#define DEFAULT_LIGHT_MS     0
#define DEFAULT_STRONG_MS    20000
#define DEFAULT_POWER_OFF_MS 4000
#define DEFAULT_FAST_LIMIT   4

#define DEFAULT_CELSIUS     25    /* sensor not read yet */
#define MIN_TRUSTED_CELSIUS (-10) /* readings outside this range are treated as sensor errors */
#define MAX_TRUSTED_CELSIUS 60
#define TASK_STACK_BYTES    4096 /* stack in internal RAM (xTaskCreatePinnedToCore default) */
#define TASK_PRIORITY       5

/* Notifications to the display task (task notification bits). */
#define NOTIFY_FRAME   (1U << 0)
#define NOTIFY_OPTIONS (1U << 1)

/* ---- State ---- */

/* Frame protocol: ink_display_start() sets the buffer pointers and they never change. The main task writes the metadata
 * (input_ms, intent, flags, acquire_us, submit_us) only while it holds the frame (acquire to submit); the display task
 * reads it only after take. ink_frame_slots hands a frame to one side at a time, and the s_lock taken around each
 * ink_frame_slots_* call orders the writes before the reads, so these fields need no lock of their own. */
typedef struct {
    uint8_t             *buffer;
    uint32_t             input_ms;
    ink_display_intent_t intent;
    uint8_t              flags;
    int64_t              acquire_us;
    int64_t              submit_us;
} frame_t;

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

/* Display task only (ink_display_start() fills it before creating the task). */
static struct {
    ink_display_policy_state_t policy;
    ink_display_options_t      options;   /* options in effect */
    uint8_t                   *old_plane; /* separate old plane (cleanup) */
    uint8_t                   *pixels;    /* policy pixel_state, PSRAM */
    int8_t                     celsius;
    bool                       power_on;      /* drawn since the last analog power off */
    uint32_t                   last_drive_ms; /* latest DRF */
} s_task_state = {.celsius = DEFAULT_CELSIUS};

static void lock(void) {
    taskENTER_CRITICAL(&s_lock);
}

static void unlock(void) {
    taskEXIT_CRITICAL(&s_lock);
}

/* ---- Options ---- */

static ink_display_preset_t default_preset(const ink_hal_display_preset_default_t *preset_default) {
    ink_display_preset_t preset = {.config = preset_default->config};
    preset.band_count = preset_default->band_count < INK_HAL_DISPLAY_MAX_BANDS ? preset_default->band_count : INK_HAL_DISPLAY_MAX_BANDS;
    memcpy(preset.bands, preset_default->bands, preset.band_count * sizeof(preset.bands[0]));
    return preset;
}

ink_display_options_t ink_display_default_options(const ink_hal_display_capabilities_t *capabilities) {
    ink_display_options_t options = {
        .auto_ui_percent  = DEFAULT_AUTO_UI_PERCENT,
        .debt_light       = DEFAULT_DEBT_LIGHT,
        .debt_page        = DEFAULT_DEBT_PAGE,
        .debt_ceiling     = DEFAULT_DEBT_CEILING,
        .debt_ceiling_max = DEFAULT_DEBT_CEILING_MAX,
        .active_ms        = DEFAULT_ACTIVE_MS,
        .edge_ms          = DEFAULT_EDGE_MS,
        .light_ms         = DEFAULT_LIGHT_MS,
        .strong_ms        = DEFAULT_STRONG_MS,
        .power_off_ms     = DEFAULT_POWER_OFF_MS,
        .fast_limit       = DEFAULT_FAST_LIMIT,
    };
    if (capabilities == nullptr || capabilities->draw_defaults == nullptr || capabilities->cleanup_defaults == nullptr) { return options; }
    static const uint8_t debt_weights[INK_DISPLAY_INTENT_COUNT] = {
        [INK_DISPLAY_INTENT_TEXT] = DEFAULT_WEIGHT_TEXT,
        [INK_DISPLAY_INTENT_UI]   = DEFAULT_WEIGHT_UI,
        [INK_DISPLAY_INTENT_PAGE] = DEFAULT_WEIGHT_PAGE,
    };
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        options.draw_presets[intent] = (ink_display_draw_preset_t){
            .preset      = default_preset(&capabilities->draw_defaults[intent]),
            .debt_weight = debt_weights[intent],
            /* UI only: a text page sets thousands of edge flags, and the edge center cleanup then speckles the whole page */
            .marks_edges = intent == INK_DISPLAY_INTENT_UI,
        };
    }
    for (int cleanup = INK_DISPLAY_CLEANUP_STRONG; cleanup < INK_DISPLAY_CLEANUP_COUNT; cleanup++) {
        options.cleanup_presets[cleanup] = default_preset(&capabilities->cleanup_defaults[cleanup]);
    }
    if (capabilities->strong_push_default != nullptr) { options.strong_push = default_preset(capabilities->strong_push_default); }
    return options;
}

static ink_display_policy_config_t policy_config(const ink_hal_display_capabilities_t *capabilities, const ink_display_options_t *options) {
    ink_display_policy_config_t config = {
        .width            = capabilities->width,
        .height           = capabilities->height,
        .x_align          = capabilities->x_align,
        .auto_ui_percent  = options->auto_ui_percent,
        .debt_light       = options->debt_light,
        .debt_page        = options->debt_page,
        .debt_ceiling     = options->debt_ceiling,
        .debt_ceiling_max = options->debt_ceiling_max,
        .active_ms        = options->active_ms,
        .edge_ms          = options->edge_ms,
        .light_ms         = options->light_ms,
        .strong_ms        = options->strong_ms,
        .fast_limit       = options->fast_limit,
    };
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        config.debt_weights[intent] = options->draw_presets[intent].debt_weight;
        config.marks_edges[intent]  = options->draw_presets[intent].marks_edges;
    }
    return config;
}

static bool bands_valid(const ink_display_preset_t *preset) {
    return preset->band_count > 0 && preset->band_count <= INK_HAL_DISPLAY_MAX_BANDS;
}

/* One pixel of pixel_state for the scratch policy state of options_valid(). Only the main task calls options_valid()
 * (ink_display_set_options and ink_display_start), so this scratch memory is never shared. */
static uint8_t s_probe_pixel;

/* Try the policy config on a scratch state: same checks as when it is applied. */
static bool options_valid(const ink_display_options_t *options, const ink_hal_display_capabilities_t *capabilities) {
    for (int intent = INK_DISPLAY_INTENT_TEXT; intent < INK_DISPLAY_INTENT_COUNT; intent++) {
        if (!bands_valid(&options->draw_presets[intent].preset)) { return false; }
    }
    for (int cleanup = INK_DISPLAY_CLEANUP_STRONG; cleanup < INK_DISPLAY_CLEANUP_COUNT; cleanup++) {
        if (!bands_valid(&options->cleanup_presets[cleanup])) { return false; }
    }
    if (options->strong_push.band_count > INK_HAL_DISPLAY_MAX_BANDS) { return false; } /* 0 = no push pass */
    ink_display_policy_state_t        probe;
    const ink_display_policy_config_t config = policy_config(capabilities, options);
    ink_display_policy_config_t       one    = config;
    one.width                                = 1;
    one.height                               = 1;
    return config.width > 0 && config.height > 0 && ink_display_policy_init(&probe, &one, &s_probe_pixel) == INK_DISPLAY_POLICY_OK;
}

esp_err_t ink_display_set_options(const ink_display_options_t *options) {
    if (s_setup.task == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (options == nullptr || !options_valid(options, &s_setup.device.capabilities)) { return ESP_ERR_INVALID_ARG; }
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

/* ---- Profile from preset and temperature (display task) ---- */

static bool band_profile(const ink_hal_display_band_t *bands, uint8_t count, int8_t celsius, uint16_t *out_id) {
    if (count == 0) { return false; }
    for (uint8_t i = 0; i < count; i++) {
        if (celsius <= bands[i].max_celsius) {
            *out_id = bands[i].profile_id;
            return true;
        }
    }
    *out_id = bands[count - 1].profile_id; /* above the last band: use the last band */
    return true;
}

static bool index_of(uint16_t id, size_t *out_index) {
    const ink_hal_display_capabilities_t *capabilities = &s_setup.device.capabilities;
    for (size_t i = 0; i < capabilities->profile_count; i++) {
        if (capabilities->profiles[i].id == id) {
            *out_index = i;
            return true;
        }
    }
    return false;
}

/* What one draw needs: the preset in options, the driver default behind it, and whether to read the temperature. */
typedef struct {
    const ink_display_preset_t             *preset;
    const ink_hal_display_preset_default_t *fallback;
    bool                                    reads_temperature;
    bool                                    pushes; /* push pass after the draw (cleanup strong) */
} setup_t;

/* Whole-panel cleanups read the temperature first: they follow a period with no fresh reading. */
static const bool READS_TEMPERATURE[INK_DISPLAY_CLEANUP_COUNT] = {
    [INK_DISPLAY_CLEANUP_STRONG] = true,
    [INK_DISPLAY_CLEANUP_FAST]   = true,
};

static setup_t draw_setup(ink_display_intent_t intent) {
    return (setup_t){.preset   = &s_task_state.options.draw_presets[intent].preset,
                     .fallback = &s_setup.device.capabilities.draw_defaults[intent]};
}

static setup_t cleanup_setup(ink_display_cleanup_t cleanup) {
    return (setup_t){
        .preset            = &s_task_state.options.cleanup_presets[cleanup],
        .fallback          = &s_setup.device.capabilities.cleanup_defaults[cleanup],
        .reads_temperature = READS_TEMPERATURE[cleanup],
        .pushes            = cleanup == INK_DISPLAY_CLEANUP_STRONG,
    };
}

/* Profile index for the preset at the current temperature; unknown profile id -> driver default. */
static size_t profile_for(const setup_t *setup, uint16_t *out_id) {
    const ink_display_preset_t *preset = setup->preset;
    size_t                      index  = 0;
    if (band_profile(preset->bands, preset->band_count, s_task_state.celsius, out_id) && index_of(*out_id, &index)) { return index; }
    const ink_hal_display_preset_default_t *fallback = setup->fallback;
    if (band_profile(fallback->bands, fallback->band_count, s_task_state.celsius, out_id) && index_of(*out_id, &index)) { return index; }
    *out_id = s_setup.device.capabilities.profiles[0].id;
    return 0;
}

/* Profile index of the push pass at the current temperature; false = no push pass (no band, or no known profile). */
static bool push_profile(size_t *out_index) {
    uint16_t                    id     = 0;
    const ink_display_preset_t *preset = &s_task_state.options.strong_push;
    if (band_profile(preset->bands, preset->band_count, s_task_state.celsius, &id) && index_of(id, out_index)) { return true; }
    if (preset->band_count == 0) { return false; }
    /* unknown profile id -> driver default; never the first profile: an OTP waveform would shake every pixel */
    const ink_hal_display_preset_default_t *fallback = s_setup.device.capabilities.strong_push_default;
    return fallback != nullptr && band_profile(fallback->bands, fallback->band_count, s_task_state.celsius, &id) && index_of(id, out_index);
}

static void read_temperature(ink_display_report_t *report) {
    const esp_err_t error     = s_setup.device.operations->read_temperature(s_setup.device.context, &report->temperature_celsius);
    report->temperature_valid = error == ESP_OK;
    if (error != ESP_OK) {
        ESP_LOGW(TAG, "read_temperature: %s", esp_err_to_name(error));
        return;
    }
    /* a value outside the panel operating range is a bad reading; not used to pick a profile */
    if (report->temperature_celsius < MIN_TRUSTED_CELSIUS || report->temperature_celsius > MAX_TRUSTED_CELSIUS) {
        ESP_LOGW(TAG, "temperature %d °C out of trusted range, keeping %d °C", report->temperature_celsius, s_task_state.celsius);
        return;
    }
    s_task_state.celsius = report->temperature_celsius;
}

/* ---- Apply options (display task) ---- */

static void apply_options(const ink_display_options_t *options) {
    s_task_state.options                     = *options;
    const ink_display_policy_config_t config = policy_config(&s_setup.device.capabilities, options);
    /* options already checked in ink_display_set_options() */
    if (ink_display_policy_set_config(&s_task_state.policy, &config) != INK_DISPLAY_POLICY_OK) { ESP_LOGE(TAG, "policy config"); }
}

static void apply_requested_options(void) {
    lock();
    const ink_display_options_t options = s_shared.requested_options;
    unlock();
    apply_options(&options);
}

/* ---- Frames (display task) ---- */

/* Image on the panel, or NULL when unknown. */
static const uint8_t *shown_buffer(void) {
    lock();
    const int8_t shown = ink_frame_slots_shown(&s_shared.slots);
    unlock();
    return shown == INK_FRAME_SLOTS_NONE ? nullptr : s_frames[shown].buffer;
}

static int8_t take_frame(void) {
    lock();
    const int8_t frame = ink_frame_slots_take(&s_shared.slots);
    unlock();
    return frame;
}

/* The taken frame becomes the shown frame (`show`), or is released. */
static void finish_frame(int8_t frame, bool show) {
    lock();
    const ink_frame_slots_error_t error =
        show ? ink_frame_slots_show(&s_shared.slots, frame) : ink_frame_slots_release(&s_shared.slots, frame);
    unlock();
    if (error != INK_FRAME_SLOTS_OK) { ESP_LOGE(TAG, "frame_slots %s: %d", show ? "show" : "release", error); }
}

static void invert_into(const uint8_t *source, uint8_t *destination) {
    for (size_t i = 0; i < s_setup.frame_bytes; i++) { destination[i] = (uint8_t)~source[i]; }
}

static void fill_policy_stats(ink_display_report_t *report) {
    report->max_debt      = ink_display_policy_max_debt(&s_task_state.policy);
    report->ceiling       = ink_display_policy_ceiling(&s_task_state.policy);
    report->flagged_count = ink_display_policy_flagged_count(&s_task_state.policy);
}

static void notify_report(ink_display_report_t *report) {
    fill_policy_stats(report);
    if (s_setup.on_report != nullptr) { s_setup.on_report(report, s_setup.user_data); }
}

/* Read the temperature if needed, pick the profile from the preset, call the driver. */
static esp_err_t drive(setup_t setup, const uint8_t *plane_new, const uint8_t *plane_old, ink_display_rect_t window,
                       ink_display_report_t *report) {
    if (setup.reads_temperature) { read_temperature(report); }
    report->window     = window;
    const size_t index = profile_for(&setup, &report->profile_id);
    report->decide_us  = esp_timer_get_time();
    esp_err_t error    = s_setup.device.operations->draw(s_setup.device.context, plane_new, plane_old, window, index, &setup.preset->config,
                                                         &report->driver);
    /* Push pass (display.md, section on the push pass after cleanup strong): old plane = new plane, so every pixel runs its hold table;
     * the push profile drives only black pixels. One report: timing and profile id stay those of the first draw. */
    size_t push_index = 0;
    if (error == ESP_OK && setup.pushes && push_profile(&push_index)) {
        ink_hal_display_timing_t push_timing;
        error = s_setup.device.operations->draw(s_setup.device.context, plane_new, plane_new, window, push_index,
                                                &s_task_state.options.strong_push.config, &push_timing);
    }
    s_task_state.power_on      = true;
    s_task_state.last_drive_ms = ink_platform_now_ms();
    return error;
}

static void power_off(ink_display_report_t *report) {
    report->action        = INK_DISPLAY_ACTION_POWER_OFF;
    report->error         = s_setup.device.operations->power_off(s_setup.device.context);
    s_task_state.power_on = false;
    if (report->error != ESP_OK) { ESP_LOGE(TAG, "power_off: %s", esp_err_to_name(report->error)); }
}

/* Policy decides, then the driver draws; the report records the result. Returns false on a policy error (frame not drawn). */
static bool draw_frame(const frame_t *frame, ink_display_report_t *report) {
    const uint8_t                     *shown   = shown_buffer();
    const ink_display_policy_request_t request = {.intent = frame->intent, .flags = frame->flags};
    ink_display_policy_decision_t      decision;
    if (ink_display_policy_decide(&s_task_state.policy, shown, frame->buffer, request, ink_platform_now_ms(), &decision)
        != INK_DISPLAY_POLICY_OK) {
        report->error = ESP_ERR_INVALID_STATE;
        return false;
    }
    report->action  = decision.action;
    report->intent  = decision.intent;
    report->cleanup = decision.cleanup;
    if (decision.action == INK_DISPLAY_ACTION_NONE) { return true; }

    const uint8_t     *plane_old = shown;
    ink_display_rect_t window    = decision.window;
    const bool         selected  = decision.old_plane == INK_DISPLAY_POLICY_OLD_SELECTED;
    if (selected) {
        /* Cleanup fast: the new frame with the dirty pixels inverted. */
        if (ink_display_policy_cleanup_plane(&s_task_state.policy, frame->buffer, decision.cleanup, s_task_state.old_plane, &window)
            != INK_DISPLAY_POLICY_OK) {
            report->error = ESP_ERR_INVALID_STATE; /* treated like a failed draw: the next decide is cleanup strong */
            return true;
        }
        plane_old = s_task_state.old_plane;
    } else if (decision.old_plane == INK_DISPLAY_POLICY_OLD_INVERTED || shown == nullptr) {
        invert_into(frame->buffer, s_task_state.old_plane);
        plane_old = s_task_state.old_plane;
    }
    const setup_t setup = decision.action == INK_DISPLAY_ACTION_DRAW ? draw_setup(decision.intent) : cleanup_setup(decision.cleanup);
    report->error       = drive(setup, frame->buffer, plane_old, window, report);
    if (selected
        && report->error == ESP_OK
        && ink_display_policy_cleanup_done(&s_task_state.policy, decision.cleanup) != INK_DISPLAY_POLICY_OK) {
        ESP_LOGE(TAG, "cleanup done");
    }
    return true;
}

static void draw_latest(void) {
    const int8_t index = take_frame();
    if (index == INK_FRAME_SLOTS_NONE) { return; }
    const frame_t       *frame  = &s_frames[index];
    ink_display_report_t report = {
        .is_frame   = true,
        .input_ms   = frame->input_ms,
        .acquire_us = frame->acquire_us,
        .submit_us  = frame->submit_us,
        .take_us    = esp_timer_get_time(),
    };

    if (!draw_frame(frame, &report)) {
        ESP_LOGE(TAG, "policy decide");
        finish_frame(index, false);
    } else {
        /* Drawn or failed, the new frame becomes the shown frame; on failure the next decide is cleanup strong. */
        finish_frame(index, true);
        if (report.error != ESP_OK) {
            ESP_LOGE(TAG, "draw: %s", esp_err_to_name(report.error));
            ink_display_policy_invalidate(&s_task_state.policy);
        }
    }
    notify_report(&report);
    if ((frame->flags & INK_DISPLAY_FLAG_BEFORE_SLEEP) != 0) {
        ink_display_report_t off = {.take_us = esp_timer_get_time()};
        power_off(&off);
        notify_report(&off);
    }
}

/* ---- Idle cleanup stages and power off (display task) ---- */

/* One cleanup: new plane = shown frame, old plane = shown frame with the cleaned pixels inverted. */
static void run_cleanup(ink_display_cleanup_t cleanup) {
    const uint8_t *shown = shown_buffer();
    if (shown == nullptr) { return; }
    ink_display_report_t report = {.action = INK_DISPLAY_ACTION_CLEANUP, .cleanup = cleanup, .take_us = esp_timer_get_time()};
    ink_display_rect_t   window;
    if (ink_display_policy_cleanup_plane(&s_task_state.policy, shown, cleanup, s_task_state.old_plane, &window) != INK_DISPLAY_POLICY_OK) {
        ESP_LOGE(TAG, "cleanup plane");
        return;
    }
    if (window.width > 0 && window.height > 0) {
        report.error = drive(cleanup_setup(cleanup), shown, s_task_state.old_plane, window, &report);
    }
    if (report.error != ESP_OK) {
        ESP_LOGE(TAG, "cleanup: %s", esp_err_to_name(report.error));
        ink_display_policy_invalidate(&s_task_state.policy);
    } else if (ink_display_policy_cleanup_done(&s_task_state.policy, cleanup) != INK_DISPLAY_POLICY_OK) {
        ESP_LOGE(TAG, "cleanup done");
    }
    if (window.width > 0) { notify_report(&report); }
}

static uint32_t power_off_wait_ms(uint32_t now) {
    if (!s_task_state.power_on || s_task_state.options.power_off_ms == 0) { return INK_DISPLAY_POLICY_WAIT_FOREVER; }
    const uint32_t idle_ms = now - s_task_state.last_drive_ms;
    return idle_ms >= s_task_state.options.power_off_ms ? 0 : s_task_state.options.power_off_ms - idle_ms;
}

/* Run one due stage (cleanup or power off); returns ms until the next stage. */
static uint32_t run_idle(void) {
    const uint32_t            now = ink_platform_now_ms();
    ink_display_policy_idle_t idle;
    if (ink_display_policy_idle(&s_task_state.policy, now, &idle) != INK_DISPLAY_POLICY_OK) { return INK_DISPLAY_POLICY_WAIT_FOREVER; }
    if (idle.action == INK_DISPLAY_ACTION_CLEANUP) {
        run_cleanup(idle.cleanup);
        return 0;
    }
    const uint32_t power_wait = power_off_wait_ms(now);
    if (power_wait == 0) {
        ink_display_report_t report = {.take_us = esp_timer_get_time()};
        power_off(&report);
        notify_report(&report);
        return idle.wait_ms;
    }
    return idle.wait_ms < power_wait ? idle.wait_ms : power_wait;
}

static TickType_t ticks_for(uint32_t wait_ms) {
    return wait_ms == INK_DISPLAY_POLICY_WAIT_FOREVER ? portMAX_DELAY : pdMS_TO_TICKS(wait_ms) + 1;
}

/* New frames always win: at most one cleanup per loop, then check notifications again. */
static void task_main(void *user_data) {
    (void)user_data;
    uint32_t wait_ms = INK_DISPLAY_POLICY_WAIT_FOREVER;
    for (;;) {
        uint32_t   bits     = 0;
        const bool notified = xTaskNotifyWait(0, UINT32_MAX, &bits, ticks_for(wait_ms)) == pdTRUE;
        if (bits & NOTIFY_OPTIONS) { apply_requested_options(); }
        if (bits & NOTIFY_FRAME) { draw_latest(); }
        wait_ms = notified && (bits & NOTIFY_FRAME) ? 0 : run_idle();
    }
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
    const bool options_ok = config->options == nullptr || options_valid(config->options, capabilities);
    ESP_RETURN_ON_FALSE(options_ok, ESP_ERR_INVALID_ARG, TAG, "options");
    return ESP_OK;
}

static void free_buffers(void) {
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) {
        heap_caps_free(s_frames[i].buffer);
        s_frames[i].buffer = nullptr;
    }
    heap_caps_free(s_task_state.old_plane);
    heap_caps_free(s_task_state.pixels);
    s_task_state.old_plane = nullptr;
    s_task_state.pixels    = nullptr;
}

/* WARN: the 3 frames and the old plane stay in internal RAM (the driver sends them by SPI DMA); pixel_state in PSRAM (CPU only). */
static esp_err_t allocate_buffers(size_t pixel_count) {
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) {
        s_frames[i] = (frame_t){.buffer = heap_caps_malloc(s_setup.frame_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT)};
    }
    s_task_state.old_plane = heap_caps_malloc(s_setup.frame_bytes, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    s_task_state.pixels    = heap_caps_malloc(pixel_count, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
    if (s_task_state.pixels == nullptr) {
        ESP_LOGW(TAG, "no PSRAM: pixel_state goes to internal RAM");
        s_task_state.pixels = heap_caps_malloc(pixel_count, MALLOC_CAP_8BIT);
    }

    bool allocated = s_task_state.old_plane != nullptr && s_task_state.pixels != nullptr;
    for (int i = 0; i < INK_FRAME_SLOTS_COUNT; i++) { allocated = allocated && s_frames[i].buffer != nullptr; }
    if (!allocated) {
        free_buffers();
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}

/* The background frame drawn before sleep becomes frame 0, the shown frame. */
static void restore_background(const uint8_t *background) {
    memcpy(s_frames[0].buffer, background, s_setup.frame_bytes);
    if (ink_frame_slots_assume_shown(&s_shared.slots, 0) != INK_FRAME_SLOTS_OK) { ESP_LOGE(TAG, "frame_slots assume_shown"); }
    ink_display_policy_assume_shown(&s_task_state.policy);
}

esp_err_t ink_display_start(const ink_display_config_t *config) {
    if (s_setup.task != nullptr) { return ESP_ERR_INVALID_STATE; }
    ESP_RETURN_ON_ERROR(check_config(config), TAG, "config");
    const ink_hal_display_capabilities_t *capabilities = &config->device->capabilities;
    s_setup.device                                     = *config->device;
    s_setup.on_report                                  = config->on_report;
    s_setup.user_data                                  = config->user_data;
    s_task_state.options = config->options != nullptr ? *config->options : ink_display_default_options(capabilities);
    s_setup.frame_bytes  = ((size_t)capabilities->width + 7) / 8 * capabilities->height;
    if (ink_frame_slots_init(&s_shared.slots) != INK_FRAME_SLOTS_OK) { return ESP_ERR_INVALID_STATE; }
    ESP_RETURN_ON_ERROR(allocate_buffers((size_t)capabilities->width * capabilities->height), TAG, "buffers");

    const ink_display_policy_config_t policy = policy_config(capabilities, &s_task_state.options);
    if (ink_display_policy_init(&s_task_state.policy, &policy, s_task_state.pixels) != INK_DISPLAY_POLICY_OK) {
        free_buffers();
        return ESP_ERR_INVALID_ARG;
    }
    if (config->background != nullptr) { restore_background(config->background); }

    const BaseType_t created =
        xTaskCreatePinnedToCore(task_main, "ink_display", TASK_STACK_BYTES, nullptr, TASK_PRIORITY, &s_setup.task, tskNO_AFFINITY);
    if (created != pdPASS) {
        s_setup.task = nullptr;
        free_buffers();
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}
