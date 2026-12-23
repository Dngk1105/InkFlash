/* Design: docs/design/app-framework.md */
#include "ink_app_flashcard.hpp"

#include "esp_attr.h"
#include "esp_log.h"
#include "ink_app_flashcard_internal.hpp"
#include "ink_kit.h"
#include "ink_kit_list_view.gen.h"
#include "ink_kit_message_view.gen.h"
#include "ink_system_frame.hpp"
#include "views/flashcard_deck_view.gen.h"
#include "views/flashcard_summary_view.gen.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>

namespace ink::flashcard {

/* ---- Shared by the scenes ---- */

Run s_run;
/* In PSRAM: only the CPU reads it. Zero bytes are an empty pool, so it needs no constructor at startup. */
EXT_RAM_BSS_ATTR TextPool<1024> s_text;

const char *deck_name(const DeckRecord *deck) noexcept {
    return deck != nullptr ? s_text.copy({deck->name.data(), deck->name_len}) : "Flashcard";
}

void draw_message(ink_display_intent_t intent, const char *header, const ink_kit_message_t &message) noexcept {
    const ink_kit_message_view_data_t data = {
        .header = {.title = header, .side = "", .tone = INK_KIT_HEADER_TONE_PLAIN},
          .message = message
    };
    draw_screen(TAG, intent, [&](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { ink_kit_message_view_draw(canvas, rect, &data); });
}

namespace {

/* When the last cards were studied, in s_text. */
const char *last_day_text() noexcept {
    std::array<char, 48> text{};
    study_day_text(study().last_day(), text);
    return s_text.copy(text.data());
}

/* ---- Deck list ---- */

class DecksScene final : public SceneOf<DecksState> {
  private:
    void               enter(DecksState &state, bool restored) noexcept override;
    [[nodiscard]] bool command(DecksState &state, ink_keymap_command_t command) noexcept override;

    void draw(const DecksState &state) const noexcept override {
        submit(state, INK_DISPLAY_INTENT_PAGE);
    }

    [[nodiscard]] const char *label(const DecksState &state, ink_keymap_command_t command) const noexcept override;

    [[nodiscard]] const char *hint(const DecksState &state) const noexcept override {
        (void)state;
        return study().deck_count() > 0 ? "Mở" : nullptr;
    }

    void submit(const DecksState &state, ink_display_intent_t intent) const noexcept;
};

ink_kit_list_view_data_t s_list;

/* Rows of the list on one page, as drawn in Figma for this orientation. */
uint8_t rows_per_page() noexcept {
    const ink_ui_rect_t rect = system::content_rect();
    return rect.width > rect.height ? INK_KIT_LIST_VIEW_ROWS_LANDSCAPE : INK_KIT_LIST_VIEW_ROWS_PORTRAIT;
}

void DecksScene::enter(DecksState &state, bool restored) noexcept {
    (void)restored;
    if (state.focus >= study().deck_count()) { state.focus = 0; }
}

void DecksScene::submit(const DecksState &state, ink_display_intent_t intent) const noexcept {
    s_text.clear();
    const auto count = static_cast<uint8_t>(study().deck_count());
    if (count == 0) {
        draw_message(intent, "Flashcard",
                     {
                         .title = "Chưa có bộ thẻ",
                         .body  = "Nối máy với máy tính rồi chép bộ thẻ vào.",
                         .hint  = {.label = "Thử lại", .gesture = system::gesture_glyph(INK_KEYMAP_COMMAND_SELECT)}
        });
        return;
    }
    const uint8_t per_page = rows_per_page();
    const auto    first    = static_cast<uint8_t>(state.focus / per_page * per_page);
    s_list                 = {};
    s_list.header          = {.title = "Flashcard", .side = "", .tone = INK_KIT_HEADER_TONE_STRONG};
    if (count > per_page) { s_list.header.side = s_text.print("%d / %d", first / per_page + 1, (count + per_page - 1) / per_page); }
    s_list.rows_count = std::min<uint8_t>(per_page, static_cast<uint8_t>(count - first));
    for (uint8_t i = 0; i < s_list.rows_count; i++) {
        const auto        index = static_cast<uint8_t>(first + i);
        const DeckRecord *deck  = study().deck_at(index);
        s_list.rows[i]          = {
                     .label = deck_name(deck),
                     .value = s_text.print("%u", static_cast<unsigned>(study().due_count_for_deck(deck->deck_id))),
                     .state = index == state.focus ? INK_KIT_LIST_ROW_STATE_FOCUS : INK_KIT_LIST_ROW_STATE_IDLE,
                     .steps = {},
        };
    }
    draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { ink_kit_list_view_draw(canvas, rect, &s_list); });
}

bool DecksScene::command(DecksState &state, ink_keymap_command_t command) noexcept {
    const auto    count = static_cast<uint8_t>(study().deck_count());
    const uint8_t page  = static_cast<uint8_t>(state.focus / rows_per_page());
    if (command == INK_KEYMAP_COMMAND_BACK) { return false; }
    if (count == 0) {
        if (command == INK_KEYMAP_COMMAND_SELECT) {
            study().reload();
            submit(state, INK_DISPLAY_INTENT_PAGE);
        }
        return true;
    }
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            state.focus = static_cast<uint8_t>((state.focus + 1) % count);
            break;
        case INK_KEYMAP_COMMAND_PREV:
            state.focus = static_cast<uint8_t>((state.focus + count - 1) % count);
            break;
        case INK_KEYMAP_COMMAND_SELECT:
            if (study().select_deck(study().deck_at(state.focus)->deck_id)) {
                ESP_ERROR_CHECK_WITHOUT_ABORT(system::push_scene(SCENE_DECK, DeckState{.deck = state.focus}));
            }
            return true;
        default:
            return false;
    }
    submit(state, page == state.focus / rows_per_page() ? INK_DISPLAY_INTENT_UI : INK_DISPLAY_INTENT_TEXT);
    return true;
}

const char *DecksScene::label(const DecksState &state, ink_keymap_command_t command) const noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_BACK) { return nullptr; }
    if (study().deck_count() == 0) { return command == INK_KEYMAP_COMMAND_SELECT ? "Thử lại" : ""; }
    return command == INK_KEYMAP_COMMAND_SELECT ? "Mở" : nullptr;
}

