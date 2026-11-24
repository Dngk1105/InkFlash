/* Design: docs/design/app-framework.md */
#include "ink_app_home.h"

#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_gesture_types.h"
#include "ink_platform.h"
#include "ink_ui.h"
#include "views/home_help_portrait_view.gen.h"
#include "views/home_main_portrait_view.gen.h"
#include <string.h>

static const char *TAG = "ink_app_home";

/* ---- Scenes and commands ---- */

enum : uint8_t {
    HOME_SCENE_ROOM = 0, /* root scene; state bytes: ROOM_STATE_* */
    HOME_SCENE_HELP,     /* popup over the room; state = copy of the room state */
    HOME_SCENE_COUNT,
};

enum : uint8_t {
    ROOM_STATE_SELECTED = 0, /* selected item */
    ROOM_STATE_NOTICE,       /* 1 = the bar shows "not available" in place of the button labels */
};

#define COMMAND_HELP INK_KEYMAP_COMMAND_APP_BASE

/* A PRESS previous, B PRESS next, B HOLD select, A HOLD back (closes help; ignored at the root of Home), A+B PRESS help.
 * REVIEW(app_home): A+B PRESS for help is meant for every app; system does not reserve it yet. */
static const ink_keymap_table_t s_app_table = {
    .count = 5,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_NEXT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_PREV},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_BACK},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_PRESS},
             .command = COMMAND_HELP},
                  },
};

/* ---- Shared resources (created in start) ---- */

static ink_ui_canvas_t s_canvas;

/* ---- One frame ---- */

/* Acquire a frame and bind the canvas to it; the frame already holds the latest submitted image. */
static bool begin_frame(void) {
    uint8_t *frame = ink_display_acquire();
    if (frame == nullptr) {
        ESP_LOGE(TAG, "acquire");
        return false;
    }
    ink_ui_canvas_bind(&s_canvas, frame);
    return true;
}

/* Submit the drawn frame; the canvas is unbound so nothing draws into a submitted frame. */
static void end_frame(ink_display_intent_t intent, uint8_t flags) {
    uint8_t        *frame = ink_ui_canvas_frame(&s_canvas, nullptr);
    const esp_err_t error = ink_display_submit(frame, ink_platform_now_ms(), intent, flags);
    if (error != ESP_OK) { ESP_LOGE(TAG, "submit: %s", esp_err_to_name(error)); }
    ink_ui_canvas_bind(&s_canvas, nullptr);
}

/* ---- Items: the mascots of the room, then every app that has no mascot ---- */

enum : uint8_t {
    MASCOT_FLASHCARD = 0,
    MASCOT_SETTINGS,
    MASCOT_SLEEP,
    MASCOT_COUNT,
};

/* Name of the app a mascot opens; the sleep mascot opens no app. */
static const char *const s_mascot_names[MASCOT_COUNT] = {
    [MASCOT_FLASHCARD] = "Flashcard",
    [MASCOT_SETTINGS]  = "Settings",
    [MASCOT_SLEEP]     = "Ngủ",
};

/* Index of the app named `name` in the app list, 0 (Home) when it is not built into the firmware. */
static uint8_t app_index_of(const char *name) {
    for (uint8_t i = 1; i < ink_system_app_count(); i++) {
        if (strcmp(ink_system_app_at(i)->name, name) == 0) { return i; }
    }
    return 0;
}

static bool app_has_mascot(uint8_t app_index) {
    for (uint8_t i = 0; i < MASCOT_COUNT; i++) {
        if (strcmp(ink_system_app_at(app_index)->name, s_mascot_names[i]) == 0) { return true; }
    }
    return false;
}

static uint8_t item_count(void) {
    uint8_t count = MASCOT_COUNT;
    for (uint8_t i = 1; i < ink_system_app_count(); i++) {
        if (!app_has_mascot(i)) { count++; }
    }
    return count;
}

/* App opened by `item`, 0 = none (sleep, or an app that is not built into the firmware). */
static uint8_t item_app(uint8_t item) {
    if (item == MASCOT_SLEEP) { return 0; }
    if (item < MASCOT_COUNT) { return app_index_of(s_mascot_names[item]); }
    uint8_t position = MASCOT_COUNT;
    for (uint8_t i = 1; i < ink_system_app_count(); i++) {
        if (app_has_mascot(i)) { continue; }
        if (position++ == item) { return i; }
    }
    return 0;
}

