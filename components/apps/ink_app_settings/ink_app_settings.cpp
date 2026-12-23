/* Design: docs/design/app-framework.md */
#include "ink_app_settings.hpp"

#include "esp_log.h"
#include "ink_app_settings_internal.hpp"
#include "ink_kit.h"
#include "ink_kit_list_view.gen.h"
#include "ink_system_frame.hpp"
#include "views/settings_gestures_view.gen.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace ink::settings_app {

TextPool<256> s_text;

namespace {

/* ---- Options ---- */

enum class Glyphs : uint8_t { /* place of the glyphs A and B while editing: left of the widest value */
    Short,
    Long,
};

/* One row whose value is picked from a list. `index` reads the current choice, `set` writes one. */
struct Option {
    const char                  *label;
    std::span<const char *const> values;
    Glyphs                       glyphs;
    uint8_t (*index)(const Settings &settings) noexcept;
    void (*set)(Settings &settings, uint8_t index) noexcept;
};

template <class Values, class Value> uint8_t index_of(const Values &values, Value value) noexcept {
    return static_cast<uint8_t>(std::ranges::find(values, value) - values.begin());
}

constexpr std::array<const char *, 2>                          kOrientationTexts{"Dọc", "Ngang"};
constexpr std::array<const char *, 2>                          kBarTexts{"Hiện", "Ẩn"};
constexpr std::array<const char *, 2>                          kSwitchTexts{"Tắt", "Bật"};
constexpr std::array<const char *, 3>                          kCardSizeTexts{"Nhỏ", "Vừa", "Lớn"};
constexpr std::array<const char *, kSleepMinuteOptions.size()> kSleepTexts{"1 phút", "2 phút", "5 phút", "10 phút", "15 phút", "30 phút"};
constexpr std::array<const char *, kHoldShortOptionsMs.size()> kHoldTexts{"0,4 s", "0,6 s", "0,8 s"};

constexpr std::array<Option, 5> kOptions{
    {
     {"Hướng màn", kOrientationTexts, Glyphs::Long, [](const Settings &s) noexcept { return static_cast<uint8_t>(s.landscape); },
         [](Settings &s, uint8_t i) noexcept { s.landscape = i != 0; }},
     {"Thanh hệ thống", kBarTexts, Glyphs::Short, [](const Settings &s) noexcept { return static_cast<uint8_t>(s.bar_hidden); },
         [](Settings &s, uint8_t i) noexcept { s.bar_hidden = i != 0; }},
     {"Tự ngủ sau", kSleepTexts, Glyphs::Long, [](const Settings &s) noexcept { return index_of(kSleepMinuteOptions, s.sleep_minutes); },
         [](Settings &s, uint8_t i) noexcept { s.sleep_minutes = kSleepMinuteOptions[i]; }},
     {"Cỡ chữ thẻ", kCardSizeTexts, Glyphs::Short, [](const Settings &s) noexcept { return static_cast<uint8_t>(s.card_size); },
         [](Settings &s, uint8_t i) noexcept { s.card_size = static_cast<CardSize>(i); }},
     {"Tốc độ giữ", kHoldTexts, Glyphs::Short, [](const Settings &s) noexcept { return index_of(kHoldShortOptionsMs, s.hold_short_ms); },
         [](Settings &s, uint8_t i) noexcept { s.hold_short_ms = kHoldShortOptionsMs[i]; }},
     }
};

constexpr Option kPressGlyphOption{"Hiện khi bấm", kSwitchTexts, Glyphs::Short,
                                   [](const Settings &s) noexcept { return static_cast<uint8_t>(s.press_glyph); },
                                   [](Settings &s, uint8_t i) noexcept { s.press_glyph = i != 0; }};

/* ---- Rows of both menus ---- */

/* Store and use new settings. A value that could not be stored still works until power off; the bar says so. */
void change_settings(const Settings &next) noexcept {
    const bool is_stored = store().save(next);
    system::apply_settings();
    system::notice(is_stored ? "Đã lưu" : "Chưa lưu được");
}

uint8_t rows_per_page() noexcept {
    const ink_ui_rect_t rect = system::content_rect();
    return rect.width > rect.height ? INK_KIT_LIST_VIEW_ROWS_LANDSCAPE : INK_KIT_LIST_VIEW_ROWS_PORTRAIT;
}

/* Part of a menu on the screen: the page the focus is on. */
struct Page {
    uint8_t     first;
    uint8_t     count;
    const char *side; /* "1 / 2"; "" for a single page */
};

Page page_of(const MenuState &state, uint8_t row_count) noexcept {
    const uint8_t per_page = rows_per_page();
    const auto    first    = static_cast<uint8_t>(state.focus / per_page * per_page);
    return {
        .first = first,
        .count = std::min<uint8_t>(per_page, static_cast<uint8_t>(row_count - first)),
        .side  = row_count > per_page ? s_text.print("%d / %d", first / per_page + 1, (row_count + per_page - 1) / per_page) : "",
    };
}

/* A focused row that opens something, or has no value. */
ink_kit_list_row_t plain_row(const char *label, bool has_focus) noexcept {
    return {.label = label, .value = "", .state = has_focus ? INK_KIT_LIST_ROW_STATE_FOCUS : INK_KIT_LIST_ROW_STATE_IDLE, .steps = {}};
}

ink_kit_list_row_t option_row(const Option &option, const MenuState &state, bool has_focus) noexcept {
    const uint8_t      current = option.index(store().get());
    ink_kit_list_row_t row     = plain_row(option.label, has_focus);
    if (!has_focus || state.is_editing == 0) {
        row.value = option.values[current];
        return row;
    }
    row.value = option.values[state.choice];
    row.state = option.glyphs == Glyphs::Long ? INK_KIT_LIST_ROW_STATE_EDIT_LONG : INK_KIT_LIST_ROW_STATE_EDIT_SHORT;
    row.steps = {.steps = static_cast<uint8_t>(option.values.size()), .value = static_cast<uint8_t>(state.choice + 1)};
    return row;
}

/* A menu scene: moving the focus and editing a value work the same in both. */
class MenuScene : public SceneOf<MenuState> {
  protected:
    constexpr MenuScene() noexcept = default;
    ~MenuScene()                   = default;