/* ---- One deck ---- */

class DeckScene final : public SceneOf<DeckState> {
  private:
    void enter(DeckState &state, bool restored) noexcept override {
        (void)restored;
        if (state.deck >= study().deck_count()) { state.deck = 0; }
    }

    [[nodiscard]] bool        command(DeckState &state, ink_keymap_command_t command) noexcept override;
    void                      draw(const DeckState &state) const noexcept override;
    [[nodiscard]] const char *label(const DeckState &state, ink_keymap_command_t command) const noexcept override;
};

flashcard_deck_view_data_t s_deck;

void DeckScene::draw(const DeckState &state) const noexcept {
    s_text.clear();
    const DeckRecord *deck = study().deck_at(state.deck);
    const char       *name = deck_name(deck);
    if (study().due_count() == 0) {
        draw_message(INK_DISPLAY_INTENT_PAGE, name,
                     {
                         .title = "Đã ôn hết",
                         .body  = s_text.print("Ngày mai có %u thẻ đến hạn.", static_cast<unsigned>(study().tomorrow_count())),
                         .hint  = {.label = "Quay lại", .gesture = system::gesture_glyph(INK_KEYMAP_COMMAND_BACK)}
        });
        return;
    }
    const DeckCounts counts = study().counts_for_deck(study().selected_deck_id());
    const auto       number = [](uint16_t value) { return s_text.print("%u", static_cast<unsigned>(value)); };
    s_deck                  = {};
    s_deck.header = {.title = name, .side = s_text.print("%u thẻ", static_cast<unsigned>(counts.total)), .tone = INK_KIT_HEADER_TONE_PLAIN};
    s_deck.due    = {.value = number(study().due_count()), .label = "thẻ hôm nay"};
    s_deck.stats[0]    = {.value = number(counts.fresh), .label = "Mới"};
    s_deck.stats[1]    = {.value = number(counts.learning), .label = "Đang học"};
    s_deck.stats[2]    = {.value = number(counts.review), .label = "Đến hạn"};
    s_deck.stats_count = 3;
    s_deck.last        = last_day_text();
    s_deck.hint        = {.label = "Bắt đầu học", .gesture = system::gesture_glyph(INK_KEYMAP_COMMAND_SELECT)};
    draw_screen(TAG, INK_DISPLAY_INTENT_PAGE,
                [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { flashcard_deck_view_draw(canvas, rect, &s_deck); });
}

bool DeckScene::command(DeckState &state, ink_keymap_command_t command) noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_BACK) { return false; }
    if (command == INK_KEYMAP_COMMAND_SELECT && study().due_count() > 0) {
        s_run           = {};
        s_run.started_s = system::services().device_info().now_s;
        ESP_ERROR_CHECK_WITHOUT_ABORT(system::replace_scene(SCENE_CARD));
    }
    return true;
}

