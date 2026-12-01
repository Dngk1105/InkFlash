/* Design: docs/design/tasks.md, docs/design/app-framework.md, docs/design/wake-session.md */
#pragma once

/*
 * Functions shared by the files of system. Each state variable lives in exactly one file; the others call the
 * functions below. Main task only, except where a function says otherwise. Only ink_system.cpp knows the main queue and
 * its Message; the other files get the timer callbacks from it.
 *   ink_system.cpp        boot, main queue, main task
 *   ink_system_apps.cpp   open app, scene stack, commands, display reports
 *   ink_system_sleep.cpp  wake session, RTC slots, background frame, deep sleep
 *   ink_system_bar.cpp    bar of the open app
 */
#include "esp_err.h"
#include "ink_display.h"
#include "ink_display_types.h"
#include "ink_gesture_types.h"
#include "ink_keymap.hpp"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_system_app.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace ink::system {

/* ---- ink_system_apps.cpp ---- */

/** Where the labels of the bar come from: the scene on top and the open app. */
struct BarLabels {
    const ink_keymap_table_t *scene_table; /**< may be nullptr */
    const ink_keymap_table_t *app_table;
    const char *(*command_label)(ink_keymap_command_t command); /**< may be nullptr: no labels */
};

/** Called by ink_system_start(): true when the list is not empty and every app is usable. */
[[nodiscard]] bool apps_are_valid(const ink_system_app_t *const *apps, uint8_t count);

/** Called by ink_system_start(): remember the fixed list of apps (must live for the whole program). */
void apps_init(const ink_system_app_t *const *apps, uint8_t count);

/** Called by sleep: number of apps. */
[[nodiscard]] uint8_t app_count();

/** Called by sleep: index of the open app; 0 if none. */
[[nodiscard]] uint8_t open_app_index();

/** Called by sleep: true when an app is open. */
[[nodiscard]] bool app_is_open();

/**
 * Called by sleep before sleep: write the scene stack, then the app-level state, into `payload`.
 * The app must be open and `payload` at least sizeof(ink::SceneSnapshot) bytes.
 */
void save_app_state(std::span<uint8_t> payload);

/** Called by sleep: forget the continuation of the next display report. */
void cancel_after_report();

/**
 * Called by sleep (boot message): close the open app and open app `app_index`. `scenes` (scene stack read after wake)
 * may be nullptr: fresh open. `app_state` is what the app gets in start().
 */
esp_err_t open_app(uint8_t app_index, const ink::SceneSnapshot *scenes, std::span<const uint8_t> app_state);

/** Called by sleep (boot message) and by the gesture handling: open Home, log an error. */
void open_home();

/** Called by the main task for a gesture of input: system gestures first, then the command of the scene on top. */
void handle_gesture(const ink_gesture_t &gesture);

/** Called by the main task after each message: input gestures one by one. */
void handle_gestures(const ink_gesture_output_t &gestures);

/** Called by the main task for a display report: log it, power off to the session, run the continuation. */
void handle_display_report(const ink_display_report_t &report);

/** Called by bar: true when system may draw the bar alone (open app shows the bar, no continuation is waiting). */
[[nodiscard]] bool bar_refresh_allowed();

/** Called by bar: labels of the scene on top; std::nullopt when no app is open. */
[[nodiscard]] std::optional<BarLabels> bar_labels();

/* ---- ink_system_sleep.cpp ---- */

/** Called by ink_system_start(): set the wake pins and reset the session. @retval ESP_ERR_INVALID_ARG idle_ms is 0. */
[[nodiscard]] esp_err_t sleep_init(uint32_t idle_ms, uint64_t wake_pin_mask);

/** Called by ink_system_start(): canvas of the background frame; false if the frame info is not supported. */
[[nodiscard]] bool sleep_init_background(const ink_display_frame_info_t &info);

/** Called by ink_system_start(): create the idle timer; `callback` posts the idle message. */
[[nodiscard]] esp_err_t sleep_create_idle_timer(ink_platform_timer_callback_t callback);

/** Called by ink_system_start(): send BOOT to the session; after a deep sleep wake, read the system RTC slot. */
void sleep_boot_session();

/** Called by ink_system_start(): true when the system RTC slot of a deep sleep wake was valid. */
[[nodiscard]] bool sleep_restoring();

/** Called by ink_system_start(): draw the background frame of the wake into `frame` (whole frame). */
void sleep_draw_restored_background(uint8_t *frame);

/** Called by the main task for the boot message: open the app of the wake or Home, then tell the session. */
void handle_boot_message();

/** Called by apps and by the main task: hand one event to the session and run the action it returns. */
void run_session(ink::SessionEventType type, uint32_t value);

/** Called by apps and bar: true while the session is Active (nothing is saving or sleeping). */
[[nodiscard]] bool session_active();

/* ---- ink_system_bar.cpp ---- */

/** Called by ink_system_start(): canvas of the bar; false if the frame info is not supported. */
[[nodiscard]] bool bar_init(const ink_display_frame_info_t &info);

/** Called by ink_system_start(): create the revert timer of the bar; `callback` posts the bar message. */
[[nodiscard]] esp_err_t bar_create_timer(ink_platform_timer_callback_t callback);

/** Called by apps: show an emitted gesture; clears the notice of the previous one. */
void bar_gesture(const ink_gesture_t &gesture, uint32_t now_ms);

/** Called by the main task for the bar message: revert the look if the deadline is due. */
void bar_tick(uint32_t now_ms);

/** Called by the main task after every message: feed the held gesture, set the revert timer, draw the bar if it changed. */
void bar_update();

} // namespace ink::system
