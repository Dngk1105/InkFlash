/* Design: docs/design/app-framework.md */
#include "ink_app_home.hpp"

#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_gesture_types.h"
#include "ink_study.hpp"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"
#include "views/home_help_portrait_view.gen.h"
#include "views/home_main_portrait_view.gen.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <span>
#include <string_view>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_home";

/* ---- Scenes and commands ---- */

enum : uint8_t {
    HOME_SCENE_ROOM = 0, /* root scene; state: RoomState */
    HOME_SCENE_HELP,     /* popup over the room; state = copy of the room state */
    HOME_SCENE_COUNT,
};

/* State of the room, and of the help popup over it. WARN: stored in RTC memory; selected stays byte 0. */
struct RoomState {
    uint8_t selected; /* selected item */
};

constexpr auto COMMAND_HELP = static_cast<ink_keymap_command_t>(INK_KEYMAP_COMMAND_APP_BASE);

/* A PRESS previous, B PRESS next, B HOLD select, A HOLD back (closes help; ignored at the root of Home), A+B PRESS help.
 * REVIEW(app_home): A+B PRESS for help is meant for every app; system does not reserve it yet. */
constexpr ink_keymap_table_t s_app_table = {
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

/* ---- Items: the mascots of the room, then every app that has no mascot ---- */

enum : uint8_t {
    MASCOT_FLASHCARD = 0,
    MASCOT_SETTINGS,
    MASCOT_SLEEP,
    MASCOT_COUNT,
};

/* Name of the app a mascot opens; the sleep mascot opens no app. */
constexpr std::array<const char *, MASCOT_COUNT> s_mascot_names{
    "Flashcard", /* MASCOT_FLASHCARD */
    "Settings",  /* MASCOT_SETTINGS */
    "Ngủ",       /* MASCOT_SLEEP */
};

/* Index of the app named `name` in the app list, 0 (Home) when it is not built into the firmware. */
uint8_t app_index_of(std::string_view name) {
    for (uint8_t i = 1; i < system::app_count(); i++) {
        if (std::string_view{system::app_at(i)->name()} == name) { return i; }
    }
    return 0;
}

bool app_has_mascot(uint8_t app_index) {
    const std::string_view name{system::app_at(app_index)->name()};
    for (const char *mascot : s_mascot_names) {
        if (name == mascot) { return true; }
    }
    return false;
}

uint8_t item_count() {
    uint8_t count = MASCOT_COUNT;
    for (uint8_t i = 1; i < system::app_count(); i++) {
        if (!app_has_mascot(i)) { count++; }
    }
    return count;
}

/* App opened by `item`, 0 = none (sleep, or an app that is not built into the firmware). */
uint8_t item_app(uint8_t item) {
    if (item == MASCOT_SLEEP) { return 0; }
    if (item < MASCOT_COUNT) { return app_index_of(s_mascot_names[item]); }
    uint8_t position = MASCOT_COUNT;
    for (uint8_t i = 1; i < system::app_count(); i++) {
        if (app_has_mascot(i)) { continue; }
        if (position++ == item) { return i; }
    }
    return 0;
}

const char *item_name(uint8_t item) {
    return item < MASCOT_COUNT ? s_mascot_names[item] : system::app_at(item_app(item))->name();
}

const char *item_status(uint8_t item) {
    if (item == MASCOT_SLEEP) { return "Tắt màn, giữ chỗ đang xem"; }
    if (item == MASCOT_FLASHCARD) {
        const uint16_t due = system::services().study.total_due_count();
        if (due == 0) { return "Đã ôn hết thẻ"; }
        static char s_due_text[40];
        std::snprintf(s_due_text, sizeof(s_due_text), "Còn %u thẻ cần ôn", static_cast<unsigned>(due));
        return s_due_text;
    }
    return item_app(item) != 0 ? "Sẵn sàng" : "Chưa có app này";
}

/* ---- Labels from the keymap table ---- */

const char *label_of(ink_keymap_command_t command) {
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

/* Short text of the gestures the Home table uses.
 * EXTEND(app_home): add the other gestures when a user can remap the table in Settings. */
const char *gesture_label(const ink_gesture_t &gesture) {
    if (gesture.button == INK_GESTURE_BUTTON_AB) { return "A+B"; }
    const bool is_a = gesture.button == INK_GESTURE_BUTTON_A;
    switch (gesture.type) {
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

/* ---- View data ---- */

/* TODO(app_home): landscape view (home_main_landscape) once system knows the orientation.
 * PERF(app_home): every object of the room is its own bitmap; draw time is not measured. */
home_main_portrait_view_data_t room_view_data(const RoomState &state) {
    const uint8_t                  selected = state.selected;
    home_main_portrait_view_data_t data{};
    data.show_flashcard_idle     = selected != MASCOT_FLASHCARD;
    data.show_flashcard_selected = selected == MASCOT_FLASHCARD;
    data.show_flashcard_marker   = selected == MASCOT_FLASHCARD;
    data.show_settings_idle      = selected != MASCOT_SETTINGS;
    data.show_settings_selected  = selected == MASCOT_SETTINGS;
    data.show_settings_marker    = selected == MASCOT_SETTINGS;
    data.show_sleep_idle         = selected != MASCOT_SLEEP;
    data.show_sleep_selected     = selected == MASCOT_SLEEP;
    data.show_sleep_marker       = selected == MASCOT_SLEEP;
    data.app_name                = item_name(selected);
    data.status                  = item_status(selected);
    data.label_a                 = ""; /* the bar is drawn by system, not by this view */
    data.label_b                 = "";
    data.notice                  = "";
    data.hold_label              = "";
    return data;
}

home_help_portrait_view_data_t help_view_data() {
    home_help_portrait_view_data_t data{};
    data.title = "Trợ giúp";
    for (const ink_keymap_entry_t &entry : std::span{s_app_table.entries, s_app_table.count}) {
        if (data.commands_count >= HOME_HELP_PORTRAIT_VIEW_COMMANDS_MAX - 1) { break; }
        data.commands[data.commands_count++] = {
            .gesture = gesture_label(entry.gesture),
            .command = label_of(entry.command),
        };
    }
    /* HOLD_AB_LONG belongs to system, so it is not in the app table. */
    data.commands[data.commands_count++] = {.gesture = "A+B 30s", .command = "Ngủ"};
    return data;
}

/* ---- App and scenes ---- */

class HomeApp;

/* Root scene: the room. */
class RoomScene final : public SceneOf<RoomState> {
  public:
    constexpr explicit RoomScene(HomeApp &app) noexcept : app_(app) {
    }

  private:
    void enter(RoomState &state, bool restored) noexcept override;
    bool command(RoomState &state, ink_keymap_command_t command) noexcept override;
    void draw(const RoomState &state) const noexcept override;
    void activate(const RoomState &state) const noexcept;

    HomeApp &app_;
};

/* Help popup over the room. */
class HelpScene final : public SceneOf<RoomState> {
  public:
    constexpr explicit HelpScene(HomeApp &app) noexcept : app_(app) {
    }

  private:
    void enter(RoomState &state, bool restored) noexcept override;
    bool command(RoomState &state, ink_keymap_command_t command) noexcept override;
    void draw(const RoomState &state) const noexcept override;

    HomeApp &app_;
};

class HomeApp final : public App {
  public:
    constexpr HomeApp() noexcept : App("Home", s_app_table, true), room_(*this), help_(*this) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override;

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    [[nodiscard]] const char *command_label(ink_keymap_command_t command) const noexcept override {
        return label_of(command);
    }

    /* Draw room, info and bar, and submit them with `intent`. */
    void submit_room(const RoomState &state, ink_display_intent_t intent) noexcept;

    /* Draw the room, then the help popup over it. */
    void submit_help(const RoomState &state) noexcept;

  private:
    /* Draw room, info and bar into the canvas bound to the frame. */
    void draw_room_layers(const home_main_portrait_view_data_t &data) noexcept;

    ink_ui_canvas_t                            canvas_{}; /* WARN: must not move after start(); the app is static */
    RoomScene                                  room_;
    HelpScene                                  help_;
    std::array<Scene *const, HOME_SCENE_COUNT> scenes_{&room_, &help_}; /* indexed by HOME_SCENE_* */
};

/* ---- HomeApp ---- */

/* Create the canvas the scenes draw with; runs on the main task, after the display started. */
esp_err_t HomeApp::start(std::span<const uint8_t> snapshot) noexcept {
    (void)snapshot; /* no app-level state */
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (Canvas(canvas_).init(info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }
    return ESP_OK;
}

void HomeApp::draw_room_layers(const home_main_portrait_view_data_t &data) noexcept {
    home_main_portrait_view_draw_room(&canvas_, &data);
    home_main_portrait_view_draw_info(&canvas_, &data);
    system::draw_bar(canvas_);
}

void HomeApp::submit_room(const RoomState &state, ink_display_intent_t intent) noexcept {
    const home_main_portrait_view_data_t data = room_view_data(state);
    draw_frame(canvas_, TAG, intent, 0, [&] { draw_room_layers(data); });
}

/* After wake the frame holds the background frame, so the room is drawn first. */
void HomeApp::submit_help(const RoomState &state) noexcept {
    const home_main_portrait_view_data_t room_data = room_view_data(state);
    const home_help_portrait_view_data_t help_data = help_view_data();
    draw_frame(canvas_, TAG, INK_DISPLAY_INTENT_UI, INK_DISPLAY_FLAG_REDRAW_WINDOW, [&] {
        draw_room_layers(room_data);
        home_help_portrait_view_draw_help(&canvas_, &help_data);
    });
}

/* ---- RoomScene ---- */

/* A fresh open starts from zeros. A restored selection is checked: the app list may be shorter after a firmware update. */
void RoomScene::enter(RoomState &state, bool restored) noexcept {
    (void)restored;
    if (state.selected >= item_count()) { state.selected = MASCOT_FLASHCARD; }
}

/* Whole screen: intent PAGE, because the scene just opened or came back (help closed). */
void RoomScene::draw(const RoomState &state) const noexcept {
    app_.submit_room(state, INK_DISPLAY_INTENT_PAGE);
}

void RoomScene::activate(const RoomState &state) const noexcept {
    if (state.selected == MASCOT_SLEEP) {
        system::sleep();
        return;
    }
    const uint8_t app = item_app(state.selected);
    if (app != 0) {
        ESP_ERROR_CHECK_WITHOUT_ABORT(system::open_app(app));
        return;
    }
    system::notice("Chưa có app");
}

/* NEXT and PREV move the selection, wrapping at both ends: intent TEXT, because the info text changes. */
bool RoomScene::command(RoomState &state, ink_keymap_command_t command) noexcept {
    const uint8_t count = item_count();
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            state.selected = static_cast<uint8_t>((state.selected + 1) % count);
            app_.submit_room(state, INK_DISPLAY_INTENT_TEXT);
            return true;
        case INK_KEYMAP_COMMAND_PREV:
            state.selected = static_cast<uint8_t>((state.selected + count - 1) % count);
            app_.submit_room(state, INK_DISPLAY_INTENT_TEXT);
            return true;
        case INK_KEYMAP_COMMAND_SELECT:
            activate(state);
            return true;
        case COMMAND_HELP:
            ESP_ERROR_CHECK_WITHOUT_ABORT(system::push_scene(HOME_SCENE_HELP, state));
            return true;
        default:
            return false; /* BACK at the root of Home is ignored by system */
    }
}

/* ---- HelpScene ---- */

void HelpScene::enter(RoomState &state, bool restored) noexcept {
    (void)restored;
    if (state.selected >= item_count()) { state.selected = MASCOT_FLASHCARD; }
}

void HelpScene::draw(const RoomState &state) const noexcept {
    app_.submit_help(state);
}

/* A+B closes the popup; BACK is left to system, which pops the scene. */
bool HelpScene::command(RoomState &state, ink_keymap_command_t command) noexcept {
    (void)state;
    if (command == COMMAND_HELP) { ESP_ERROR_CHECK_WITHOUT_ABORT(system::pop_scene()); }
    return command != INK_KEYMAP_COMMAND_BACK;
}

constinit HomeApp s_home;

} // namespace

App &app_home() noexcept {
    return s_home;
}

} // namespace ink
