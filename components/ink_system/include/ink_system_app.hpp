/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Interface between system and the apps: what an app declares (ink::App, its scenes ink::SceneOf<State>) and what a
 * scene may call back (ink::system: scene stack, open another app, bar, sleep). Everything here runs on the main task.
 * An app uses only this header, display, ui and the services; it never touches the scene stack, the queue or another app.
 * system is a single instance, so scenes call it through free functions (link-time DI, docs/design/principles.md 7).
 */
#include "esp_err.h"
#include "ink_keymap_types.h"
#include "ink_scene.hpp"
#include "ink_system_services.hpp"
#include "ink_ui.h"

#include <cstdint>
#include <span>

namespace ink {

inline constexpr uint32_t kKeepAwakeMaxMs = 30000; /**< longest wake extension of one system::keep_awake() call, ms */

/* ---- Declared by the app ---- */

/**
 * One app: lifecycle calls, app table and scenes. The list of apps is fixed at build time (main.cpp). Every app is a
 * static object that owns its scenes and its canvases as fields; never copied, never deleted through App.
 */
class App {
  public:
    App(const App &)            = delete;
    App &operator=(const App &) = delete;

    /**
     * @brief Open the app: set up what the scenes share (canvases...), restore the app-level state.
     * @par Called from
     * Main task (system), after the display started.
     * @param snapshot App-level state written by save() before sleep; empty = fresh open.
     * @retval ESP_OK the app is open.
     * @return Any other code: the app could not open; system opens Home instead.
     */
    [[nodiscard]] virtual esp_err_t start(std::span<const uint8_t> snapshot) noexcept = 0;

    /**
     * @brief Write the app-level state before sleep. The default writes nothing (the bytes stay zero).
     * @par Called from
     * Main task (system).
     */
    virtual void save(std::span<uint8_t> snapshot) const noexcept {
        (void)snapshot;
    }

    /**
     * @brief Release everything start() set up. The default does nothing.
     * @par Called from
     * Main task (system), before another app opens.
     */
    virtual void stop() noexcept {
    }

    /**
     * @brief List the scenes of the app.
     * @return Every scene, indexed by scene id; scenes()[0] is the root scene.
     */
    [[nodiscard]] virtual std::span<Scene *const> scenes() const noexcept = 0;

    /** @return Short label of a command in the bar; "" = none. The default has no labels. */
    [[nodiscard]] virtual const char *command_label(ink_keymap_command_t command) const noexcept {
        (void)command;
        return "";
    }

    /** @return Name shown by Home. */
    [[nodiscard]] const char *name() const noexcept {
        return name_;
    }

    /** @return Default gestures of the app's commands; maps BACK. */
    [[nodiscard]] const ink_keymap_table_t &app_table() const noexcept {
        return app_table_;
    }

    /** @return True when the app draws the bar with system::draw_bar(); system then keeps it up to date. */
    [[nodiscard]] bool shows_bar() const noexcept {
        return shows_bar_;
    }

  protected:
    constexpr App(const char *name, const ink_keymap_table_t &app_table, bool shows_bar) noexcept
        : name_(name), app_table_(app_table), shows_bar_(shows_bar) {
    }

    ~App() = default;

  private:
    const char               *name_;
    const ink_keymap_table_t &app_table_;
    bool                      shows_bar_;
};

} // namespace ink

/* ---- Called by scenes ---- */

namespace ink::system {

/**
 * @brief Push a scene on the stack, call its enter() with restored = false, then its draw().
 * @par Called from
 * Main task, from a scene.
 * @param state Copied into the new entry; zeros by default.
 * @retval ESP_ERR_INVALID_STATE no app is open.
 * @retval ESP_ERR_INVALID_ARG scene_id is not a scene of the open app.
 * @retval ESP_ERR_NO_MEM the stack is full; it is unchanged and the caller handles the error.
 */
[[nodiscard]] esp_err_t push_scene(uint8_t scene_id, const SceneState &state = {}) noexcept;

/** @brief push_scene() with a typed state. */
template <SceneStateType State> [[nodiscard]] esp_err_t push_scene(uint8_t scene_id, const State &state) noexcept {
    return push_scene(scene_id, scene_state_of(state));
}

/**
 * @brief Pop the scene on top, then call draw() of the scene now on top.
 * @par Called from
 * Main task, from a scene.
 * @retval ESP_ERR_INVALID_STATE no app is open, or only the root scene is left; the root is never popped.
 */
[[nodiscard]] esp_err_t pop_scene() noexcept;

/**
 * @brief Replace the scene on top (same depth), call its enter() with restored = false, then its draw().
 * @par Called from
 * Main task, from a scene.
 * @retval ESP_ERR_INVALID_STATE no app is open.
 * @retval ESP_ERR_INVALID_ARG scene_id is not a scene of the open app.
 */
[[nodiscard]] esp_err_t replace_scene(uint8_t scene_id, const SceneState &state = {}) noexcept;

/** @brief replace_scene() with a typed state. */
template <SceneStateType State> [[nodiscard]] esp_err_t replace_scene(uint8_t scene_id, const State &state) noexcept {
    return replace_scene(scene_id, scene_state_of(state));
}

/**
 * @brief Drop every scene above the root, then call draw() of the root scene (its state is kept).
 * @par Called from
 * Main task, from a scene.
 */
void reset_scenes() noexcept;

/**
 * @brief Close the open app and open app `app_index` with a fresh scene stack (root scene, state zeros).
 * @par Called from
 * Main task (Home, system).
 * @retval ESP_ERR_INVALID_ARG app_index is out of range.
 * @return Other codes come from the start() of the app; Home is opened instead, unless Home itself failed.
 */
[[nodiscard]] esp_err_t open_app(uint8_t app_index) noexcept;

/**
 * @brief Get the services shared by every app.
 * @par Called from
 * Main task, from an open app or its scenes. WARN: not from name(), scenes(), app_table() or keymap(): system reads them
 * at boot, before it has the services.
 */
[[nodiscard]] const Services &services() noexcept;

/** @brief Number of apps; app 0 is Home. */
[[nodiscard]] uint8_t app_count() noexcept;

/**
 * @brief Get an app by index.
 * @return The app, or nullptr if app_index is out of range.
 */
[[nodiscard]] const App *app_at(uint8_t app_index) noexcept;

/**
 * @brief Draw the bar (gesture pictures, labels) into the frame `canvas` is bound to. Call it in every whole-screen draw
 *        of an app with shows_bar(), before submit.
 * @par Called from
 * Main task, from a scene.
 */
void draw_bar(ink_ui_canvas_t &canvas) noexcept;

/**
 * @brief Show a short text in the bar in place of the button labels until the next gesture.
 * @param text Must live until the next gesture (string literal); nullptr = none.
 */
void notice(const char *text) noexcept;

/** @brief Save and go to deep sleep now (the sleep item of Home); returns at once, sleep follows the display report. */
void sleep() noexcept;

/**
 * @brief Ask system not to sleep for `ms` (for example while playing audio).
 * @param ms Capped at kKeepAwakeMaxMs; ask again to keep going.
 */
void keep_awake(uint32_t ms) noexcept;

/**
 * @brief Call after_report() of the scene on top once, when the next frame report arrives (second phase of a two-phase
 *        draw: UI frame first, TEXT frame after the display task took the first). Cleared when the scene changes.
 * @par Called from
 * Main task, from a scene.
 * @param wait False cancels the request.
 */
void wait_report(bool wait = true) noexcept;

} // namespace ink::system
