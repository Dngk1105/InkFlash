/* Design: docs/design/display/display.md */
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "ink_display_internal.h"
#include "ink_display_profile.h"
#include "ink_frame_slots.h"
#include "ink_platform.h"

static const char *TAG = "ink_display";

#define DEFAULT_CELSIUS 25 /* sensor not read yet */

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

/* ---- Profile from preset and temperature (display task) ---- */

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
                     .fallback = &display_device()->capabilities.draw_defaults[intent]};
}

static setup_t cleanup_setup(ink_display_cleanup_t cleanup) {
    return (setup_t){
        .preset            = &s_task_state.options.cleanup_presets[cleanup],
        .fallback          = &display_device()->capabilities.cleanup_defaults[cleanup],
        .reads_temperature = READS_TEMPERATURE[cleanup],
        .pushes            = cleanup == INK_DISPLAY_CLEANUP_STRONG,
    };
}

typedef struct {
    size_t   index;
    uint16_t id;
} profile_pick_t;

/* Profile index and id for the preset at the current temperature; unknown profile id -> driver default. */
static profile_pick_t profile_for(const setup_t *setup) {
    const ink_hal_display_capabilities_t *capabilities = &display_device()->capabilities;
    const ink_display_preset_t           *preset       = setup->preset;
    ink_display_profile_pick_t pick = ink_display_profile_pick(capabilities->profiles, capabilities->profile_count, preset->bands,
                                                               preset->band_count, s_task_state.celsius);
    if (pick.found) { return (profile_pick_t){.index = pick.index, .id = pick.id}; }
    const ink_hal_display_preset_default_t *fallback = setup->fallback;
    pick = ink_display_profile_pick(capabilities->profiles, capabilities->profile_count, fallback->bands, fallback->band_count,
                                    s_task_state.celsius);
    if (pick.found) { return (profile_pick_t){.index = pick.index, .id = pick.id}; }
    return (profile_pick_t){.index = 0, .id = capabilities->profiles[0].id};
}

typedef struct {
    bool   found;
    size_t index;
} push_pick_t;

/* Profile index of the push pass at the current temperature; found = false: no push pass (no band, or no known profile). */
static push_pick_t push_profile(void) {
    const ink_hal_display_capabilities_t *capabilities = &display_device()->capabilities;
    const ink_display_preset_t           *preset       = &s_task_state.options.strong_push;
    ink_display_profile_pick_t pick = ink_display_profile_pick(capabilities->profiles, capabilities->profile_count, preset->bands,
                                                               preset->band_count, s_task_state.celsius);
    if (pick.found) { return (push_pick_t){.found = true, .index = pick.index}; }
    if (preset->band_count == 0) { return (push_pick_t){}; }
    /* unknown profile id -> driver default; never the first profile: an OTP waveform would shake every pixel */
    const ink_hal_display_preset_default_t *fallback = capabilities->strong_push_default;
    if (fallback == nullptr) { return (push_pick_t){}; }
    pick = ink_display_profile_pick(capabilities->profiles, capabilities->profile_count, fallback->bands, fallback->band_count,
                                    s_task_state.celsius);
    return (push_pick_t){.found = pick.found, .index = pick.index};
}

typedef struct {
    bool   valid;
    int8_t celsius;
} temperature_t;

static temperature_t read_temperature(void) {
    int8_t          celsius = 0;
    const esp_err_t error   = display_device()->operations->read_temperature(display_device()->context, &celsius);
    if (error != ESP_OK) { ESP_LOGW(TAG, "read_temperature: %s", esp_err_to_name(error)); }
    return (temperature_t){.valid = error == ESP_OK, .celsius = celsius};
}

static void use_temperature(temperature_t temperature) {
    if (!temperature.valid) { return; }
    /* a value outside the panel operating range is a bad reading; not used to pick a profile */
    if (!ink_display_profile_celsius_trusted(temperature.celsius)) {
        ESP_LOGW(TAG, "temperature %d °C out of trusted range, keeping %d °C", temperature.celsius, s_task_state.celsius);
        return;
    }
    s_task_state.celsius = temperature.celsius;
}

/* ---- Apply options (display task) ---- */

static void apply_options(const ink_display_options_t *options) {
    s_task_state.options                     = *options;
    const ink_display_policy_config_t config = display_policy_config(&display_device()->capabilities, options);
    /* options already checked in ink_display_set_options() */
    if (ink_display_policy_set_config(&s_task_state.policy, &config) != INK_DISPLAY_POLICY_OK) { ESP_LOGE(TAG, "policy config"); }
}

static void apply_requested_options(void) {
    const ink_display_options_t options = display_requested_options();
    apply_options(&options);
}

/* ---- Frames (display task) ---- */

static void invert_into(const uint8_t *source, uint8_t *destination) {
    for (size_t i = 0; i < display_frame_bytes(); i++) { destination[i] = (uint8_t)~source[i]; }
}

static void fill_policy_stats(ink_display_report_t *report) {
    report->max_debt      = ink_display_policy_max_debt(&s_task_state.policy);
    report->ceiling       = ink_display_policy_ceiling(&s_task_state.policy);
    report->flagged_count = ink_display_policy_flagged_count(&s_task_state.policy);
}

