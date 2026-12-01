/* Design: docs/design/display/display.md */
#pragma once

/*
 * Functions shared by the files of ink_display. Each state variable lives in exactly one file; the others call the
 * functions below. Not part of the public API (include/ink_display.h).
 *   ink_display.c          main task: boot, options, frame slots, acquire/submit; owns s_setup, s_shared, s_frames[]
 *   ink_display_task.c     display task: drawing, cleanup, power off, the only caller of the driver operations;
 *                          owns s_task_state
 *   ink_display_options.c  pure functions on options: defaults, policy config, validation; either task, no state
 */
#include "esp_err.h"
#include "ink_display.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Notifications to the display task (task notification bits). */
#define NOTIFY_FRAME   (1U << 0)
#define NOTIFY_OPTIONS (1U << 1)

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

/* ---- ink_display_options.c ---- */

/* Policy config from the panel size and options. Called by ink_display.c (main task, via options_valid) and by
 * ink_display_task.c (display task, at init and when options change). */
ink_display_policy_config_t display_policy_config(const ink_hal_display_capabilities_t *capabilities, const ink_display_options_t *options);

/* Check options on a scratch policy state. Called by ink_display.c (main task only: set_options and start). */
bool display_options_valid(const ink_display_options_t *options, const ink_hal_display_capabilities_t *capabilities);

/* ---- ink_display.c, called by the display task ---- */

/* The device (operations, context, capabilities). Read only after start. Called by ink_display_task.c (display task). */
const ink_hal_display_device_t *display_device(void);

/* Bytes of one frame buffer. Called by ink_display_task.c (display task). */
size_t display_frame_bytes(void);

/* Call the on_report callback if one is set, with its user_data. Called by ink_display_task.c (display task). */
void display_send_report(const ink_display_report_t *report);

/* Copy of the options the main task asked for, taken under the lock. Called by ink_display_task.c (display task). */
ink_display_options_t display_requested_options(void);

/* Take the latest submitted frame; INK_FRAME_SLOTS_NONE when there is none. Called by ink_display_task.c (display task). */
int8_t display_take_frame(void);

/* Metadata and buffer of a taken frame. Called by ink_display_task.c (display task), only for a frame it has taken. */
const frame_t *display_frame(int8_t index);

/* Image on the panel, or NULL when unknown. Called by ink_display_task.c (display task). */
const uint8_t *display_shown_buffer(void);

/* The taken frame becomes the shown frame (`show`), or is released. Called by ink_display_task.c (display task). */
void display_finish_frame(int8_t frame, bool show);

/* ---- ink_display_task.c, called by ink_display_start() ---- */

/* Store options, old plane and pixel_state in the task state and init the policy. ESP_ERR_INVALID_ARG on a policy error.
 * Called by ink_display.c (main task, before the display task exists). */
esp_err_t display_task_init(const ink_display_options_t *options, uint8_t *old_plane, uint8_t *pixels);

/* The frame restored from the background is on the panel. Called by ink_display.c (main task, before the display task
 * exists). */
void display_task_assume_shown(void);

/* Entry point of the display task. Passed to xTaskCreatePinnedToCore by ink_display.c (main task); runs in the display task. */
void display_task_main(void *user_data);