const char *DeckScene::label(const DeckState &state, ink_keymap_command_t command) const noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_BACK) { return nullptr; }
    return command == INK_KEYMAP_COMMAND_SELECT && study().due_count() > 0 ? "Bắt đầu học" : "";
}

/* ---- Summary ---- */

class SummaryScene final : public SceneOf<SummaryState> {
  private:
    void enter(SummaryState &state, bool restored) noexcept override {
        (void)state;
        (void)restored;
    }

    [[nodiscard]] bool command(SummaryState &state, ink_keymap_command_t command) noexcept override {
        (void)state;
        return command != INK_KEYMAP_COMMAND_BACK; /* BACK leaves to the deck list */
    }

    void draw(const SummaryState &state) const noexcept override;

    [[nodiscard]] const char *label(const SummaryState &state, ink_keymap_command_t command) const noexcept override {
        (void)state;
        return command == INK_KEYMAP_COMMAND_BACK ? "Về bộ thẻ" : "";
    }
};

flashcard_summary_view_data_t s_summary;

void SummaryScene::draw(const SummaryState &state) const noexcept {
    (void)state;
    s_text.clear();
    constexpr uint32_t                    kSecondsPerMinute = 60;
    constexpr std::array<const char *, 4> kLabels{"Lại", "Khó", "Tốt", "Dễ"}; /* index: FsrsRating - 1 */
    const uint32_t                        now_s   = system::services().device_info().now_s;
    const uint32_t                        seconds = now_s > s_run.started_s ? now_s - s_run.started_s : 0;
    const auto minutes = static_cast<unsigned>(std::max<uint32_t>((seconds + kSecondsPerMinute / 2) / kSecondsPerMinute, 1));

    s_summary        = {};
    s_summary.header = {.title = "Xong phiên", .side = s_text.print("%u phút", minutes), .tone = INK_KIT_HEADER_TONE_STRONG};
    s_summary.total  = {.value = s_text.print("%u", static_cast<unsigned>(s_run.done)), .label = "thẻ"};
    for (size_t i = 0; i < kLabels.size(); i++) {
        s_summary.stats[i] = {.value = s_text.print("%u", static_cast<unsigned>(s_run.ratings[i])), .label = kLabels[i]};
    }
    s_summary.stats_count = kLabels.size();
    s_summary.next        = s_text.print("Ngày mai: %u thẻ", static_cast<unsigned>(study().tomorrow_count()));
    s_summary.hint        = {.label = "Về bộ thẻ", .gesture = system::gesture_glyph(INK_KEYMAP_COMMAND_BACK)};
    draw_screen(TAG, INK_DISPLAY_INTENT_PAGE,
                [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { flashcard_summary_view_draw(canvas, rect, &s_summary); });
}

/* ---- App ---- */

/* App-level state in the RTC slot. WARN: a change needs a new app slot version (ink_system_sleep.cpp). */
struct Snapshot {
    StudySnapshot study;
    Run           run;
};

static_assert(std::is_trivially_copyable_v<Snapshot> && sizeof(Snapshot) == 32);

class FlashcardApp final : public App {
  public:
    constexpr FlashcardApp() noexcept : App("Flashcard", &ink_kit_icon_flashcard_15) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override;
    void      save(std::span<uint8_t> snapshot) const noexcept override;
    void      fill_home_slot(HomeSlot &slot) const noexcept override;

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

  private:
    DecksScene                            decks_;
    DeckScene                             deck_;
    CardScene                             card_;
    SummaryScene                          summary_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&decks_, &deck_, &card_, &summary_};
};