static void notify_report(ink_display_report_t *report) {
    fill_policy_stats(report);
    display_send_report(report);
}

/* Result of one drive(): what the report records about the driver call. */
typedef struct {
    esp_err_t                error;
    bool                     read_temperature; /* temperature holds a reading (whole-panel cleanups) */
    temperature_t            temperature;
    uint16_t                 profile_id;
    int64_t                  decide_us;
    ink_hal_display_timing_t timing; /* timing of the first draw; the push pass timing is dropped, as before */
} drive_result_t;

/* Read the temperature if needed, pick the profile from the preset, call the driver. */
static drive_result_t drive(setup_t setup, const uint8_t *plane_new, const uint8_t *plane_old, ink_display_rect_t window) {
    drive_result_t result = {};
    if (setup.reads_temperature) {
        result.temperature      = read_temperature();
        result.read_temperature = true;
        use_temperature(result.temperature);
    }
    const profile_pick_t pick = profile_for(&setup);
    result.profile_id         = pick.id;
    result.decide_us          = esp_timer_get_time();
    result.error              = display_device()->operations->draw(display_device()->context, plane_new, plane_old, window, pick.index,
                                                                   &setup.preset->config, &result.timing);
    /* Push pass (display.md, section on the push pass after cleanup strong): old plane = new plane, so every pixel runs its hold table;
     * the push profile drives only black pixels. One report: timing and profile id stay those of the first draw. */
    if (result.error == ESP_OK && setup.pushes) {
        const push_pick_t push = push_profile();
        if (push.found) {
            ink_hal_display_timing_t push_timing;
            result.error = display_device()->operations->draw(display_device()->context, plane_new, plane_new, window, push.index,
                                                              &s_task_state.options.strong_push.config, &push_timing);
        }
    }
    return result;
}

/* The panel ran a DRF: power off waits power_off_ms from now. */
static void note_panel_driven(void) {
    s_task_state.power_on      = true;
    s_task_state.last_drive_ms = ink_platform_now_ms();
}

static void record_drive(ink_display_report_t *report, ink_display_rect_t window, const drive_result_t *result) {
    report->window = window;
    if (result->read_temperature) {
        report->temperature_valid   = result->temperature.valid;
        report->temperature_celsius = result->temperature.celsius;
    }
    report->profile_id = result->profile_id;
    report->decide_us  = result->decide_us;
    report->driver     = result->timing;
}

static void power_off(ink_display_report_t *report) {
    report->action = INK_DISPLAY_ACTION_POWER_OFF;
    report->error  = display_device()->operations->power_off(display_device()->context);
    if (report->error == ESP_OK) {
        s_task_state.power_on = false;
    } else {
        /* Keep power_on true to match the driver; defer the next idle retry by power_off_ms. */
        s_task_state.last_drive_ms = ink_platform_now_ms();
        ESP_LOGE(TAG, "power_off: %s", esp_err_to_name(report->error));
    }
}

/* One cleanup over new_plane, at draw time (cleanup fast) or while idle: build the old plane (new_plane with the cleaned
 * pixels inverted), drive its window, then mark the cleanup done. An empty window drives nothing but still marks it done.
 * Returns the error; on error the caller invalidates the policy (the next decide is cleanup strong) and sends the report,
 * as for a failed draw. */
static esp_err_t drive_cleanup(const uint8_t *new_plane, ink_display_cleanup_t cleanup, ink_display_report_t *report) {
    ink_display_rect_t window;
    if (ink_display_policy_cleanup_plane(&s_task_state.policy, new_plane, cleanup, s_task_state.old_plane, &window)
        != INK_DISPLAY_POLICY_OK) {
        return ESP_ERR_INVALID_STATE;
    }
    if (window.width > 0 && window.height > 0) {
        const drive_result_t result = drive(cleanup_setup(cleanup), new_plane, s_task_state.old_plane, window);
        note_panel_driven();
        record_drive(report, window, &result);
        if (result.error != ESP_OK) { return result.error; }
    }
    if (ink_display_policy_cleanup_done(&s_task_state.policy, cleanup) != INK_DISPLAY_POLICY_OK) { ESP_LOGE(TAG, "cleanup done"); }
    return ESP_OK;
}

/* Policy decides, then the driver draws; the report records the result. Returns false on a policy error (frame not drawn). */
static bool draw_frame(const frame_t *frame, ink_display_report_t *report) {
    const uint8_t                     *shown   = display_shown_buffer();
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

    if (decision.old_plane == INK_DISPLAY_POLICY_OLD_SELECTED) {
        /* Cleanup fast: the new frame with the dirty pixels inverted.
         * NOTE: the window is never empty here: decide_fast() runs only after at least one changed pixel inside the
         * window got debt >= 1. Before step 4d an empty window reached the driver (ESP_ERR_INVALID_ARG -> cleanup
         * strong next); now it would count as done. Keep that invariant when changing ink_display_policy_decide(). */
        report->error = drive_cleanup(frame->buffer, decision.cleanup, report);
        return true;
    }
    const uint8_t *plane_old = shown;
    if (decision.old_plane == INK_DISPLAY_POLICY_OLD_INVERTED || shown == nullptr) {
        invert_into(frame->buffer, s_task_state.old_plane);
        plane_old = s_task_state.old_plane;
    }
    const setup_t        setup = decision.action == INK_DISPLAY_ACTION_DRAW ? draw_setup(decision.intent) : cleanup_setup(decision.cleanup);
    const drive_result_t result = drive(setup, frame->buffer, plane_old, decision.window);
    note_panel_driven();
    record_drive(report, decision.window, &result);
    report->error = result.error;
    return true;
}

