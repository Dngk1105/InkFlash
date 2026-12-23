/* Design: docs/design/app-framework.md */
#include "ink_app_flashcard_internal.hpp"

#include "esp_attr.h"
#include "esp_log.h"
#include "ink_kit.h"
#include "ink_settings.hpp"
#include "ink_system_frame.hpp"
#include "views/flashcard_concept_view.gen.h"
#include "views/flashcard_word_view.gen.h"

#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <string_view>
#include <utility>

namespace ink::flashcard {
namespace {

/* ---- Commands ---- */
/* The buttons stand for places on the screen here (the four ratings, the hint to turn the card), so they keep their gesture
 * whatever the user picked for the shared commands. */

constexpr ink_keymap_command_t kPressA = app_command(0);
constexpr ink_keymap_command_t kPressB = app_command(1);
constexpr ink_keymap_command_t kShortA = app_command(2);
constexpr ink_keymap_command_t kShortB = app_command(3);

constexpr ink_keymap_entry_t entry(ink_gesture_button_t button, ink_gesture_type_t type, ink_keymap_command_t command) noexcept {
    return {
        .gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, button, type},
          .command = command
    };
}

} // namespace

constinit const ink_keymap_table_t kCardTable = {
    .count = 5,
    .entries =
        {
                  entry(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, kPressA),
                  entry(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS, kPressB),
                  entry(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT, kShortA),
                  entry(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_SHORT, kShortB),
                  entry(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD, INK_KEYMAP_COMMAND_BACK),
                  },
};