    [[nodiscard]] virtual uint8_t row_count() const noexcept = 0;

    /* Option of a row; nullptr for a row that opens something. */
    [[nodiscard]] virtual const Option *option_at(uint8_t row) const noexcept = 0;

    /* SELECT on a row without an option. */
    virtual void open_row(MenuState &state) noexcept = 0;

    virtual void submit(const MenuState &state, ink_display_intent_t intent) const noexcept = 0;

  private:
    /* Waiting for a gesture does not survive sleep, and an unconfirmed value is dropped. */
    void enter(MenuState &state, bool restored) noexcept final {
        (void)restored;
        state = {.focus        = std::min<uint8_t>(state.focus, static_cast<uint8_t>(row_count() - 1)),
                 .is_editing   = 0,
                 .choice       = 0,
                 .is_capturing = 0};
    }

    void draw(const MenuState &state) const noexcept final {
        submit(state, INK_DISPLAY_INTENT_PAGE);
    }

    [[nodiscard]] bool command(MenuState &state, ink_keymap_command_t command) noexcept final {
        return state.is_editing != 0 ? edit(state, command) : browse(state, command);
    }

    [[nodiscard]] bool        browse(MenuState &state, ink_keymap_command_t command) noexcept;
    [[nodiscard]] bool        edit(MenuState &state, ink_keymap_command_t command) noexcept;
    void                      confirm(MenuState &state) noexcept;
    [[nodiscard]] const char *label(const MenuState &state, ink_keymap_command_t command) const noexcept final;

    /* The same text while editing: the bar must not redraw while a button is held. */
    [[nodiscard]] const char *hint(const MenuState &state) const noexcept final {
        (void)state;
        return "Chọn";
    }
};

bool MenuScene::browse(MenuState &state, ink_keymap_command_t command) noexcept {
    const uint8_t count = row_count();
    const uint8_t page  = static_cast<uint8_t>(state.focus / rows_per_page());
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            state.focus = static_cast<uint8_t>((state.focus + 1) % count);
            break;
        case INK_KEYMAP_COMMAND_PREV:
            state.focus = static_cast<uint8_t>((state.focus + count - 1) % count);
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            if (const Option *option = option_at(state.focus)) {
                state.is_editing = 1;
                state.choice     = option->index(store().get());
                submit(state, INK_DISPLAY_INTENT_UI);
            } else {
                open_row(state);
            }
            return true;
        default:
            return false;
    }
    submit(state, page == state.focus / rows_per_page() ? INK_DISPLAY_INTENT_UI : INK_DISPLAY_INTENT_TEXT);
    return true;
}

