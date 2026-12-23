/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Parts of the Settings app shared by its two source files:
 *   ink_app_settings.cpp         the app, option list, gestures of the shared commands
 *   ink_app_settings_device.cpp  device information, erasing the study data
 */
#include "ink_settings.hpp"
#include "ink_system_app.hpp"
#include "ink_system_text.hpp"

#include <cstdint>

namespace ink::settings_app {

inline constexpr const char *TAG = "ink_app_settings";

enum : uint8_t {
    SCENE_OPTIONS = 0, /* root scene; state: MenuState */
    SCENE_GESTURES,    /* gestures of the shared commands; state: MenuState */
    SCENE_DEVICE,      /* device information; state: NoState */
    SCENE_ERASE,       /* confirm erasing the study data; state: NoState */
    SCENE_COUNT,
};

/* WARN: stored in RTC memory: plain numbers, at most kSceneStateBytes. A change needs a new app slot version
 * (ink_system_sleep.cpp). */
struct MenuState {
    uint8_t focus;        /* row in focus */
    uint8_t is_editing;   /* the value of that row is being changed */
    uint8_t choice;       /* option shown while editing */
    uint8_t is_capturing; /* waits for the gesture of that row */
};

struct NoState {
    uint8_t unused;
};

/* Strings of the frame being drawn. Main task only. */
extern TextPool<256> s_text;

inline SettingsStore &store() noexcept {
    return system::services().settings;
}

/* ---- Device scenes (ink_app_settings_device.cpp) ---- */

class DeviceScene final : public SceneOf<NoState> {
  private:
    void enter(NoState &state, bool restored) noexcept override {
        (void)state;
        (void)restored;
    }

    [[nodiscard]] bool        command(NoState &state, ink_keymap_command_t command) noexcept override;
    void                      draw(const NoState &state) const noexcept override;
    [[nodiscard]] const char *label(const NoState &state, ink_keymap_command_t command) const noexcept override;

    [[nodiscard]] const char *hint(const NoState &state) const noexcept override {
        (void)state;
        return "Chọn";
    }
};

/* Gestures of the erase scene. */
extern const ink_keymap_table_t kEraseTable;

class EraseScene final : public SceneOf<NoState> {
  public:
    constexpr EraseScene() noexcept : SceneOf(&kEraseTable) {
    }

  private:
    void enter(NoState &state, bool restored) noexcept override {
        (void)state;
        (void)restored;
    }

    [[nodiscard]] bool        command(NoState &state, ink_keymap_command_t command) noexcept override;
    void                      draw(const NoState &state) const noexcept override;
    [[nodiscard]] const char *label(const NoState &state, ink_keymap_command_t command) const noexcept override;
};

} // namespace ink::settings_app
