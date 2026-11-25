/* Design: docs/design/app-framework.md */
#include "ink_app_cpp_example.hpp"

extern "C" {
#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_platform.h"
#include "ink_ui.h"
}

#include <array>
#include <cstddef>
#include <cstdint>

namespace {

constexpr const char *TAG = "ink_app_cpp_example";

enum SceneId : uint8_t {
    SCENE_MAIN = 0,
    SCENE_COUNT,
};

ink_ui_canvas_t s_canvas{};

bool begin_frame() noexcept {
    uint8_t *frame = ink_display_acquire();
    if (frame == nullptr) {
        ESP_LOGE(TAG, "acquire");
        return false;
    }
    ink_ui_canvas_bind(&s_canvas, frame);
    return true;
}

void end_frame(ink_display_intent_t intent, uint8_t flags) noexcept {
    uint8_t        *frame = ink_ui_canvas_frame(&s_canvas, nullptr);
    const esp_err_t error = ink_display_submit(frame, ink_platform_now_ms(), intent, flags);
    if (error != ESP_OK) { ESP_LOGE(TAG, "submit: %s", esp_err_to_name(error)); }
    ink_ui_canvas_bind(&s_canvas, nullptr);
}

void main_enter(uint8_t *state, bool restored) {
    if (!restored) { state[0] = 0; }
}

void main_draw(const uint8_t *state) {
    if (!begin_frame()) { return; }
    const ink_ui_rect_t  bounds = ink_ui_canvas_bounds(&s_canvas);
    const ink_ui_paint_t white{
        {255, 255, 255},
        INK_UI_PAINT_MODE_COPY
    };
    const ink_ui_paint_t black{
        {0, 0, 0},
        INK_UI_PAINT_MODE_COPY
    };
    ink_ui_fill(&s_canvas, bounds, 0, white);
    if (state[0] > 0) {
        const ink_ui_rect_t box = ink_ui_rect_inset(bounds, 24, 24);
        ink_ui_stroke(&s_canvas, box, 2, 0, black);
    }
    ink_system_draw_bar(&s_canvas);
    end_frame(INK_DISPLAY_INTENT_PAGE, 0);
}

bool main_command(uint8_t *state, ink_keymap_command_t command) {
    switch (command) {
        case INK_KEYMAP_COMMAND_SELECT:
            state[0] = state[0] == 0 ? 1 : 0;
            main_draw(state);
            return true;
        default:
            return false;
    }
}

constexpr std::array<ink_system_scene_t, SCENE_COUNT> s_scenes{
    {
     {.enter = main_enter, .command = main_command, .draw = main_draw, .keymap = nullptr},
     }
};

const ink_keymap_table_t s_app_table = {
    .count = 2,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_BACK},
                  },
};

esp_err_t app_start(const uint8_t *snapshot, size_t length) {
    (void)snapshot;
    (void)length;
    ink_display_frame_info_t info{};
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (ink_ui_canvas_init(&s_canvas, &info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

} // namespace

extern "C" const ink_system_app_t ink_app_cpp_example = {
    .name          = "C++ Example",
    .start         = app_start,
    .save          = nullptr,
    .stop          = nullptr,
    .app_table     = &s_app_table,
    .scenes        = s_scenes.data(),
    .scene_count   = SCENE_COUNT,
    .shows_bar     = true,
    .command_label = nullptr,
};
