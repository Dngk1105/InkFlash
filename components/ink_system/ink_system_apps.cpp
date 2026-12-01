/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_keymap.hpp"
#include "ink_scene.hpp"
#include "ink_session.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <optional>
#include <span>

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

/* ---- Open app and scene stack ---- */
/* All of this state is touched by the main task only. */

std::span<const ink_system_app_t *const> s_apps;          /* fixed list from the config; s_apps[0] is Home */
const ink_system_app_t                  *s_app = nullptr; /* open app; nullptr until the boot message is handled */
ink::SceneStack                          s_stack;         /* scene stack of the open app */
void (*s_after_report)(const uint8_t *state) = nullptr;   /* one-shot continuation for the next display report; nullptr = none */

/* The scene on top of the stack and its state bytes. */
struct TopScene {
    const ink_system_scene_t &scene;
    uint8_t                  *state;
};

/* The scene on top; std::nullopt when no app is open or the stack is broken. */
std::optional<TopScene> get_top_scene() {
    if (s_app == nullptr) { return std::nullopt; }
    ink::SceneEntry *entry = s_stack.top();
    if (entry == nullptr || entry->scene_id >= s_app->scene_count) { return std::nullopt; }
    return TopScene{.scene = s_app->scenes[entry->scene_id], .state = entry->state.data()};
}

esp_err_t to_esp_err(ink::SceneError error) {
    switch (error) {
        case ink::SceneError::Ok:
            return ESP_OK;
        case ink::SceneError::Full:
            return ESP_ERR_NO_MEM;
        case ink::SceneError::Empty:
        case ink::SceneError::Snapshot:
            return ESP_ERR_INVALID_STATE;
        case ink::SceneError::Uninitialized:
            break;
    }
    return ESP_ERR_INVALID_ARG;
}

/* Tell input which gestures need waiting (double press, modifier) for the app table and the scene table on top. */
void refresh_wait_masks() {
    const auto top = get_top_scene();
    if (!top) { return; }
    constexpr std::array<ink_gesture_button_t, INK_GESTURE_BUTTON_COUNT> buttons = {INK_GESTURE_BUTTON_A, INK_GESTURE_BUTTON_B};
    for (const ink_gesture_button_t button : buttons) {
        const ink_gesture_wait_mask_t mask = ink::keymap_wait_mask(top->scene.keymap, *s_app->app_table, button);
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_input_set_wait_mask(button, mask));
    }
}

/* The stack just changed: drop the pending continuation, let a pushed or replaced scene enter, update the wait masks, draw. */
void show_top_scene(bool call_enter) {
    const auto top = get_top_scene();
    if (!top) { return; }
    s_after_report = nullptr;
    if (call_enter) { top->scene.enter(top->state, false); }
    refresh_wait_masks();
    top->scene.draw(top->state);
}

/* Close the open app: stop it and forget its stack. */
void close_app() {
    if (s_app == nullptr) { return; }
    /* TODO(system): call save() into the RTC slot of the app before closing; the slot belongs to the session block. */
    /* TODO(system): debug build: log when the heap after stop() differs from the heap before start() (leak check). */
    if (s_app->stop != nullptr) { s_app->stop(); }
    s_app          = nullptr;
    s_after_report = nullptr;
}

/* An app is usable when every pointer system calls is set and every scene table (over the app table) can reach BACK. */
bool app_is_valid(const ink_system_app_t *app) {
    if (app == nullptr || app->name == nullptr || app->app_table == nullptr) { return false; }
    if (app->scenes == nullptr || app->scene_count == 0) { return false; }
    for (const ink_system_scene_t &scene : std::span{app->scenes, app->scene_count}) {
        if (scene.enter == nullptr || scene.command == nullptr || scene.draw == nullptr) { return false; }
        if (!ink::keymap_validate(scene.keymap, *app->app_table)) { return false; }
    }
    return true;
}

/* A scene did not handle BACK: pop it; at the root of an app other than Home, go Home. BACK at the root of Home is ignored. */
void go_back() {
    const bool at_root = ink_system_scene_pop() == ESP_ERR_INVALID_STATE;
    if (at_root && s_app != s_apps[0]) { open_home(); }
}

} // namespace

/* ---- Apps ---- */

bool apps_are_valid(const ink_system_app_t *const *apps, uint8_t count) {
    if (apps == nullptr || count == 0) { return false; }
    return std::ranges::all_of(std::span{apps, count}, app_is_valid);
}

void apps_init(const ink_system_app_t *const *apps, uint8_t count) {
    s_apps = std::span{apps, count};
}

uint8_t app_count() {
    return static_cast<uint8_t>(s_apps.size());
}

uint8_t open_app_index() {
    for (uint8_t i = 0; i < s_apps.size(); i++) {
        if (s_apps[i] == s_app) { return i; }
    }
    return 0;
}

bool app_is_open() {
    return s_app != nullptr;
}

void save_app_state(std::span<uint8_t> payload) {
    const ink::SceneSnapshot scenes = s_stack.save();
    std::memcpy(payload.data(), &scenes, sizeof(scenes));
    const std::span<uint8_t> app_state = payload.subspan(sizeof(scenes));
    std::ranges::fill(app_state, 0);
    if (s_app->save != nullptr) { s_app->save(app_state.data(), app_state.size()); }
}

