/* Design: docs/design/app-framework.md */
#include "ink_app_example.hpp"

#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"
#include "views/example_view.gen.h"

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
    uint8_t rows; /* rows shown, 0..EXAMPLE_VIEW_ROWS_MAX */
};

/* A PRESS adds a row, B PRESS clears, B HOLD back to Home. */
constexpr ink_keymap_table_t s_app_table = {
    .count = 3,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_NEXT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_BACK},
                  },
};

/* Labels of the rows; the counter shows the first `rows` of them. */
constexpr std::array<const char *, EXAMPLE_VIEW_ROWS_MAX> s_labels{"Hàng 1", "Hàng 2", "Hàng 3", "Hàng 4"};

/* Fill the view data from the scene state. */
example_view_data_t view_data(const CounterState &state) {
    const uint8_t       rows = state.rows < EXAMPLE_VIEW_ROWS_MAX ? state.rows : EXAMPLE_VIEW_ROWS_MAX;
    example_view_data_t data{};
    data.title           = "Example";
    data.rows_count      = rows;
    data.show_empty_hint = rows == 0;
    for (uint8_t i = 0; i < rows; i++) { data.rows[i].label = s_labels[i]; }
    return data;
}

/* ---- App and scene ---- */

class MainApp;

/* Root scene: the counter. A scene keeps a reference to its app for what the scenes share (the canvas). */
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

/* The app owns its scenes and its canvas as fields; it is one static object, so nothing moves after start(). */
class MainApp final : public App {
  public:
    constexpr MainApp() noexcept : App("Example", s_app_table, false), main_(*this) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override;

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    /* Whole screen: intent PAGE. */
    void submit_page(const CounterState &state) noexcept;

    /* Only part:body, at once: intent UI for a small change. */
    void submit_body(const CounterState &state) noexcept;

  private:
    ink_ui_canvas_t                       canvas_{}; /* WARN: must not move after start() */
    MainScene                             main_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&main_}; /* indexed by SCENE_* */
};

/* ---- MainApp ---- */

/* Create what every scene shares: here only the canvas. start() runs on the main task, after the display started. */
esp_err_t MainApp::start(std::span<const uint8_t> snapshot) noexcept {
    (void)snapshot; /* no app-level state: the scene stack is all there is to restore */
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (Canvas(canvas_).init(info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

void MainApp::submit_page(const CounterState &state) noexcept {
    const example_view_data_t data = view_data(state);
    draw_frame(canvas_, TAG, INK_DISPLAY_INTENT_PAGE, 0, [&] { example_view_draw(&canvas_, &data); });
}

void MainApp::submit_body(const CounterState &state) noexcept {
    const example_view_data_t data = view_data(state);
    draw_frame(canvas_, TAG, INK_DISPLAY_INTENT_UI, 0, [&] { example_view_draw_body(&canvas_, &data); });
}

/* ---- MainScene ---- */

void MainScene::enter(CounterState &state, bool restored) noexcept {
    if (!restored) { state.rows = 0; }
}

void MainScene::draw(const CounterState &state) const noexcept {
    app_.submit_page(state);
}

/* A change inside the scene redraws at once, without waiting for draw(). */
bool MainScene::command(CounterState &state, ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            if (state.rows < EXAMPLE_VIEW_ROWS_MAX) { state.rows++; }
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            state.rows = 0;
            break;
        default:
            return false; /* BACK and unknown commands go back to system */
    }
    app_.submit_body(state);
    return true;
}

constinit MainApp s_app;

} // namespace

App &app_example() noexcept {
    return s_app;
}

} // namespace ink
