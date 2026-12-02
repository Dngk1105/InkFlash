/* Design: docs/design/figma-to-code.md */
#include "ink_app_foundations.hpp"

#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"
#include "views/foundations_2_landscape_view.gen.h"
#include "views/foundations_2_portrait_view.gen.h"
#include "views/foundations_landscape_view.gen.h"
#include "views/foundations_portrait_view.gen.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <span>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_foundations";

/* ---- Scenes ---- */

enum : uint8_t {
    SCENE_MAIN = 0, /* root scene; state: PageState */
    SCENE_COUNT,
};

enum : uint8_t {
    PAGE_PORTRAIT = 0, /* Figma frame foundations_portrait, 240 x 416 */
    PAGE_LANDSCAPE,    /* Figma frame foundations_landscape, 416 x 240 on a canvas turned 90° */
    PAGE_2_PORTRAIT,   /* Figma frame foundations_2_portrait: dither, select, text, icon */
    PAGE_2_LANDSCAPE,  /* Figma frame foundations_2_landscape */
    PAGE_COUNT,
};

/* WARN: stored in RTC memory; page stays byte 0. */
struct PageState {
    uint8_t page; /* page shown (PAGE_*) */
};

/* A PRESS next page, B PRESS next page, B HOLD back to Home. */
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

/* Draw the page into the canvas bound to a frame. */
void draw_page_view(ink_ui_canvas_t &canvas, uint8_t page) {
    switch (page) {
        case PAGE_LANDSCAPE: {
            foundations_landscape_view_data_t data{};
            foundations_landscape_view_draw(&canvas, &data);
            break;
        }
        case PAGE_2_PORTRAIT: {
            foundations_2_portrait_view_data_t data{};
            foundations_2_portrait_view_draw(&canvas, &data);
            break;
        }
        case PAGE_2_LANDSCAPE: {
            foundations_2_landscape_view_data_t data{};
            foundations_2_landscape_view_draw(&canvas, &data);
            break;
        }
        default: {
            foundations_portrait_view_data_t data{};
            foundations_portrait_view_draw(&canvas, &data);
            break;
        }
    }
}

/* ---- App and scene ---- */

class FoundationsApp;

/* Root scene: one page over the whole screen. */
class MainScene final : public SceneOf<PageState> {
  public:
    constexpr explicit MainScene(FoundationsApp &app) noexcept : app_(app) {
    }

  private:
    void enter(PageState &state, bool restored) noexcept override;
    bool command(PageState &state, ink_keymap_command_t command) noexcept override;
    void draw(const PageState &state) const noexcept override;

    FoundationsApp &app_;
};

class FoundationsApp final : public App {
  public:
    constexpr FoundationsApp() noexcept : App("Foundations", s_app_table, false), main_(*this) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override;

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    /* Draw page `page` over the whole screen: intent PAGE, every pixel may change. */
    void submit_page(uint8_t page) noexcept;

  private:
    ink_ui_canvas_t                       portrait_{};  /* WARN: must not move after start(); the app is static */
    ink_ui_canvas_t                       landscape_{}; /* WARN: same as portrait_ */
    MainScene                             main_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&main_}; /* indexed by SCENE_* */
};

/* ---- FoundationsApp ---- */

/* Create one canvas per orientation; runs on the main task, after the display started. */
esp_err_t FoundationsApp::start(std::span<const uint8_t> snapshot) noexcept {
    (void)snapshot; /* no app-level state */
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (Canvas(portrait_).init(info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    if (Canvas(landscape_).init(info, INK_UI_ROTATION_90) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

void FoundationsApp::submit_page(uint8_t page) noexcept {
    const bool       landscape = page == PAGE_LANDSCAPE || page == PAGE_2_LANDSCAPE;
    ink_ui_canvas_t &canvas    = landscape ? landscape_ : portrait_;
    draw_frame(canvas, TAG, INK_DISPLAY_INTENT_PAGE, 0, [&] { draw_page_view(canvas, page); });
}

/* ---- MainScene ---- */

void MainScene::enter(PageState &state, bool restored) noexcept {
    if (!restored || state.page >= PAGE_COUNT) { state.page = PAGE_PORTRAIT; }
}

void MainScene::draw(const PageState &state) const noexcept {
    app_.submit_page(state.page);
}

/* NEXT and SELECT show the next page, wrapping after the last one. */
bool MainScene::command(PageState &state, ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
        case INK_KEYMAP_COMMAND_SELECT:
            state.page = static_cast<uint8_t>((state.page + 1) % PAGE_COUNT);
            app_.submit_page(state.page);
            return true;
        default:
            return false; /* BACK goes back to system (Home) */
    }
}

constinit FoundationsApp s_foundations;

} // namespace

App &app_foundations() noexcept {
    return s_foundations;
}

} // namespace ink