void cancel_after_report() {
    s_after_report = nullptr;
}

/* Open app `app_index`. `scenes` (scene stack read after wake) may be nullptr: fresh open. */
esp_err_t open_app(uint8_t app_index, const ink::SceneSnapshot *scenes, std::span<const uint8_t> app_state) {
    if (app_index >= s_apps.size()) { return ESP_ERR_INVALID_ARG; }
    close_app();
    const ink_system_app_t &app   = *s_apps[app_index];
    const esp_err_t         error = (app.start != nullptr) ? app.start(app_state.data(), app_state.size()) : ESP_OK;
    if (error != ESP_OK) {
        ESP_LOGE(TAG, "start of %s: %s", app.name, esp_err_to_name(error));
        if (app_index != 0) { open_home(); }
        return error;
    }
    s_app = &app;
    if (scenes == nullptr || s_stack.restore(*scenes, app.scene_count) != ink::SceneError::Ok) {
        s_stack.init(0);
        show_top_scene(true);
        return ESP_OK;
    }
    /* Rebuilt after wake: enter with restored = true from the bottom up, then draw the top (docs/design/app-framework.md). */
    s_after_report = nullptr;
    for (uint8_t i = 0; i < s_stack.depth(); i++) {
        ink::SceneEntry *entry = s_stack.at(i);
        app.scenes[entry->scene_id].enter(entry->state.data(), true);
    }
    show_top_scene(false);
    return ESP_OK;
}

void open_home() {
    ESP_ERROR_CHECK_WITHOUT_ABORT(ink_system_open_app(0));
}

/* ---- Gestures ---- */

/* HOLD_AB_SHORT and HOLD_AB_LONG belong to system; every other gesture becomes a command for the scene on top. */
void handle_gesture(const ink_gesture_t &gesture) {
    if (s_app == nullptr) { return; } /* a button pressed before the boot message was handled */
    /* Saving: nothing may draw over the background frame. */
    if (!session_active()) { return; }
    bar_gesture(gesture, ink_platform_now_ms()); /* before the command: the frame it draws shows the gesture */
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_SHORT) {
        if (s_app != s_apps[0]) { open_home(); } /* already in Home: ignored (docs/design/input/input.md) */
        return;
    }
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_LONG) {
        run_session(ink::SessionEventType::Sleep, 0);
        return;
    }
    const auto top = get_top_scene();
    if (!top) { return; }
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(top->scene.keymap, *s_app->app_table, gesture);
    if (!command) { return; }
    if (top->scene.command(top->state, *command)) { return; }
    if (*command == INK_KEYMAP_COMMAND_BACK) { go_back(); }
}

void handle_gestures(const ink_gesture_output_t &gestures) {
    for (uint8_t i = 0; i < gestures.count; i++) { handle_gesture(gestures.items[i]); }
}

/* ---- Display reports ---- */

/* Log the report, then run the continuation a scene left for it (second phase of a two-phase draw), once. */
void handle_display_report(const ink_display_report_t &report) {
    ESP_LOGI(TAG, "display report: action %d, %s", report.action, esp_err_to_name(report.error));
    if (report.action == INK_DISPLAY_ACTION_POWER_OFF) { run_session(ink::SessionEventType::PowerOff, 0); }
    void (*next)(const uint8_t *state) = s_after_report;
    if (next == nullptr || !report.is_frame) { return; } /* an idle cleanup or power off is not the frame the scene waits for */
    s_after_report = nullptr;
    if (const auto top = get_top_scene()) { next(top->state); }
}

/* ---- Labels of the bar ---- */

bool bar_refresh_allowed() {
    return s_app != nullptr && s_app->shows_bar && s_after_report == nullptr;
}

std::optional<BarLabels> bar_labels() {
    const auto top = get_top_scene();
    if (!top) { return std::nullopt; }
    return BarLabels{.scene_table = top->scene.keymap, .app_table = s_app->app_table, .command_label = s_app->command_label};
}

} // namespace ink::system

/* ---- API for apps ---- */

using namespace ink::system;

esp_err_t ink_system_open_app(uint8_t app_index) {
    return open_app(app_index, nullptr, {});
}

esp_err_t ink_system_scene_push(uint8_t scene_id, const uint8_t *state) {
    if (s_app == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= s_app->scene_count) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = s_stack.push(scene_id, state);
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(true);
    return ESP_OK;
}

esp_err_t ink_system_scene_pop() {
    if (s_app == nullptr) { return ESP_ERR_INVALID_STATE; }
    const ink::SceneError error = s_stack.pop();
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(false);
    return ESP_OK;
}

esp_err_t ink_system_scene_replace(uint8_t scene_id, const uint8_t *state) {
    if (s_app == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= s_app->scene_count) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = s_stack.replace(scene_id, state);
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(true);
    return ESP_OK;
}

void ink_system_scene_reset() {
    if (s_app == nullptr) { return; }
    s_stack.reset();
    show_top_scene(false);
}

uint8_t ink_system_app_count() {
    return app_count();
}

const ink_system_app_t *ink_system_app_at(uint8_t app_index) {
    return app_index < s_apps.size() ? s_apps[app_index] : nullptr;
}

void ink_system_after_report(void (*next)(const uint8_t *state)) {
    s_after_report = next;
}
