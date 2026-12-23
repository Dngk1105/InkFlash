/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_diag.h"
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
#include <utility>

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

/* An app is usable when it has a name and scenes, the scene list has no hole, and every scene table (over the app
 * table) can reach BACK. */
bool app_is_valid(const ink::App *app) {
    if (app == nullptr || app->name() == nullptr) { return false; }
    const std::span<ink::Scene *const> scenes = app->scenes();
    if (scenes.empty() || scenes.size() > UINT8_MAX) { return false; }
    for (const ink::Scene *scene : scenes) {
        if (scene == nullptr) { return false; }
        if (!ink::keymap_validate(scene->keymap(), app->app_table())) { return false; }
    }
    return true;
}

/* Number of scenes of `app` as a scene id bound; app_is_valid() checked it fits. */
uint8_t scene_count(const ink::App &app) {
    return static_cast<uint8_t>(app.scenes().size());
}

} // namespace

/* ---- Open app and scene stack ---- */
/* All of this state is touched by the main task only. */

bool AppHost::list_is_valid(std::span<ink::App *const> apps) noexcept {
    if (apps.empty()) { return false; }
    return std::ranges::all_of(apps, app_is_valid);
}

void AppHost::init(std::span<ink::App *const> apps) noexcept {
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

const ink::App *AppHost::at(uint8_t app_index) const noexcept {
    return app_index < apps_.size() ? apps_[app_index] : nullptr;
}

void AppHost::save(std::span<uint8_t> payload) noexcept {
    const ink::SceneSnapshot scenes = stack_.save();
    std::memcpy(payload.data(), &scenes, sizeof(scenes));
    const std::span<uint8_t> app_state = payload.subspan(sizeof(scenes));
    std::ranges::fill(app_state, 0);
    app_->save(app_state);
}

void AppHost::cancel_after_report() noexcept {
    wait_report_ = false;
}

/* Open app `app_index`. `scenes` (scene stack read after wake) may be std::nullopt: fresh open. */
esp_err_t AppHost::open(uint8_t app_index, const std::optional<ink::SceneSnapshot> &scenes, std::span<const uint8_t> app_state) noexcept {
    if (app_index >= apps_.size()) { return ESP_ERR_INVALID_ARG; }
    close();
    ink::App &app = *apps_[app_index];
    ink_diag_app_starting();
    const esp_err_t error = app.start(app_state);
    if (error != ESP_OK) {
        ESP_LOGE(TAG, "start of %s: %s", app.name(), esp_err_to_name(error));
        if (app_index != 0) { open_home(); }
        return error;
    }
    app_ = &app;
    if (!scenes || stack_.restore(*scenes, scene_count(app)) != ink::SceneError::Ok) {
        stack_.init(0);
        show_top_scene(true);
        return ESP_OK;
    }
    /* Rebuilt after wake: enter with restored = true from the bottom up, then draw the top (docs/design/app-framework.md). */
    wait_report_ = false;
    for (uint8_t i = 0; i < stack_.depth(); i++) {
        ink::SceneEntry *entry = stack_.at(i);
        app.scenes()[entry->scene_id]->on_enter(entry->state, true);
    }
    show_top_scene(false);
    return ESP_OK;
}

void AppHost::open_home() noexcept {
    ESP_ERROR_CHECK_WITHOUT_ABORT(open(0, std::nullopt, {}));
}

/* ---- Gestures ---- */

/* HOLD_AB_SHORT and HOLD_AB_LONG belong to system; every other gesture is for the scene on top or the help sheet. */
void AppHost::handle_gesture(const ink_gesture_t &gesture) noexcept {
    if (app_ == nullptr) { return; } /* a button pressed before the boot message was handled */
    /* Saving: nothing may draw over the background frame. */
    if (!sleep_.session_active()) { return; }
    bar_.on_gesture(gesture, ink_platform_now_ms()); /* before the command: the frame it draws shows the gesture */
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_LONG) {
        sleep_.run_session(ink::SessionEventType::Sleep, 0);
        return;
    }
    if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_SHORT && app_ != apps_[0]) {
        open_home();
        return;
    }
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    if (is_help_open_) {
        /* In Home, HOLD_AB_SHORT has nothing else to do than close the sheet (docs/design/input/input.md). */
        if (gesture.type == INK_GESTURE_TYPE_HOLD_AB_SHORT
            || ink::keymap_same_gesture(gesture, bindings_[INK_KEYMAP_COMMAND_HELP])
            || ink::keymap_same_gesture(gesture, bindings_[INK_KEYMAP_COMMAND_BACK])) {
            close_help();
        }
        return;
    }
    if (gesture.type != INK_GESTURE_TYPE_HOLD_AB_SHORT) { run_gesture(*top, gesture); }
}

