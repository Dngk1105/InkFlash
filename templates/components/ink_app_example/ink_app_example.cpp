/* Design: docs/design/app-framework.md */
#include "ink_app_example.hpp"

#include "esp_log.h"
#include "ink_kit_list_view.gen.h"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_example";

/* ---- Scenes ---- */

enum : uint8_t {
    SCENE_MAIN = 0, /* root scene; state: CounterState */
    SCENE_COUNT,
};

/* State of the main scene. WARN: stored in RTC memory; a scene state is plain numbers, at most kSceneStateBytes. */
struct CounterState {
    uint8_t rows; /* rows shown, 0..kRowMax */
};

/* Labels of the rows; the counter shows the first `rows` of them. */
constexpr std::array<const char *, 4> s_labels{"Hàng 1", "Hàng 2", "Hàng 3", "Hàng 4"};
constexpr uint8_t                     kRowMax = s_labels.size();

/* Fill the view data from the scene state; the view (from Figma) knows where everything goes. */
void fill_view(const CounterState &state, ink_kit_list_view_data_t &data) {
    data            = {};
    data.header     = {.title = "Example", .side = "", .tone = INK_KIT_HEADER_TONE_STRONG};
    data.rows_count = std::min(state.rows, kRowMax);
    for (uint8_t i = 0; i < data.rows_count; i++) { data.rows[i].label = s_labels[i]; }
}

/* ---- App and scene ---- */

class MainApp;

/* Root scene: the counter. A scene keeps a reference to its app for what the scenes share (the view data). */
class MainScene final : public SceneOf<CounterState> {
  public:
    constexpr explicit MainScene(MainApp &app) noexcept : app_(app) {
    }

  private:
    void enter(CounterState &state, bool restored) noexcept override;
    bool command(CounterState &state, ink_keymap_command_t command) noexcept override;
    void draw(const CounterState &state) const noexcept override;

    MainApp &app_;
};

/* The app owns its scenes and its view data as fields; it is one static object, so nothing moves after start(). */
class MainApp final : public App {
  public:
    constexpr MainApp() noexcept : App("Example", nullptr), main_(*this) {
    }

    /* Set up what the scenes share, restore the app-level state. This app has neither. */
    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override {
        (void)snapshot;
        return ESP_OK;
    }

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    /* Whole screen. PAGE for a new screen, UI for a small change on the same one. */
    void submit(const CounterState &state, ink_display_intent_t intent) noexcept;

  private:
    ink_kit_list_view_data_t              data_{}; /* a field, not a local: view data is large for a stack */
    MainScene                             main_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&main_}; /* indexed by SCENE_* */
};

/* ---- MainApp ---- */

void MainApp::submit(const CounterState &state, ink_display_intent_t intent) noexcept {
    fill_view(state, data_);
    draw_screen(TAG, intent, [&](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { ink_kit_list_view_draw(canvas, rect, &data_); });
}

/* ---- MainScene ---- */

void MainScene::enter(CounterState &state, bool restored) noexcept {
    if (!restored) { state.rows = 0; }
}

void MainScene::draw(const CounterState &state) const noexcept {
    app_.submit(state, INK_DISPLAY_INTENT_PAGE);
}

/* A change inside the scene redraws at once, without waiting for draw(). */
bool MainScene::command(CounterState &state, ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            if (state.rows < kRowMax) { state.rows++; }
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            state.rows = 0;
            break;
        default:
            return false; /* BACK and unknown commands go back to system */
    }
    app_.submit(state, INK_DISPLAY_INTENT_UI);
    return true;
}

constinit MainApp s_app;

} // namespace

App &app_example() noexcept {
    return s_app;
}

} // namespace ink