static const char *item_name(uint8_t item) {
    return item < MASCOT_COUNT ? s_mascot_names[item] : ink_system_app_at(item_app(item))->name;
}

/* TODO(app_home): Flashcard shows the number of due cards once study exists. */
static const char *item_status(uint8_t item) {
    if (item == MASCOT_SLEEP) { return "Tắt màn, giữ chỗ đang xem"; }
    return item_app(item) != 0 ? "Sẵn sàng" : "Chưa có app này";
}

/* ---- Labels from the keymap table ---- */

static const char *command_label(ink_keymap_command_t command) {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            return "Next";
        case INK_KEYMAP_COMMAND_PREV:
            return "Prev";
        case INK_KEYMAP_COMMAND_SELECT:
            return "Select";
        case INK_KEYMAP_COMMAND_BACK:
            return "Close";
        case COMMAND_HELP:
            return "Help";
        default:
            return "";
    }
}

static const char *press_label(ink_gesture_button_t button) {
    const ink_gesture_t  gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, button, INK_GESTURE_TYPE_PRESS};
    ink_keymap_command_t command;
    return ink_keymap_lookup(nullptr, &s_app_table, &gesture, &command) ? command_label(command) : "";
}

/* Short text of the gestures the Home table uses.
 * EXTEND(app_home): add the other gestures when a user can remap the table in Settings. */
static const char *gesture_label(const ink_gesture_t *gesture) {
    if (gesture->button == INK_GESTURE_BUTTON_AB) { return "A+B"; }
    const bool is_a = gesture->button == INK_GESTURE_BUTTON_A;
    switch (gesture->type) {
        case INK_GESTURE_TYPE_PRESS:
            return is_a ? "A" : "B";
        case INK_GESTURE_TYPE_DOUBLE_PRESS:
            return is_a ? "A 2 lần" : "B 2 lần";
        case INK_GESTURE_TYPE_HOLD:
            return is_a ? "A giữ 2s" : "B giữ 2s";
        default:
            return "";
    }
}

/* ---- Scene room ---- */

/* TODO(app_home): landscape view (home_main_landscape) once system knows the orientation.
 * TODO(app_home): gesture sprites of the bar once system owns the bar; the view draws both buttons idle.
 * PERF(app_home): every object of the room is its own bitmap; draw time is not measured. */
static home_main_portrait_view_data_t room_data(const uint8_t *state) {
    const uint8_t selected = state[ROOM_STATE_SELECTED];
    const bool    notice   = state[ROOM_STATE_NOTICE] != 0;
    return (home_main_portrait_view_data_t){
        .show_flashcard_idle     = selected != MASCOT_FLASHCARD,
        .show_flashcard_selected = selected == MASCOT_FLASHCARD,
        .show_flashcard_marker   = selected == MASCOT_FLASHCARD,
        .show_settings_idle      = selected != MASCOT_SETTINGS,
        .show_settings_selected  = selected == MASCOT_SETTINGS,
        .show_settings_marker    = selected == MASCOT_SETTINGS,
        .show_sleep_idle         = selected != MASCOT_SLEEP,
        .show_sleep_selected     = selected == MASCOT_SLEEP,
        .show_sleep_marker       = selected == MASCOT_SLEEP,
        .app_name                = item_name(selected),
        .status                  = item_status(selected),
        .show_hint               = !notice,
        .label_a                 = press_label(INK_GESTURE_BUTTON_A),
        .label_b                 = press_label(INK_GESTURE_BUTTON_B),
        .show_notice             = notice,
        .notice                  = "Chưa có app",
        .show_hold               = false,
        .hold_label              = "",
    };
}

static void room_submit(const uint8_t *state, ink_display_intent_t intent) {
    if (!begin_frame()) { return; }
    const home_main_portrait_view_data_t data = room_data(state);
    home_main_portrait_view_draw(&s_canvas, &data);
    end_frame(intent, 0);
}

/* A fresh open starts from zeros. A restored selection is checked: the app list may be shorter after a firmware update. */
static void room_enter(uint8_t *state, bool restored) {
    (void)restored;
    if (state[ROOM_STATE_SELECTED] >= item_count()) { state[ROOM_STATE_SELECTED] = MASCOT_FLASHCARD; }
    state[ROOM_STATE_NOTICE] = 0;
}

