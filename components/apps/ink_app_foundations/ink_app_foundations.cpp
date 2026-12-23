/* Design: docs/design/figma-to-code.md */
#include "ink_app_foundations.hpp"

#include "esp_log.h"
#include "ink_kit.h"
#include "ink_system_frame.hpp"
#include "views/foundations_states.gen.h"

#include <array>
#include <cstdint>
#include <span>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_foundations";

enum : uint8_t {
    SCENE_MAIN = 0, /* root scene; state: ViewerState */
    SCENE_COUNT,
};

/* WARN: stored in RTC memory. */
struct ViewerState {
    uint8_t index; /* in foundations_states */
};

bool fits_screen(uint8_t index) noexcept {
    const ink_ui_rect_t rect = system::content_rect();
    return foundations_states[index].landscape == (rect.width > rect.height);
}

/* The next state, in steps of `step`, that is made for this orientation; there is at least one for each. */
uint8_t next_state(uint8_t index, uint8_t step) noexcept {
    for (uint8_t i = 0; i < foundations_states_count; i++) {
        index = static_cast<uint8_t>((index + step) % foundations_states_count);
        if (fits_screen(index)) { break; }
    }
    return index;
}

class ViewerScene final : public SceneOf<ViewerState> {
  private:
    void enter(ViewerState &state, bool restored) noexcept override {
        (void)restored;
        if (state.index >= foundations_states_count) { state.index = 0; }
        if (!fits_screen(state.index)) { state.index = next_state(state.index, 1); }
    }

    /* The text intent on purpose: it leaves the ghosting a change of screen would clean. SELECT draws the state cleanly. */
    [[nodiscard]] bool command(ViewerState &state, ink_keymap_command_t command) noexcept override {
        switch (command) {
            case INK_KEYMAP_COMMAND_NEXT:
                state.index = next_state(state.index, 1);
                break;
            case INK_KEYMAP_COMMAND_PREV:
                state.index = next_state(state.index, static_cast<uint8_t>(foundations_states_count - 1));
                break;
            case INK_KEYMAP_COMMAND_SELECT:
                draw(state);
                return true;
            default:
                return false;
        }
        submit(state, INK_DISPLAY_INTENT_TEXT);
        return true;
    }

    void draw(const ViewerState &state) const noexcept override {
        submit(state, INK_DISPLAY_INTENT_PAGE);
    }

    void submit(const ViewerState &state, ink_display_intent_t intent) const noexcept {
        const foundations_state_t &shown = foundations_states[state.index];
        ESP_LOGI(TAG, "state %s", shown.name);
        draw_screen(TAG, intent, [&](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { shown.draw(canvas, rect, shown.data); });
    }
};

class FoundationsApp final : public App {
  public:
    constexpr FoundationsApp() noexcept : App("Kit", nullptr) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override {
        (void)snapshot;
        return ESP_OK;
    }

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

  private:
    ViewerScene                           viewer_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&viewer_};
};

constinit FoundationsApp s_app;

} // namespace

App &app_foundations() noexcept {
    return s_app;
}

} // namespace ink
