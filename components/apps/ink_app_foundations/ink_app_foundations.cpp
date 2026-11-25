/* Design: docs/design/figma-to-code.md */
extern "C" {
#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_platform.h"
#include "ink_ui.h"
#include "views/foundations_2_landscape_view.gen.h"
#include "views/foundations_2_portrait_view.gen.h"
#include "views/foundations_landscape_view.gen.h"
#include "views/foundations_portrait_view.gen.h"
}

#include "ink_app_foundations.h"
#include "ink_system_app.h"
#include "ink_system_frame.hpp"

#include <cstdint>

static const char *TAG = "ink_app_foundations";

/* ---- Scenes ---- */

enum : uint8_t {
    SCENE_MAIN = 0, /* root scene; state byte 0 = page shown (PAGE_*) */
    SCENE_COUNT,
};

enum : uint8_t {
    PAGE_PORTRAIT = 0, /* Figma frame foundations_portrait, 240 x 416 */
    PAGE_LANDSCAPE,    /* Figma frame foundations_landscape, 416 x 240 on a canvas turned 90° */
    PAGE_2_PORTRAIT,   /* Figma frame foundations_2_portrait: dither, select, text, icon */
    PAGE_2_LANDSCAPE,  /* Figma frame foundations_2_landscape */
    PAGE_COUNT,
};

/* ---- Shared resources (created in start) ---- */

static ink_ui_canvas_t s_portrait;
static ink_ui_canvas_t s_landscape;

/* ---- Page draw context (main task only) ---- */

struct PageDrawCtx {
    ink_ui_canvas_t *canvas;
    uint8_t          page;
};

static PageDrawCtx s_page_ctx;

/* Draw the current page into the canvas already bound to a frame. */
static void draw_page_into_canvas(void) {
    switch (s_page_ctx.page) {
        case PAGE_LANDSCAPE: {
            foundations_landscape_view_data_t data{};
            foundations_landscape_view_draw(s_page_ctx.canvas, &data);
            break;
        }
        case PAGE_2_PORTRAIT: {
            foundations_2_portrait_view_data_t data{};
            foundations_2_portrait_view_draw(s_page_ctx.canvas, &data);
            break;
        }
        case PAGE_2_LANDSCAPE: {
            foundations_2_landscape_view_data_t data{};
            foundations_2_landscape_view_draw(s_page_ctx.canvas, &data);
            break;
        }
        default: {
            foundations_portrait_view_data_t data{};
            foundations_portrait_view_draw(s_page_ctx.canvas, &data);
            break;
        }
    }
}

/* Draw page `page` over the whole screen: intent PAGE, every pixel may change. */
static void draw_page(uint8_t page) {
    const bool       landscape = page == PAGE_LANDSCAPE || page == PAGE_2_LANDSCAPE;
    ink_ui_canvas_t *canvas    = landscape ? &s_landscape : &s_portrait;
    s_page_ctx                 = {.canvas = canvas, .page = page};
    ink::FrameLease lease(*canvas);
    if (!lease) {
        ESP_LOGE(TAG, "acquire");
        return;
    }
    draw_page_into_canvas();
    const esp_err_t err = lease.submit(ink_platform_now_ms(), INK_DISPLAY_INTENT_PAGE, 0);
    if (err != ESP_OK) { ESP_LOGE(TAG, "submit: %s", esp_err_to_name(err)); }
}

/* ---- Scene main ---- */

static void main_enter(uint8_t *state, bool restored) {
    if (!restored || state[0] >= PAGE_COUNT) { state[0] = PAGE_PORTRAIT; }
}

static void main_draw(const uint8_t *state) {
    draw_page(state[0]);
}

/* NEXT and SELECT show the next page, wrapping after the last one. */
static bool main_command(uint8_t *state, ink_keymap_command_t command) {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
        case INK_KEYMAP_COMMAND_SELECT:
            state[0] = static_cast<uint8_t>((state[0] + 1) % PAGE_COUNT);
            draw_page(state[0]);
            return true;
        default:
            return false; /* BACK goes back to system (Home) */
    }
}

static const ink_system_scene_t s_scenes[SCENE_COUNT] = {
    [SCENE_MAIN] = {.enter = main_enter, .command = main_command, .draw = main_draw, .keymap = nullptr},
};

/* ---- App ---- */

/* A PRESS next page, B PRESS next page, B HOLD back to Home. */
static const ink_keymap_table_t s_app_table = {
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

/* Create one canvas per orientation; runs on the main task, after the display started. */
static esp_err_t app_start(const uint8_t *snapshot, size_t length) {
    (void)snapshot; /* no app-level state */
    (void)length;
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (ink_ui_canvas_init(&s_portrait, &info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    if (ink_ui_canvas_init(&s_landscape, &info, INK_UI_ROTATION_90) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

extern "C" const ink_system_app_t ink_app_foundations = {
    .name          = "Foundations",
    .start         = app_start,
    .save          = nullptr,
    .stop          = nullptr,
    .app_table     = &s_app_table,
    .scenes        = s_scenes,
    .scene_count   = SCENE_COUNT,
    .shows_bar     = false,
    .command_label = nullptr,
};
