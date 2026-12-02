/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_keymap.hpp"
#include "ink_platform.h"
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

} // namespace

/* ---- Open app and scene stack ---- */
/* All of this state is touched by the main task only. */

bool AppHost::list_is_valid(std::span<const ink_system_app_t *const> apps) noexcept {
    if (apps.data() == nullptr || apps.empty()) { return false; }
    return std::ranges::all_of(apps, app_is_valid);
}

void AppHost::init(std::span<const ink_system_app_t *const> apps) noexcept {
    apps_ = apps;
}

uint8_t AppHost::count() const noexcept {
    return static_cast<uint8_t>(apps_.size());
}

uint8_t AppHost::open_index() const noexcept {
    for (uint8_t i = 0; i < apps_.size(); i++) {
        if (apps_[i] == app_) { return i; }
    }
    return 0;
}

bool AppHost::is_open() const noexcept {
    return app_ != nullptr;
}

const ink_system_app_t *AppHost::at(uint8_t app_index) const noexcept {
    return app_index < apps_.size() ? apps_[app_index] : nullptr;
}

void AppHost::save(std::span<uint8_t> payload) noexcept {
    const ink::SceneSnapshot scenes = stack_.save();
    std::memcpy(payload.data(), &scenes, sizeof(scenes));
    const std::span<uint8_t> app_state = payload.subspan(sizeof(scenes));
    std::ranges::fill(app_state, 0);
    if (app_->save != nullptr) { app_->save(app_state.data(), app_state.size()); }
}

void AppHost::cancel_after_report() noexcept {
    after_report_ = nullptr;
}

/* Open app `app_index`. `scenes` (scene stack read after wake) may be std::nullopt: fresh open. */
esp_err_t AppHost::open(uint8_t app_index, const std::optional<ink::SceneSnapshot> &scenes, std::span<const uint8_t> app_state) noexcept {
    if (app_index >= apps_.size()) { return ESP_ERR_INVALID_ARG; }
    close();
    const ink_system_app_t &app   = *apps_[app_index];
    const esp_err_t         error = (app.start != nullptr) ? app.start(app_state.data(), app_state.size()) : ESP_OK;
    if (error != ESP_OK) {
        ESP_LOGE(TAG, "start of %s: %s", app.name, esp_err_to_name(error));
        if (app_index != 0) { open_home(); }
        return error;
    }
    app_ = &app;
    if (!scenes || stack_.restore(*scenes, app.scene_count) != ink::SceneError::Ok) {
        stack_.init(0);
        show_top_scene(true);
        return ESP_OK;
    }
    /* Rebuilt after wake: enter with restored = true from the bottom up, then draw the top (docs/design/app-framework.md). */
    after_report_ = nullptr;
    for (uint8_t i = 0; i < stack_.depth(); i++) {
        ink::SceneEntry *entry = stack_.at(i);
        app.scenes[entry->scene_id].enter(entry->state.data(), true);
    }
    show_top_scene(false);
    return ESP_OK;
}

void AppHost::open_home() noexcept {
    ESP_ERROR_CHECK_WITHOUT_ABORT(open(0, std::nullopt, {}));
}

/* ---- Gestures ---- */

/* HOLD_AB_SHORT and HOLD_AB_LONG belong to system; every other gesture becomes a command for the scene on top. */
void AppHost::handle_gesture(const ink_gesture_t &gesture) noexcept {
    if (app_ == nullptr) { return; } /* a button pressed before the boot message was handled */
    /* Saving: nothing may draw over the background frame. */
    if (!sleep_.session_active()) { return; }
    bar_.on_gesture(gesture, ink_platform_now_ms()); /* before the command: the frame it draws shows the gesture */
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_SHORT) {
        if (app_ != apps_[0]) { open_home(); } /* already in Home: ignored (docs/design/input/input.md) */
        return;
    }
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_LONG) {
        sleep_.run_session(ink::SessionEventType::Sleep, 0);
        return;
    }
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(top->scene.keymap, *app_->app_table, gesture);
    if (!command) { return; }
    if (top->scene.command(top->state, *command)) { return; }
    if (*command == INK_KEYMAP_COMMAND_BACK) { go_back(); }
}

void AppHost::handle_gestures(const ink_gesture_output_t &gestures) noexcept {
    for (const ink_gesture_t &gesture : ink::gesture_items(gestures)) { handle_gesture(gesture); }
}

/* ---- Display reports ---- */

