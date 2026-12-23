/* Design: docs/design/app-framework.md */
#include "ink_app_home.hpp"

#include "esp_log.h"
#include "ink_kit.h"
#include "ink_settings.hpp"
#include "ink_study.hpp"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"
#include "views/home_main_view.gen.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <span>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_home";

enum : uint8_t {
    SCENE_MAIN = 0, /* root scene; state: MenuState */
    SCENE_COUNT,
};

/* WARN: stored in RTC memory; focus stays byte 0. */
struct MenuState {
    uint8_t focus; /* item in focus */
};

/* ---- Items: every app but Home, in the order of main.cpp, then Sleep ---- */

uint8_t item_count() noexcept {
    return system::app_count();
}

bool is_sleep(uint8_t item) noexcept {
    return item + 1 == item_count();
}

/* App opened by an item that is not Sleep. */
uint8_t app_of(uint8_t item) noexcept {
    return static_cast<uint8_t>(item + 1);
}

/* The slot shows what the panel will show while the machine sleeps. */
void fill_sleep_slot(HomeSlot &slot) noexcept {
    const StudySession &study    = system::services().study;
    const auto          tomorrow = static_cast<unsigned>(study.tomorrow_count());
    const auto          minutes  = static_cast<unsigned>(system::services().settings.get().sleep_minutes);
    const char         *last     = slot.text.print("Tự ngủ sau %u phút", minutes);
    if (const StudyCard *card = study.hard_card()) {
        std::array<char, 48> word{};
        (void)ink_kit_word_layout(&system::canvas(), slot.text.copy(card_text(card->record, CardField::Term)), INT16_MAX, word.data(),
                                  word.size());
        slot.word = {
            .title    = "Thẻ hiện khi ngủ",
            .word     = slot.text.copy(word.data()),
            .ipa      = slot.text.copy(card_text(card->record, CardField::Detail)),
            .meaning  = slot.text.copy(card_text(card->record, CardField::Body)),
            .tomorrow = slot.text.print("Ngày mai: %u thẻ", tomorrow),
            .last     = last,
        };
        return;
    }
    slot.word = {
        .title    = "Khi ngủ, màn hiện",
        .word     = "Ngày mai",
        .ipa      = "",
        .meaning  = slot.text.print("%u thẻ đến hạn", tomorrow),
        .tomorrow = "",
        .last     = last,
    };
}

/* ---- App and scene ---- */

class MainScene final : public SceneOf<MenuState> {
  public:
    constexpr MainScene() noexcept = default;

  private:
    void enter(MenuState &state, bool restored) noexcept override;
    bool command(MenuState &state, ink_keymap_command_t command) noexcept override;
    void draw(const MenuState &state) const noexcept override;

    /* Home has nothing to go back to. */
    [[nodiscard]] const char *label(const MenuState &state, ink_keymap_command_t command) const noexcept override {
        (void)state;
        return command == INK_KEYMAP_COMMAND_BACK ? "" : nullptr;
    }

    [[nodiscard]] const char *hint(const MenuState &state) const noexcept override {
        (void)state;
        return "Chọn";
    }

    void submit(const MenuState &state, ink_display_intent_t intent) const noexcept;
};

class HomeApp final : public App {
  public:
    constexpr HomeApp() noexcept : App("Home", nullptr) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override {
        (void)snapshot;
        return ESP_OK;
    }

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

  private:
    MainScene                             main_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&main_};
};

/* Too large for the stack, and a const draw() cannot keep them as fields. Main task only. */
HomeSlot              s_slot;
home_main_view_data_t s_data;
uint8_t               s_last_focus = 0; /* lost in deep sleep; the scene state is not */

/* ---- MainScene ---- */

void MainScene::enter(MenuState &state, bool restored) noexcept {
    if (!restored) { state.focus = s_last_focus; } /* back from an app: that app keeps the focus */
    state.focus = std::min<uint8_t>(state.focus, static_cast<uint8_t>(item_count() - 1));
}

void MainScene::submit(const MenuState &state, ink_display_intent_t intent) const noexcept {
    s_slot = {};
    s_data = {};
    if (is_sleep(state.focus)) {
        fill_sleep_slot(s_slot);
    } else {
        system::app_at(app_of(state.focus))->fill_home_slot(s_slot);
    }
    s_data.show_count   = s_slot.count.has_value();
    s_data.show_message = s_slot.message.has_value();
    s_data.show_word    = s_slot.word.has_value();
    s_data.count        = s_slot.count.value_or(ink_kit_home_slot_count_t{});
    s_data.message      = s_slot.message.value_or(ink_kit_home_slot_message_t{});
    s_data.word         = s_slot.word.value_or(ink_kit_home_slot_word_t{});

    /* More items than rows: show the page the focus is on. */
    const uint8_t first = static_cast<uint8_t>(state.focus / HOME_MAIN_VIEW_APPS_MAX * HOME_MAIN_VIEW_APPS_MAX);
    s_data.apps_count   = static_cast<uint8_t>(std::min<int>(item_count() - first, HOME_MAIN_VIEW_APPS_MAX));
    for (uint8_t i = 0; i < s_data.apps_count; i++) {
        const uint8_t item = static_cast<uint8_t>(first + i);
        const App    *app  = is_sleep(item) ? nullptr : system::app_at(app_of(item));
        s_data.apps[i]     = {
                .label = app != nullptr ? app->name() : "Ngủ",
                .icon  = app != nullptr ? app->icon() : &ink_kit_icon_sleep_15,
                .state = item == state.focus ? INK_KIT_MENU_ROW_STATE_FOCUS : INK_KIT_MENU_ROW_STATE_IDLE,
        };
    }
    draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { home_main_view_draw(canvas, rect, &s_data); });
}

void MainScene::draw(const MenuState &state) const noexcept {
    submit(state, INK_DISPLAY_INTENT_PAGE);
}

bool MainScene::command(MenuState &state, ink_keymap_command_t command) noexcept {
    const uint8_t count = item_count();
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            state.focus = static_cast<uint8_t>((state.focus + 1) % count);
            break;
        case INK_KEYMAP_COMMAND_PREV:
            state.focus = static_cast<uint8_t>((state.focus + count - 1) % count);
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            if (is_sleep(state.focus)) {
                system::sleep();
            } else if (system::open_app(app_of(state.focus)) != ESP_OK) {
                ESP_LOGE(TAG, "open app %u", static_cast<unsigned>(app_of(state.focus)));
            }
            return true;
        default:
            return false;
    }
    s_last_focus = state.focus;
    submit(state, INK_DISPLAY_INTENT_TEXT); /* the slot shows new text for every item */
    return true;
}

constinit HomeApp s_app;

} // namespace

App &app_home() noexcept {
    return s_app;
}

} // namespace ink