namespace {

struct RatingKey {
    ink_keymap_command_t command;
    FsrsRating           rating;
    const char          *label;
    ink_kit_gesture_t    glyph;
};

constexpr std::array<RatingKey, 4> kRatingKeys{
    {
     {kPressA, FsrsRating::Again, "Lại", INK_KIT_GESTURE_PRESS_A},
     {kPressB, FsrsRating::Good, "Tốt", INK_KIT_GESTURE_PRESS_B},
     {kShortA, FsrsRating::Hard, "Khó", INK_KIT_GESTURE_HOLD_SHORT_A},
     {kShortB, FsrsRating::Easy, "Dễ", INK_KIT_GESTURE_HOLD_SHORT_B},
     }
};

/* ---- What the card scene shows ---- */

enum class Side : uint8_t {
    Failed, /* the rating could not be stored */
    Question,
    Answer,     /* more pages follow */
    LastAnswer, /* with the ratings */
};

flashcard_word_view_data_t    s_word;
flashcard_concept_view_data_t s_concept;

/* Layouts differ by orientation; both views leave the same room for the text of a card. */
struct CardSizes {
    int16_t       title_width;
    ink_ui_size_t page; /* box of one answer page */
};

CardSizes card_sizes() noexcept {
    static_assert(FLASHCARD_WORD_VIEW_HEAD_PORTRAIT_WIDTH == FLASHCARD_CONCEPT_VIEW_TERM_PORTRAIT_WIDTH);
    static_assert(FLASHCARD_WORD_VIEW_HEAD_LANDSCAPE_WIDTH == FLASHCARD_CONCEPT_VIEW_TERM_LANDSCAPE_WIDTH);
    if (system::services().settings.get().landscape) {
        return {
            .title_width = FLASHCARD_CONCEPT_VIEW_TERM_LANDSCAPE_WIDTH,
            .page        = {FLASHCARD_CONCEPT_VIEW_BODY_LANDSCAPE_WIDTH, FLASHCARD_CONCEPT_VIEW_BODY_LANDSCAPE_HEIGHT}
        };
    }
    return {
        .title_width = FLASHCARD_CONCEPT_VIEW_TERM_PORTRAIT_WIDTH,
        .page        = {FLASHCARD_CONCEPT_VIEW_BODY_PORTRAIT_WIDTH, FLASHCARD_CONCEPT_VIEW_BODY_PORTRAIT_HEIGHT}
    };
}

ink_kit_card_text_size_t text_size() noexcept {
    static_assert(std::to_underlying(CardSize::Small) == std::to_underlying(INK_KIT_CARD_TEXT_SIZE_SMALL)
                  && std::to_underlying(CardSize::Large) == std::to_underlying(INK_KIT_CARD_TEXT_SIZE_LARGE)
                  && std::to_underlying(CardSize::Large) == std::to_underlying(INK_KIT_CARD_ANSWER_SIZE_LARGE));
    return static_cast<ink_kit_card_text_size_t>(system::services().settings.get().card_size);
}

/* The answer of a word is one page; every other answer is paged text. */
uint8_t page_count(const StudyCard &card) noexcept {
    if (card.record.kind == CardKind::Word) { return 1; }
    const char *body = s_text.copy(card_text(card.record, CardField::Body));
    return ink_kit_text_page(&system::canvas(), body, text_size(), card_sizes().page, 0, nullptr, 0);
}

Side side_of(const CardState &state, const StudyCard &card) noexcept {
    if (state.failed_rating != 0) { return Side::Failed; }
    if (state.page == 0) { return Side::Question; }
    return state.page < page_count(card) ? Side::Answer : Side::LastAnswer;
}

/* Days, months or years; a card rated Again comes back in this run. */
const char *interval_text(uint16_t days) noexcept {
    constexpr uint16_t kDaysPerMonth = 30;
    constexpr uint16_t kDaysPerYear  = 365;
    const auto         value         = static_cast<unsigned>(days);
    if (days == 0) { return "ngay"; }
    if (days < 2 * kDaysPerMonth) { return s_text.print("%u ngày", value); }
    if (days < kDaysPerYear) { return s_text.print("%u tháng", value / kDaysPerMonth); }
    return s_text.print("%u năm", value / kDaysPerYear);
}

ink_kit_rating_grid_t rating_grid() noexcept {
    std::array<ink_kit_rating_cell_t, kRatingKeys.size()> cells{};
    for (size_t i = 0; i < cells.size(); i++) {
        cells[i] = {.label    = kRatingKeys[i].label,
                    .interval = interval_text(study().preview_days(kRatingKeys[i].rating)),
                    .gesture  = kRatingKeys[i].glyph};
    }
    return {.again = cells[0], .good = cells[1], .hard = cells[2], .easy = cells[3]};
}

ink_kit_header_t card_header() noexcept {
    const DeckRecord *deck = nullptr;
    for (size_t i = 0; i < study().deck_count(); i++) {
        if (study().deck_at(i)->deck_id == study().selected_deck_id()) { deck = study().deck_at(i); }
    }
    const auto done = static_cast<unsigned>(s_run.done);
    return {
        .title = deck_name(deck),
        .side  = s_text.print("%u / %u", done + 1, done + study().due_count()),
        .tone  = INK_KIT_HEADER_TONE_PLAIN,
    };
}

/* The term as it is drawn: "acknowledge-\nment" when it needs two lines. */
ink_kit_word_title_t card_title(const CardRecord &card) noexcept {
    std::array<char, 96>           shown{};
    const char                    *term = s_text.copy(card_text(card, CardField::Term));
    const ink_kit_word_title_fit_t fit = ink_kit_word_layout(&system::canvas(), term, card_sizes().title_width, shown.data(), shown.size());
    return {.word = s_text.copy(shown.data()), .fit = fit};
}

void draw_word(const CardRecord &card, Side side, ink_display_intent_t intent) noexcept {
    const ink_kit_word_title_t title = card_title(card);
    s_word                           = {};
    s_word.header                    = card_header();
    s_word.head                      = {
                             .word = title.word, .ipa = s_text.copy(card_text(card, CardField::Detail)), .fit = static_cast<ink_kit_word_head_fit_t>(title.fit)};
    if (side == Side::Question) {
        s_word.show_hint = true;
        s_word.hint      = {.label = "Lật thẻ", .gesture = INK_KIT_GESTURE_PRESS_B};
    } else {
        s_word.show_answer = true;
        s_word.answer      = {
                 .meaning = s_text.copy(card_text(card, CardField::Body)),
                 .example = s_text.copy(card_text(card, CardField::Example)),
                 .note    = s_text.copy(card_text(card, CardField::Note)),
                 .size    = static_cast<ink_kit_card_answer_size_t>(text_size()),
        };
        s_word.show_rating = true;
        s_word.rating      = rating_grid();
    }
    draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { flashcard_word_view_draw(canvas, rect, &s_word); });
}

/* A concept may bring a shorter question for the landscape layout, which has one line for it. */
std::string_view question_of(const CardRecord &card) noexcept {
    const std::string_view short_question = card_text(card, CardField::Example);
    const bool             use_short      = system::services().settings.get().landscape && !short_question.empty();
    return use_short ? short_question : card_text(card, CardField::Detail);
}

void draw_concept(const CardRecord &card, Side side, uint8_t page, ink_display_intent_t intent) noexcept {
    s_concept          = {};
    s_concept.header   = card_header();
    s_concept.term     = card_title(card);
    s_concept.question = s_text.copy(question_of(card));
    if (side == Side::Question) {
        s_concept.show_hint = true;
        s_concept.hint      = {.label = "Xem đáp án", .gesture = INK_KIT_GESTURE_PRESS_B};
    } else {
        EXT_RAM_BSS_ATTR static char s_page[kCardTextMaxBytes + 1];
        const char                  *body = s_text.copy(card_text(card, CardField::Body));
        const uint8_t pages   = ink_kit_text_page(&system::canvas(), body, text_size(), card_sizes().page, static_cast<uint8_t>(page - 1),
                                                  s_page, sizeof(s_page));
        s_concept.show_body   = true;
        s_concept.body        = {.text = s_page, .size = text_size()};
        s_concept.show_page   = pages > 1;
        s_concept.page        = {.pages = pages, .current = page};
        s_concept.show_next   = side == Side::Answer;
        s_concept.next        = {.label = "Trang sau", .gesture = INK_KIT_GESTURE_PRESS_B};
        s_concept.show_rating = side == Side::LastAnswer;
        if (s_concept.show_rating) { s_concept.rating = rating_grid(); }
    }
    draw_screen(TAG, intent, [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { flashcard_concept_view_draw(canvas, rect, &s_concept); });
}

} // namespace