/* Log the report, then run the continuation a scene left for it (second phase of a two-phase draw), once. */
void AppHost::handle_display_report(const ink_display_report_t &report) noexcept {
    ESP_LOGI(TAG, "display report: action %d, %s", report.action, esp_err_to_name(report.error));
    if (report.action == INK_DISPLAY_ACTION_POWER_OFF) { sleep_.run_session(ink::SessionEventType::PowerOff, 0); }
    void (*next)(const uint8_t *state) = after_report_;
    if (next == nullptr || !report.is_frame) { return; } /* an idle cleanup or power off is not the frame the scene waits for */
    after_report_ = nullptr;
    if (const std::optional<TopScene> top = top_scene()) { next(top->state); }
}

/* ---- Labels of the bar ---- */

bool AppHost::bar_refresh_allowed() const noexcept {
    return app_ != nullptr && app_->shows_bar && after_report_ == nullptr;
}

std::optional<BarLabels> AppHost::bar_labels() noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return std::nullopt; }
    return BarLabels{.scene_table = top->scene.keymap, .app_table = app_->app_table, .command_label = app_->command_label};
}

/* ---- Scenes ---- */

esp_err_t AppHost::push_scene(uint8_t scene_id, const uint8_t *state) noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= app_->scene_count) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = stack_.push(scene_id, state);
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(true);
    return ESP_OK;
}

esp_err_t AppHost::pop_scene() noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    const ink::SceneError error = stack_.pop();
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(false);
    return ESP_OK;
}

esp_err_t AppHost::replace_scene(uint8_t scene_id, const uint8_t *state) noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= app_->scene_count) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = stack_.replace(scene_id, state);
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    show_top_scene(true);
    return ESP_OK;
}

void AppHost::reset_scenes() noexcept {
    if (app_ == nullptr) { return; }
    stack_.reset();
    show_top_scene(false);
}

void AppHost::set_after_report(void (*next)(const uint8_t *state)) noexcept {
    after_report_ = next;
}

std::optional<AppHost::TopScene> AppHost::top_scene() noexcept {
    if (app_ == nullptr) { return std::nullopt; }
    ink::SceneEntry *entry = stack_.top();
    if (entry == nullptr || entry->scene_id >= app_->scene_count) { return std::nullopt; }
    return TopScene{.scene = app_->scenes[entry->scene_id], .state = entry->state.data()};
}

/* Tell input which gestures need waiting (double press, modifier) for the app table and the scene table on top. */
void AppHost::refresh_wait_masks() noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    constexpr std::array<ink_gesture_button_t, INK_GESTURE_BUTTON_COUNT> buttons = {INK_GESTURE_BUTTON_A, INK_GESTURE_BUTTON_B};
    for (const ink_gesture_button_t button : buttons) {
        const ink_gesture_wait_mask_t mask = ink::keymap_wait_mask(top->scene.keymap, *app_->app_table, button);
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_input_set_wait_mask(button, mask));
    }
}

/* The stack just changed: drop the pending continuation, let a pushed or replaced scene enter, update the wait masks, draw. */
void AppHost::show_top_scene(bool call_enter) noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    after_report_ = nullptr;
    if (call_enter) { top->scene.enter(top->state, false); }
    refresh_wait_masks();
    top->scene.draw(top->state);
}

/* Close the open app: stop it and forget its stack. */
void AppHost::close() noexcept {
    if (app_ == nullptr) { return; }
    /* TODO(system): call save() into the RTC slot of the app before closing; the slot belongs to the session block. */
    /* TODO(system): debug build: log when the heap after stop() differs from the heap before start() (leak check). */
    if (app_->stop != nullptr) { app_->stop(); }
    app_          = nullptr;
    after_report_ = nullptr;
}

/* A scene did not handle BACK: pop it; at the root of an app other than Home, go Home. BACK at the root of Home is ignored. */
void AppHost::go_back() noexcept {
    const bool at_root = pop_scene() == ESP_ERR_INVALID_STATE;
    if (at_root && app_ != apps_[0]) { open_home(); }
}

} // namespace ink::system

/* ---- API for apps ---- */

esp_err_t ink_system_open_app(uint8_t app_index) {
    return ink::system::s_system.apps().open(app_index, std::nullopt, {});
}

esp_err_t ink_system_scene_push(uint8_t scene_id, const uint8_t *state) {
    return ink::system::s_system.apps().push_scene(scene_id, state);
}

esp_err_t ink_system_scene_pop() {
    return ink::system::s_system.apps().pop_scene();
}

esp_err_t ink_system_scene_replace(uint8_t scene_id, const uint8_t *state) {
    return ink::system::s_system.apps().replace_scene(scene_id, state);
}

void ink_system_scene_reset() {
    ink::system::s_system.apps().reset_scenes();
}

uint8_t ink_system_app_count() {
    return ink::system::s_system.apps().count();
}

const ink_system_app_t *ink_system_app_at(uint8_t app_index) {
    return ink::system::s_system.apps().at(app_index);
}

void ink_system_after_report(void (*next)(const uint8_t *state)) {
    ink::system::s_system.apps().set_after_report(next);
}