esp_err_t FlashcardApp::start(std::span<const uint8_t> snapshot) noexcept {
    study().reload(); /* cards may have come due since the last time */
    s_run = {};
    if (snapshot.size() < sizeof(Snapshot)) { return ESP_OK; }
    Snapshot saved;
    std::memcpy(&saved, snapshot.data(), sizeof(saved));
    s_run = saved.run;
    if (saved.study.deck_id != 0 && !study().restore_snapshot(saved.study)) {
        ESP_LOGW(TAG, "restore deck %lu failed", static_cast<unsigned long>(saved.study.deck_id));
    }
    return ESP_OK;
}

void FlashcardApp::save(std::span<uint8_t> snapshot) const noexcept {
    if (snapshot.size() < sizeof(Snapshot)) { return; }
    const Snapshot saved = {.study = study().export_snapshot(), .run = s_run};
    std::memcpy(snapshot.data(), &saved, sizeof(saved));
}

/* One line of numbers in the slot of Home. */
struct SlotLine {
    const char *name   = "";
    const char *number = "";
};

const char *slot_number(HomeSlot &slot, uint16_t value) noexcept {
    return slot.text.print("%u", static_cast<unsigned>(value));
}

/* The first two decks with due cards. */
std::array<SlotLine, 2> due_lines(HomeSlot &slot) noexcept {
    std::array<SlotLine, 2> lines{};
    size_t                  used = 0;
    for (size_t i = 0; i < study().deck_count() && used < lines.size(); i++) {
        const DeckRecord *deck = study().deck_at(i);
        const uint16_t    due  = study().due_count_for_deck(deck->deck_id);
        if (due > 0) { lines[used++] = {.name = slot.text.copy({deck->name.data(), deck->name_len}), .number = slot_number(slot, due)}; }
    }
    return lines;
}

/* Result of today, when nothing is left to do. */
std::array<SlotLine, 2> done_lines(HomeSlot &slot) noexcept {
    StudyDay day = study().last_day();
    if (day.days_ago != 0) { day = {}; }
    return {
        {{.name = "Đã ôn hôm nay", .number = slot_number(slot, day.reviewed)},
         {.name = "Nhớ được", .number = slot_number(slot, day.remembered)}}
    };
}

void FlashcardApp::fill_home_slot(HomeSlot &slot) const noexcept {
    if (study().deck_count() == 0) {
        slot.message = {.title = "Chưa có bộ thẻ", .body = "Nối máy với máy tính rồi chép bộ thẻ vào."};
        return;
    }
    const uint16_t                due   = study().total_due_count();
    const std::array<SlotLine, 2> lines = due > 0 ? due_lines(slot) : done_lines(slot);
    std::array<char, 48>          last{};
    study_day_text(study().last_day(), last);
    slot.count = {
        .title   = due > 0 ? "Đến hạn hôm nay" : "Đã ôn hết. Ngày mai có",
        .name_1  = lines[0].name,
        .num_1   = lines[0].number,
        .name_2  = lines[1].name,
        .num_2   = lines[1].number,
        .last    = slot.text.copy(last.data()),
        .numbers = INK_KIT_HOME_SLOT_COUNT_NUMBERS_NARROW,
        .count   = {.value = slot_number(slot, due > 0 ? due : study().tomorrow_count()), .label = "thẻ"},
    };
}

constinit FlashcardApp s_app;

} // namespace
} // namespace ink::flashcard

ink::App &ink::app_flashcard() noexcept {
    return flashcard::s_app;
}