static void draw_latest(void) {
    const int8_t index = display_take_frame();
    if (index == INK_FRAME_SLOTS_NONE) { return; }
    const frame_t       *frame  = display_frame(index);
    ink_display_report_t report = {
        .is_frame   = true,
        .input_ms   = frame->input_ms,
        .acquire_us = frame->acquire_us,
        .submit_us  = frame->submit_us,
        .take_us    = esp_timer_get_time(),
    };

    if (!draw_frame(frame, &report)) {
        ESP_LOGE(TAG, "policy decide");
        display_finish_frame(index, false);
    } else {
        /* Drawn or failed, the new frame becomes the shown frame; on failure the next decide is cleanup strong. */
        display_finish_frame(index, true);
        if (report.error != ESP_OK) {
            ESP_LOGE(TAG, "draw: %s", esp_err_to_name(report.error));
            ink_display_policy_invalidate(&s_task_state.policy);
        }
    }
    notify_report(&report);
    if ((frame->flags & INK_DISPLAY_FLAG_BEFORE_SLEEP) != 0) {
        ink_display_report_t off = {.take_us = esp_timer_get_time()};
        power_off(&off);
        const ink_hal_display_operations_t *operations = display_device()->operations;
        if (off.error == ESP_OK && operations->deep_sleep != NULL) {
            /* The chip deep sleeps next; the controller RAM is not needed (wake-session.md). A failure only costs
             * sleep current, so the POWER_OFF report stays OK. */
            const esp_err_t error = operations->deep_sleep(display_device()->context);
            if (error != ESP_OK) { ESP_LOGW(TAG, "deep_sleep: %s", esp_err_to_name(error)); }
        }
        notify_report(&off);
    }
}

/* ---- Idle cleanup stages and power off (display task) ---- */

/* One idle cleanup stage over the shown frame. A report is sent when the panel was driven or the cleanup failed. */
static void run_cleanup(ink_display_cleanup_t cleanup) {
    const uint8_t *shown = display_shown_buffer();
    if (shown == nullptr) { return; }
    ink_display_report_t report = {.action = INK_DISPLAY_ACTION_CLEANUP, .cleanup = cleanup, .take_us = esp_timer_get_time()};
    report.error                = drive_cleanup(shown, cleanup, &report);
    if (report.error != ESP_OK) {
        ESP_LOGE(TAG, "cleanup: %s", esp_err_to_name(report.error));
        ink_display_policy_invalidate(&s_task_state.policy);
    }
    if (report.error != ESP_OK || report.window.width > 0) { notify_report(&report); }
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
    const uint32_t power_wait =
        ink_display_policy_power_off_wait_ms(s_task_state.power_on, s_task_state.options.power_off_ms, s_task_state.last_drive_ms, now);
    if (power_wait == 0) {
        ink_display_report_t report = {.take_us = esp_timer_get_time()};
        power_off(&report);
        notify_report(&report);
        if (!s_task_state.power_on) { return idle.wait_ms; }
        const uint32_t retry_wait = ink_display_policy_power_off_wait_ms(s_task_state.power_on, s_task_state.options.power_off_ms,
                                                                         s_task_state.last_drive_ms, ink_platform_now_ms());
        return idle.wait_ms < retry_wait ? idle.wait_ms : retry_wait;
    }
    return idle.wait_ms < power_wait ? idle.wait_ms : power_wait;
}

static TickType_t ticks_for(uint32_t wait_ms) {
    return wait_ms == INK_DISPLAY_POLICY_WAIT_FOREVER ? portMAX_DELAY : pdMS_TO_TICKS(wait_ms) + 1;
}

/* New frames always win: at most one cleanup per loop, then check notifications again. */
void display_task_main(void *user_data) {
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

/* ---- Init (main task, before the display task exists) ---- */

esp_err_t display_task_init(const ink_display_options_t *options, uint8_t *old_plane, uint8_t *pixels) {
    s_task_state.options                     = *options;
    s_task_state.old_plane                   = old_plane;
    s_task_state.pixels                      = pixels;
    const ink_display_policy_config_t policy = display_policy_config(&display_device()->capabilities, &s_task_state.options);
    if (ink_display_policy_init(&s_task_state.policy, &policy, s_task_state.pixels) != INK_DISPLAY_POLICY_OK) {
        return ESP_ERR_INVALID_ARG;
    }
    return ESP_OK;
}

void display_task_assume_shown(void) {
    ink_display_policy_assume_shown(&s_task_state.policy);
}