bool MenuScene::edit(MenuState &state, ink_keymap_command_t command) noexcept {
    const auto last = static_cast<uint8_t>(option_at(state.focus)->values.size() - 1);
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            if (state.choice == last) { return true; }
            state.choice++;
            break;
        case INK_KEYMAP_COMMAND_PREV:
            if (state.choice == 0) { return true; }
            state.choice--;
            break;
        case INK_KEYMAP_COMMAND_BACK:
            state.is_editing = 0;
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            confirm(state);
            return true;
        default:
            return false;
    }
    submit(state, INK_DISPLAY_INTENT_UI);
    return true;
}

/* A new orientation or bar moves everything: that is another screen. */
void MenuScene::confirm(MenuState &state) noexcept {
    const Settings before = store().get();
    Settings       next   = before;
    option_at(state.focus)->set(next, state.choice);
    state.is_editing = 0;
    change_settings(next);
    const bool moves_all = next.landscape != before.landscape || next.bar_hidden != before.bar_hidden;
    submit(state, moves_all ? INK_DISPLAY_INTENT_PAGE : INK_DISPLAY_INTENT_UI);
}

const char *MenuScene::label(const MenuState &state, ink_keymap_command_t command) const noexcept {
    if (state.is_editing == 0) { return nullptr; }
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            return "Tăng";
        case INK_KEYMAP_COMMAND_PREV:
            return "Giảm";
        case INK_KEYMAP_COMMAND_SELECT:
            return "Lưu";
        case INK_KEYMAP_COMMAND_BACK:
            return "Huỷ";
        default:
            return nullptr;
    }
}

/* ---- Option list ---- */

enum : uint8_t {
    ROW_GESTURES = kOptions.size(),
    ROW_DEVICE,
    OPTION_ROW_COUNT,
};

ink_kit_list_view_data_t s_list;

class OptionsScene final : public MenuScene {
  private:
    [[nodiscard]] uint8_t row_count() const noexcept override {
        return OPTION_ROW_COUNT;
    }

    [[nodiscard]] const Option *option_at(uint8_t row) const noexcept override {
        return row < kOptions.size() ? &kOptions[row] : nullptr;
    }

    void open_row(MenuState &state) noexcept override {
        ESP_ERROR_CHECK_WITHOUT_ABORT(system::push_scene(state.focus == ROW_GESTURES ? SCENE_GESTURES : SCENE_DEVICE));
    }

    void submit(const MenuState &state, ink_display_intent_t intent) const noexcept override {
        s_text.clear();
        const Page page   = page_of(state, OPTION_ROW_COUNT);
        s_list            = {};
        s_list.header     = {.title = "Cài đặt", .side = page.side, .tone = INK_KIT_HEADER_TONE_STRONG};
        s_list.rows_count = page.count;
        for (uint8_t i = 0; i < page.count; i++) {
            const auto    row    = static_cast<uint8_t>(page.first + i);
            const Option *option = option_at(row);
            s_list.rows[i]       = option != nullptr ? option_row(*option, state, row == state.focus)
                                                     : plain_row(row == ROW_GESTURES ? "Gán gesture" : "Máy", row == state.focus);
        }
        draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { ink_kit_list_view_draw(canvas, rect, &s_list); });
    }
};

/* ---- Gestures of the shared commands ---- */

struct CommandRow {
    const char          *label;
    ink_keymap_command_t command;
};

constexpr std::array<CommandRow, kBindingCount> kCommandRows{
    {
     {"Lùi", INK_KEYMAP_COMMAND_PREV},
     {"Tới", INK_KEYMAP_COMMAND_NEXT},
     {"Quay lại", INK_KEYMAP_COMMAND_BACK},
     {"Chọn", INK_KEYMAP_COMMAND_SELECT},
     {"Trợ giúp", INK_KEYMAP_COMMAND_HELP},
     }
};

enum : uint8_t {
    ROW_PRESS_GLYPH = kCommandRows.size(),
    ROW_DEFAULTS,
    GESTURE_ROW_COUNT,
};

settings_gestures_view_data_t s_gestures;

class GesturesScene final : public MenuScene {
  private:
    [[nodiscard]] uint8_t row_count() const noexcept override {
        return GESTURE_ROW_COUNT;
    }

