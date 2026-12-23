/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Parts of the Flashcard app shared by its two source files:
 *   ink_app_flashcard.cpp       the app, deck list, deck overview, summary
 *   ink_app_flashcard_card.cpp  the card scene: question, answer pages, rating
 */
#include "ink_study.hpp"
#include "ink_system_app.hpp"
#include "ink_system_text.hpp"

#include <array>
#include <cstdint>

namespace ink::flashcard {

inline constexpr const char *TAG = "ink_app_flashcard";

enum : uint8_t {
    SCENE_DECKS = 0, /* root scene; state: DecksState */
    SCENE_DECK,      /* what is due in one deck; state: DeckState */
    SCENE_CARD,      /* one card at a time until none is due; state: CardState */
    SCENE_SUMMARY,   /* result of the run; state: SummaryState */
    SCENE_COUNT,
};

/* WARN: every state is stored in RTC memory: plain numbers, at most kSceneStateBytes. A change needs a new app slot
 * version (ink_system_sleep.cpp). */

struct DecksState {
    uint8_t focus; /* deck in focus */
};

struct DeckState {
    uint8_t deck; /* index of the deck */
};

struct CardState {
    uint8_t page;          /* 0 = question side, 1.. = pages of the answer */
    uint8_t failed_rating; /* rating that could not be stored (FsrsRating); 0 = none */
};

struct SummaryState {
    uint8_t unused;
};

/* One run through the due cards of a deck, from the deck overview to the summary. Kept across sleep (App::save()). */
struct Run {
    std::array<uint16_t, 4> ratings; /* given so far, index = FsrsRating - 1 */
    uint16_t                done;    /* cards that left the queue */
    uint16_t                reserved;
    uint32_t                started_s; /* time of the first card, Unix seconds */
};

/* ---- Shared by the scenes; main task only ---- */

extern Run s_run;

/* Strings of the frame being drawn: the texts of one card and a few short lines. */
extern TextPool<1024> s_text;

inline StudySession &study() noexcept {
    return system::services().study;
}

/* Name of a deck, in s_text. */
[[nodiscard]] const char *deck_name(const DeckRecord *deck) noexcept;

/* Full-screen message with one thing to do. */
void draw_message(ink_display_intent_t intent, const char *header, const ink_kit_message_t &message) noexcept;

/* ---- Card scene ---- */

/* Gestures of the card scene (ink_app_flashcard_card.cpp). */
extern const ink_keymap_table_t kCardTable;

class CardScene final : public SceneOf<CardState> {
  public:
    constexpr CardScene() noexcept : SceneOf(&kCardTable) {
    }

  private:
    void                      enter(CardState &state, bool restored) noexcept override;
    [[nodiscard]] bool        command(CardState &state, ink_keymap_command_t command) noexcept override;
    void                      draw(const CardState &state) const noexcept override;
    [[nodiscard]] const char *label(const CardState &state, ink_keymap_command_t command) const noexcept override;

    void submit(const CardState &state, ink_display_intent_t intent) const noexcept;
    void rate(CardState &state, FsrsRating rating) noexcept;
    void rate_with(CardState &state, ink_keymap_command_t command) noexcept;
    void turn_page(CardState &state, int step) noexcept;
};

} // namespace ink::flashcard