/* Whole screen: intent PAGE, because the scene just opened or came back (help closed). */
static void room_draw(const uint8_t *state) {
    room_submit(state, INK_DISPLAY_INTENT_PAGE);
}

/* Move the selection, wrapping at both ends: intent TEXT, because the info text changes. */
static void room_move(uint8_t *state, int8_t step) {
    const uint8_t count        = item_count();
    state[ROOM_STATE_SELECTED] = (uint8_t)((state[ROOM_STATE_SELECTED] + count + step) % count);
    state[ROOM_STATE_NOTICE]   = 0;
    room_submit(state, INK_DISPLAY_INTENT_TEXT);
}

static void room_activate(uint8_t *state) {
    const uint8_t selected = state[ROOM_STATE_SELECTED];
    if (selected == MASCOT_SLEEP) {
        ink_system_sleep();
        return;
    }
    const uint8_t app = item_app(selected);
    if (app != 0) {
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_system_open_app(app));
        return;
    }
    state[ROOM_STATE_NOTICE] = 1;
    room_submit(state, INK_DISPLAY_INTENT_TEXT);
}

static bool room_command(uint8_t *state, ink_keymap_command_t command) {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            room_move(state, 1);
            return true;
        case INK_KEYMAP_COMMAND_PREV:
            room_move(state, -1);
            return true;
        case INK_KEYMAP_COMMAND_SELECT:
            room_activate(state);
            return true;
        case COMMAND_HELP:
            ESP_ERROR_CHECK_WITHOUT_ABORT(ink_system_scene_push(HOME_SCENE_HELP, state));
            return true;
        default:
            return false; /* BACK at the root of Home is ignored by system */
    }
}

/* ---- Scene help ---- */

static void help_enter(uint8_t *state, bool restored) {
    room_enter(state, restored);
}

/* Popup over the room. After wake the frame holds the background frame, so the room is drawn first. */
static void help_draw(const uint8_t *state) {
    if (!begin_frame()) { return; }
    const home_main_portrait_view_data_t room = room_data(state);
    home_main_portrait_view_draw(&s_canvas, &room);

    home_help_portrait_view_data_t data = {.title = "Trợ giúp"};
    for (uint8_t i = 0; i < s_app_table.count && data.commands_count < HOME_HELP_PORTRAIT_VIEW_COMMANDS_MAX - 1; i++) {
        const ink_keymap_entry_t *entry      = &s_app_table.entries[i];
        data.commands[data.commands_count++] = (home_help_portrait_view_commands_row_t){
            .gesture = gesture_label(&entry->gesture),
            .command = command_label(entry->command),
        };
    }
    /* HOLD_AB_LONG belongs to system, so it is not in the app table. */
    data.commands[data.commands_count++] = (home_help_portrait_view_commands_row_t){.gesture = "A+B 30s", .command = "Ngủ"};
    home_help_portrait_view_draw_help(&s_canvas, &data);
    end_frame(INK_DISPLAY_INTENT_UI, INK_DISPLAY_FLAG_REDRAW_WINDOW);
}

/* A+B closes the popup; BACK is left to system, which pops the scene. */
static bool help_command(uint8_t *state, ink_keymap_command_t command) {
    (void)state;
    if (command == COMMAND_HELP) { ESP_ERROR_CHECK_WITHOUT_ABORT(ink_system_scene_pop()); }
    return command != INK_KEYMAP_COMMAND_BACK;
}

static const ink_system_scene_t s_scenes[HOME_SCENE_COUNT] = {
    [HOME_SCENE_ROOM] = {.enter = room_enter, .command = room_command, .draw = room_draw, .keymap = nullptr},
    [HOME_SCENE_HELP] = {.enter = help_enter, .command = help_command, .draw = help_draw, .keymap = nullptr},
};

/* ---- App ---- */

/* Create the canvas the scene draws with; runs on the main task, after the display started. */
static esp_err_t home_start(const uint8_t *snapshot, size_t length) {
    (void)snapshot; /* no app-level state */
    (void)length;
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (ink_ui_canvas_init(&s_canvas, &info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

const ink_system_app_t ink_app_home = {
    .name        = "Home",
    .start       = home_start,
    .save        = nullptr,
    .stop        = nullptr,
    .app_table   = &s_app_table,
    .scenes      = s_scenes,
    .scene_count = HOME_SCENE_COUNT,
};