void AppHost::run_gesture(const TopScene &top, const ink_gesture_t &gesture) noexcept {
    if (is_capturing_) {
        is_capturing_ = false;
        refresh_keymap();
        call_scene(top, [&](ink::SceneState &state) { top.scene.on_capture(state, gesture); });
        return;
    }
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(&scene_table_, app_table_, gesture);
    if (!command) { return; }
    if (*command == INK_KEYMAP_COMMAND_HELP) {
        open_help();
        return;
    }
    bool done = false;
    call_scene(top, [&](ink::SceneState &state) { done = top.scene.on_command(state, *command); });
    if (!done && *command == INK_KEYMAP_COMMAND_BACK) { go_back(); }
}

/* Run `call` on a copy of the scene state. The copy is written back only if the level of the scene is still the same
 * scene: a push from the scene keeps its change, a pop or replace of its own level drops it, so a write-back never lands
 * on another scene's state. */
template <class Call> void AppHost::call_scene(const TopScene &top, Call &&call) noexcept {
    ink::SceneState state = top.state;
    changed_from_         = ink::kSceneStackMax;
    const ink::App *app   = app_;
    std::forward<Call>(call)(state);
    if (app_ == app && top.index < changed_from_ && top.index < stack_.depth()) { stack_.at(top.index)->state = state; }
}

void AppHost::handle_gestures(const ink_gesture_output_t &gestures) noexcept {
    for (const ink_gesture_t &gesture : ink::gesture_items(gestures)) { handle_gesture(gesture); }
}

/* ---- Display reports ---- */

/* Log the report, then call after_report() of the scene on top if it asked for this report (second phase of a
 * two-phase draw), once. */
void AppHost::handle_display_report(const ink_display_report_t &report) noexcept {
    ESP_LOGI(TAG, "display report: action %d, %s", report.action, esp_err_to_name(report.error));
    if (report.action == INK_DISPLAY_ACTION_POWER_OFF) { sleep_.run_session(ink::SessionEventType::PowerOff, 0); }
    if (!wait_report_ || !report.is_frame) { return; } /* an idle cleanup or power off is not the frame the scene waits for */
    wait_report_ = false;
    if (const std::optional<TopScene> top = top_scene()) { top->scene.on_report(top->state); }
}

/* ---- Bar ---- */

bool AppHost::bar_refresh_allowed() const noexcept {
    return app_ != nullptr && !wait_report_;
}

BarHint AppHost::bar_hint() noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top || is_help_open_) { return {}; }
    return {.text = top->scene.hint_of(top->state), .glyph = ink_kit_gesture_of(bindings_[INK_KEYMAP_COMMAND_SELECT])};
}

/* ---- Keymap ---- */

void AppHost::set_keymap(const ink::KeymapBindings &bindings, uint16_t hold_short_ms) noexcept {
    bindings_      = bindings;
    hold_short_ms_ = hold_short_ms;
    refresh_keymap();
}

const ink_gesture_t *AppHost::binding(ink_keymap_command_t command) const noexcept {
    return command < bindings_.size() ? &bindings_[command] : nullptr;
}

/* Put the user's gestures into the table of the open app and copy the one of the scene on top, then tell input which gestures need
 * waiting (double press, modifier): those in use, or all of them while a scene captures a gesture. */
void AppHost::refresh_keymap() noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    app_table_ = ink::keymap_bind(app_->app_table(), bindings_);
    if (app_table_.count < INK_KEYMAP_ENTRY_MAX) {
        app_table_.entries[app_table_.count++] = {.gesture = bindings_[INK_KEYMAP_COMMAND_HELP], .command = INK_KEYMAP_COMMAND_HELP};
    }
    const ink_keymap_table_t *scene_table = top->scene.keymap();
    scene_table_                          = scene_table != nullptr ? *scene_table : ink_keymap_table_t{};

    constexpr std::array<ink_gesture_button_t, INK_GESTURE_BUTTON_COUNT> buttons = {INK_GESTURE_BUTTON_A, INK_GESTURE_BUTTON_B};
    for (const ink_gesture_button_t button : buttons) {
        const ink_gesture_wait_mask_t mask = is_capturing_
            ? static_cast<ink_gesture_wait_mask_t>(INK_GESTURE_WAIT_DOUBLE | INK_GESTURE_WAIT_MODIFIER)
            : ink::keymap_wait_mask(&scene_table_, app_table_, button);
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_input_set_wait_mask(button, mask));
    }
}

void AppHost::start_capture() noexcept {
    is_capturing_ = true;
    refresh_keymap();
}

/* ---- Scenes ---- */