/* ---- Scene ---- */

void CardScene::enter(CardState &state, bool restored) noexcept {
    if (!restored) { state = {}; }
}

void CardScene::submit(const CardState &state, ink_display_intent_t intent) const noexcept {
    s_text.clear();
    const StudyCard *card = study().current_card();
    if (card == nullptr) { return; } /* only between the last rating and the summary */
    const Side side = side_of(state, *card);
    s_text.clear();
    if (side == Side::Failed) {
        draw_message(intent, card_header().title,
                     {
                         .title = "Chưa lưu được",
                         .body  = "Thẻ vừa chấm chưa ghi vào máy. Kiểm tra bộ nhớ.",
                         .hint  = {.label = "Thử lại", .gesture = INK_KIT_GESTURE_PRESS_B}
        });
    } else if (card->record.kind == CardKind::Word) {
        draw_word(card->record, side, intent);
    } else {
        draw_concept(card->record, side, state.page, intent);
    }
}

/* After wake or a new text size there may be fewer pages than before: page_count() then makes this the last page. */
void CardScene::draw(const CardState &state) const noexcept {
    submit(state, INK_DISPLAY_INTENT_PAGE);
}

void CardScene::turn_page(CardState &state, int step) noexcept {
    state.page = static_cast<uint8_t>(state.page + step);
    submit(state, INK_DISPLAY_INTENT_TEXT);
}

/* The rating is in flash before the next card is drawn (docs/design/data-and-sync.md). */
void CardScene::rate(CardState &state, FsrsRating rating) noexcept {
    if (!study().rate(rating)) {
        state.failed_rating = std::to_underlying(rating);
        submit(state, INK_DISPLAY_INTENT_PAGE);
        return;
    }
    s_run.ratings[std::to_underlying(rating) - 1]++;
    if (rating != FsrsRating::Again) { s_run.done++; }
    if (study().due_count() == 0) {
        ESP_ERROR_CHECK_WITHOUT_ABORT(system::replace_scene(SCENE_SUMMARY));
        return;
    }
    state = {};
    submit(state, INK_DISPLAY_INTENT_TEXT);
}

/* Rate with the key pressed; the four keys are all this side uses. */
void CardScene::rate_with(CardState &state, ink_keymap_command_t command) noexcept {
    const auto *const key = std::ranges::find(kRatingKeys, command, &RatingKey::command);
    if (key != kRatingKeys.end()) { rate(state, key->rating); }
}

bool CardScene::command(CardState &state, ink_keymap_command_t command) noexcept {
    s_text.clear();
    const StudyCard *card = study().current_card();
    if (command < INK_KEYMAP_COMMAND_APP_BASE || card == nullptr) { return command != INK_KEYMAP_COMMAND_BACK; }
    const Side side = side_of(state, *card);
    if (side == Side::LastAnswer) {
        rate_with(state, command);
    } else if (side == Side::Failed) {
        if (command == kPressB) { rate(state, static_cast<FsrsRating>(std::exchange(state.failed_rating, uint8_t{0}))); }
    } else if (command == kPressB) {
        turn_page(state, 1);
    } else if (command == kPressA && state.page > 1) {
        turn_page(state, -1);
    }
    return true;
}

const char *CardScene::label(const CardState &state, ink_keymap_command_t command) const noexcept {
    const StudyCard *card = study().current_card();
    if (command == INK_KEYMAP_COMMAND_BACK) { return "Thoát"; }
    if (card == nullptr) { return ""; }
    s_text.clear();
    const Side side = side_of(state, *card);
    if (side == Side::LastAnswer) {
        const auto *const key = std::ranges::find(kRatingKeys, command, &RatingKey::command);
        return key != kRatingKeys.end() ? key->label : "";
    }
    if (command == kPressA) { return state.page > 1 ? "Trang trước" : ""; }
    if (command != kPressB) { return ""; }
    if (side == Side::Failed) { return "Thử lại"; }
    if (side == Side::Answer) { return "Trang sau"; }
    return card->record.kind == CardKind::Word ? "Lật thẻ" : "Xem đáp án";
}

} // namespace ink::flashcard