    [[nodiscard]] const Option *option_at(uint8_t row) const noexcept override {
        return row == ROW_PRESS_GLYPH ? &kPressGlyphOption : nullptr;
    }

    void open_row(MenuState &state) noexcept override;
    void captured(MenuState &state, const ink_gesture_t &gesture) noexcept override;
    void submit(const MenuState &state, ink_display_intent_t intent) const noexcept override;
};

void GesturesScene::open_row(MenuState &state) noexcept {
    if (state.focus == ROW_DEFAULTS) {
        Settings next    = store().get();
        next.bindings    = kDefaultBindings;
        next.press_glyph = Settings{}.press_glyph;
        change_settings(next);
    } else {
        state.is_capturing = 1;
        system::capture_gesture();
    }
    submit(state, INK_DISPLAY_INTENT_UI);
}

/* A gesture another command has: the two commands swap, so none is left without one. */
void GesturesScene::captured(MenuState &state, const ink_gesture_t &gesture) noexcept {
    state.is_capturing = 0;
    Settings next      = store().get();
    if (keymap_rebind(next.bindings, kCommandRows[state.focus].command, gesture)) { change_settings(next); }
    submit(state, INK_DISPLAY_INTENT_UI);
}

void GesturesScene::submit(const MenuState &state, ink_display_intent_t intent) const noexcept {
    s_text.clear();
    const Page page   = page_of(state, GESTURE_ROW_COUNT);
    s_gestures        = {};
    s_gestures.header = {.title = "Gán gesture", .side = page.side, .tone = INK_KIT_HEADER_TONE_STRONG};
    for (uint8_t row = page.first; row < page.first + page.count; row++) {
        const bool has_focus = row == state.focus;
        if (row >= kCommandRows.size()) {
            s_gestures.options[s_gestures.options_count++] =
                row == ROW_PRESS_GLYPH ? option_row(kPressGlyphOption, state, has_focus) : plain_row("Về mặc định", has_focus);
            continue;
        }
        const ink_kit_gesture_row_state_t focus_state =
            state.is_capturing != 0 ? INK_KIT_GESTURE_ROW_STATE_CAPTURE : INK_KIT_GESTURE_ROW_STATE_FOCUS;
        s_gestures.gestures[s_gestures.gestures_count++] = {
            .label   = kCommandRows[row].label,
            .gesture = system::gesture_glyph(kCommandRows[row].command),
            .state   = has_focus ? focus_state : INK_KIT_GESTURE_ROW_STATE_IDLE,
        };
    }
    draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { settings_gestures_view_draw(canvas, rect, &s_gestures); });
}

/* ---- App ---- */

class SettingsApp final : public App {
  public:
    constexpr SettingsApp() noexcept : App("Cài đặt", &ink_kit_icon_settings_15) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override {
        (void)snapshot; /* every choice is in the settings already */
        return ESP_OK;
    }

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    void fill_home_slot(HomeSlot &slot) const noexcept override;

  private:
    OptionsScene                          options_;
    GesturesScene                         gestures_;
    DeviceScene                           device_;
    EraseScene                            erase_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&options_, &gestures_, &device_, &erase_};
};

void SettingsApp::fill_home_slot(HomeSlot &slot) const noexcept {
    const DeviceInfo info    = system::services().device_info();
    const char      *version = slot.text.print("Phiên bản %s", info.version);
    if (info.battery_percent > 100) {
        slot.message = {.title = "Cài đặt", .body = "Hướng màn, cỡ chữ, gesture và dữ liệu trong máy."};
        return;
    }
    slot.count = {
        .title   = "Pin còn",
        .name_1  = "Tự ngủ, phút",
        .num_1   = slot.text.print("%u", static_cast<unsigned>(store().get().sleep_minutes)),
        .name_2  = "Bộ nhớ trống",
        .num_2   = slot.text.print("%u%%", static_cast<unsigned>(info.storage_free_percent)),
        .last    = version,
        .numbers = INK_KIT_HOME_SLOT_COUNT_NUMBERS_WIDE,
        .count   = {.value = slot.text.print("%u", static_cast<unsigned>(info.battery_percent)), .label = "%"},
    };
}

constinit SettingsApp s_app;

} // namespace
} // namespace ink::settings_app

ink::App &ink::app_settings() noexcept {
    return settings_app::s_app;
}