esp_err_t AppHost::push_scene(uint8_t scene_id, const ink::SceneState &state) noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= scene_count(*app_)) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = stack_.push(scene_id, state.data());
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    mark_changed(static_cast<uint8_t>(stack_.depth() - 1));
    show_top_scene(true);
    return ESP_OK;
}

esp_err_t AppHost::pop_scene() noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    const uint8_t         popped = static_cast<uint8_t>(stack_.depth() - 1);
    const ink::SceneError error  = stack_.pop();
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    mark_changed(popped);
    show_top_scene(false);
    return ESP_OK;
}

esp_err_t AppHost::replace_scene(uint8_t scene_id, const ink::SceneState &state) noexcept {
    if (app_ == nullptr) { return ESP_ERR_INVALID_STATE; }
    if (scene_id >= scene_count(*app_)) { return ESP_ERR_INVALID_ARG; }
    const ink::SceneError error = stack_.replace(scene_id, state.data());
    if (error != ink::SceneError::Ok) { return to_esp_err(error); }
    mark_changed(static_cast<uint8_t>(stack_.depth() - 1));
    show_top_scene(true);
    return ESP_OK;
}

void AppHost::reset_scenes() noexcept {
    if (app_ == nullptr) { return; }
    stack_.reset();
    mark_changed(1); /* every level above the root is gone; the root keeps its state */
    show_top_scene(false);
}

void AppHost::set_wait_report(bool wait) noexcept {
    wait_report_ = wait;
}

std::optional<AppHost::TopScene> AppHost::top_scene() noexcept {
    if (app_ == nullptr) { return std::nullopt; }
    ink::SceneEntry *entry = stack_.top();
    if (entry == nullptr || entry->scene_id >= scene_count(*app_)) { return std::nullopt; }
    return TopScene{.scene = *app_->scenes()[entry->scene_id], .state = entry->state, .index = static_cast<uint8_t>(stack_.depth() - 1)};
}

/* The stack just changed: drop what belonged to the old scene (pending after_report(), capture, help sheet), let a pushed
 * or replaced scene enter, update the keymap, draw. */
void AppHost::show_top_scene(bool call_enter) noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    wait_report_  = false;
    is_capturing_ = false;
    is_help_open_ = false;
    if (call_enter) { top->scene.on_enter(top->state, false); }
    refresh_keymap();
    top->scene.on_draw(top->state);
}

/* Close the open app: save its state into the RTC slot, stop it and forget its stack. */
void AppHost::close() noexcept {
    if (app_ == nullptr) { return; }
    sleep_.save_app_slot();
    app_->stop();
    ink_diag_app_stopped(app_->name());
    app_          = nullptr;
    wait_report_  = false;
    is_capturing_ = false;
    is_help_open_ = false;
    mark_changed(0);
}

/* A scene did not handle BACK: pop it; at the root of an app other than Home, go Home. BACK at the root of Home is ignored. */
void AppHost::go_back() noexcept {
    const bool at_root = pop_scene() == ESP_ERR_INVALID_STATE;
    if (at_root && app_ != apps_[0]) { open_home(); }
}

/* Remember the lowest stack level a scene operation changed during the current command. */
void AppHost::mark_changed(uint8_t index) noexcept {
    changed_from_ = std::min(changed_from_, index);
}

} // namespace ink::system

/* ---- API for scenes ---- */

namespace ink::system {

esp_err_t open_app(uint8_t app_index) noexcept {
    return s_system.apps().open(app_index, std::nullopt, {});
}

esp_err_t push_scene(uint8_t scene_id, const SceneState &state) noexcept {
    return s_system.apps().push_scene(scene_id, state);
}

esp_err_t pop_scene() noexcept {
    return s_system.apps().pop_scene();
}

esp_err_t replace_scene(uint8_t scene_id, const SceneState &state) noexcept {
    return s_system.apps().replace_scene(scene_id, state);
}

void reset_scenes() noexcept {
    s_system.apps().reset_scenes();
}

const Services &services() noexcept {
    return s_system.services();
}

uint8_t app_count() noexcept {
    return s_system.apps().count();
}

const App *app_at(uint8_t app_index) noexcept {
    return s_system.apps().at(app_index);
}

void wait_report(bool wait) noexcept {
    s_system.apps().set_wait_report(wait);
}

void capture_gesture() noexcept {
    s_system.apps().start_capture();
}

ink_kit_gesture_t gesture_glyph(ink_keymap_command_t command) noexcept {
    const ink_gesture_t *gesture = s_system.apps().binding(command);
    return gesture != nullptr ? ink_kit_gesture_of(*gesture) : ink_kit_gesture_t{INK_KIT_GESTURE_NONE};
}

} // namespace ink::system
