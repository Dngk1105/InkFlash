/* Design: docs/design/data-and-sync.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. */
#include "ink_study.hpp"
#include "unity.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <string_view>
#include <utility>

namespace {

class MockClock final : public ink::StudyClock {
  public:
    uint32_t now_s   = 1750000000u;
    bool     trusted = true;

    [[nodiscard]] uint32_t now_seconds() const noexcept override {
        return now_s;
    }

    [[nodiscard]] bool time_trusted() const noexcept override {
        return trusted;
    }
};

class MockStorage final : public ink::StudyStorage {
  public:
    std::array<ink::DeckRecord, ink::kStudyMaxDecks>     decks{};
    size_t                                               deck_count = 0u;
    std::array<ink::CardRecord, ink::kStudyMaxCards>     cards{};
    size_t                                               card_count = 0u;
    std::array<ink::ReviewRecord, ink::kStudyMaxReviews> reviews{};
    size_t                                               review_count = 0u;
    bool                                                 allow_append = true;

    [[nodiscard]] size_t load_decks(std::span<ink::DeckRecord> out) noexcept override {
        const size_t n = std::min(deck_count, out.size());
        for (size_t i = 0u; i < n; ++i) { out[i] = decks[i]; }
        return n;
    }

    [[nodiscard]] size_t load_cards(std::span<ink::CardRecord> out) noexcept override {
        const size_t n = std::min(card_count, out.size());
        for (size_t i = 0u; i < n; ++i) { out[i] = cards[i]; }
        return n;
    }

    [[nodiscard]] size_t load_reviews(std::span<ink::ReviewRecord> out) noexcept override {
        const size_t n = std::min(review_count, out.size());
        for (size_t i = 0u; i < n; ++i) { out[i] = reviews[i]; }
        return n;
    }

    [[nodiscard]] bool append_review(const ink::ReviewRecord &review) noexcept override {
        if (!allow_append || review_count >= reviews.size()) { return false; }
        reviews[review_count++] = review;
        return true;
    }
};

ink::DeckRecord make_deck(uint32_t id, std::string_view name) {
    ink::DeckRecord d{};
    d.deck_id  = id;
    d.name_len = static_cast<uint8_t>(std::min(name.size(), ink::kDeckNameMaxBytes));
    std::memcpy(d.name.data(), name.data(), d.name_len);
    return d;
}

ink::CardRecord make_card(uint64_t id, uint32_t deck_id, std::string_view front, std::string_view back, uint8_t flags = 0u) {
    ink::CardRecord c{};
    c.card_id   = id;
    c.deck_id   = deck_id;
    c.flags     = flags;
    c.front_len = static_cast<uint8_t>(std::min(front.size(), ink::kCardFrontMaxBytes));
    c.back_len  = static_cast<uint8_t>(std::min(back.size(), ink::kCardBackMaxBytes));
    std::memcpy(c.front.data(), front.data(), c.front_len);
    std::memcpy(c.back.data(), back.data(), c.back_len);
    return c;
}

/* Static instances avoid large stack frames in Unity test functions. */
MockClock         g_clock{};
MockStorage       g_storage{};
ink::StudySession g_session{g_storage, g_clock, 7u};

void reset_fixture(void) {
    g_clock   = MockClock{};
    g_storage = MockStorage{};
    g_session.reload();
}

} // namespace

void setUp(void) {
    reset_fixture();
}

void tearDown(void) {
}

static void test_empty_storage(void) {
    TEST_ASSERT_EQUAL_UINT32(0u, static_cast<uint32_t>(g_session.deck_count()));
    TEST_ASSERT_NULL(g_session.deck_at(0));
    TEST_ASSERT_EQUAL_UINT32(0u, g_session.selected_deck_id());
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.total_due_count());
    TEST_ASSERT_NULL(g_session.current_card());
    TEST_ASSERT_FALSE(g_session.is_revealed());
    g_session.reveal();
    TEST_ASSERT_FALSE(g_session.is_revealed());
    TEST_ASSERT_FALSE(g_session.rate(ink::FsrsRating::Good).has_value());
}

static void test_reload_select_deck_and_deleted_card(void) {
    g_storage.decks[0]   = make_deck(10u, "Deck A");
    g_storage.decks[1]   = make_deck(20u, "Deck B");
    g_storage.deck_count = 2u;

    g_storage.cards[0]   = make_card(101u, 10u, "A1", "ans A1");
    g_storage.cards[1]   = make_card(102u, 10u, "A2", "ans A2");
    g_storage.cards[2]   = make_card(103u, 10u, "A3-del", "deleted", ink::kRecordFlagDeleted);
    g_storage.cards[3]   = make_card(201u, 20u, "B1", "ans B1");
    g_storage.card_count = 4u;

    g_session.reload();

    TEST_ASSERT_EQUAL_UINT32(2u, static_cast<uint32_t>(g_session.deck_count()));
    TEST_ASSERT_EQUAL_UINT32(10u, g_session.selected_deck_id());
    TEST_ASSERT_EQUAL_UINT16(2u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT16(2u, g_session.due_count_for_deck(10u));
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count_for_deck(20u));
    TEST_ASSERT_EQUAL_UINT16(3u, g_session.total_due_count());

    TEST_ASSERT_FALSE(g_session.select_deck(999u));
    TEST_ASSERT_EQUAL_UINT32(10u, g_session.selected_deck_id());

    /* Querying deck 20 must not disturb active card in deck 10. */
    g_session.reveal();
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count_for_deck(20u));
    TEST_ASSERT_EQUAL_UINT32(10u, g_session.selected_deck_id());
    TEST_ASSERT_TRUE(g_session.is_revealed());
    TEST_ASSERT_EQUAL_UINT64(101u, g_session.current_card()->record.card_id);

    TEST_ASSERT_TRUE(g_session.select_deck(20u));
    TEST_ASSERT_FALSE(g_session.is_revealed());
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT64(201u, g_session.current_card()->record.card_id);
}

static void test_rate_all_ratings_and_replay(void) {
    g_storage.decks[0]   = make_deck(1u, "Core");
    g_storage.deck_count = 1u;

    g_storage.cards[0]   = make_card(1u, 1u, "c1", "a1");
    g_storage.cards[1]   = make_card(2u, 1u, "c2", "a2");
    g_storage.cards[2]   = make_card(3u, 1u, "c3", "a3");
    g_storage.cards[3]   = make_card(4u, 1u, "c4", "a4");
    g_storage.card_count = 4u;

    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(4u, g_session.due_count());

    /* Again rotates card 1 to the back and keeps due count at 4. */
    g_clock.trusted = false;
    g_session.reveal();
    const auto r_again = g_session.rate(ink::FsrsRating::Again);
    TEST_ASSERT_TRUE(r_again.has_value());
    TEST_ASSERT_EQUAL_UINT16(0u, r_again->next_interval_days);
    TEST_ASSERT_EQUAL_UINT16(4u, g_session.due_count());
    TEST_ASSERT_FALSE(g_session.is_revealed());
    TEST_ASSERT_EQUAL_UINT64(2u, g_session.current_card()->record.card_id);
    TEST_ASSERT_EQUAL_UINT8(ink::kRecordFlagClockUntrusted, g_storage.reviews[0].flags);

    /* Hard, Good, Easy leave the due queue and decrement due count. */
    g_clock.trusted   = true;
    const auto r_hard = g_session.rate(ink::FsrsRating::Hard);
    TEST_ASSERT_TRUE(r_hard.has_value());
    TEST_ASSERT_EQUAL_UINT16(3u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT64(3u, g_session.current_card()->record.card_id);

    const auto r_good = g_session.rate(ink::FsrsRating::Good);
    TEST_ASSERT_TRUE(r_good.has_value());
    TEST_ASSERT_EQUAL_UINT16(2u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT64(4u, g_session.current_card()->record.card_id);

    const auto r_easy = g_session.rate(ink::FsrsRating::Easy);
    TEST_ASSERT_TRUE(r_easy.has_value());
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT64(1u, g_session.current_card()->record.card_id);
    TEST_ASSERT_EQUAL_UINT32(4u, static_cast<uint32_t>(g_storage.review_count));

    /* Replay from log must preserve due count and card 1's FSRS state. */
    const float expected_s = r_again->card.stability;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.total_due_count());
    TEST_ASSERT_EQUAL_UINT64(1u, g_session.current_card()->record.card_id);
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, expected_s, g_session.current_card()->fsrs.stability);
}

static void test_append_failure_keeps_state(void) {
    g_storage.decks[0]   = make_deck(1u, "Durability");
    g_storage.deck_count = 1u;
    g_storage.cards[0]   = make_card(10u, 1u, "q", "a");
    g_storage.card_count = 1u;
    g_session.reload();

    g_session.reveal();
    g_storage.allow_append = false;
    const auto res         = g_session.rate(ink::FsrsRating::Good);
    TEST_ASSERT_FALSE(res.has_value());
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());
    TEST_ASSERT_TRUE(g_session.is_revealed());
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.current_card()->fsrs.reps);
}

static void test_snapshot_roundtrip(void) {
    g_storage.decks[0]   = make_deck(1u, "D1");
    g_storage.decks[1]   = make_deck(2u, "D2");
    g_storage.deck_count = 2u;

    g_storage.cards[0]   = make_card(11u, 1u, "q1", "a1");
    g_storage.cards[1]   = make_card(21u, 2u, "q2", "a2");
    g_storage.cards[2]   = make_card(22u, 2u, "q3", "a3");
    g_storage.card_count = 3u;

    g_session.reload();
    TEST_ASSERT_TRUE(g_session.select_deck(2u));
    /* Rate card 21 Again so card 22 moves to the front. */
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Again).has_value());
    g_session.reveal();

    const ink::StudySnapshot snap = g_session.export_snapshot();
    TEST_ASSERT_EQUAL_UINT32(2u, snap.deck_id);
    TEST_ASSERT_EQUAL_UINT64(22u, snap.current_card_id);
    TEST_ASSERT_EQUAL_UINT8(1u, snap.revealed);

    g_session.reload();
    TEST_ASSERT_TRUE(g_session.restore_snapshot(snap));
    TEST_ASSERT_EQUAL_UINT32(2u, g_session.selected_deck_id());
    TEST_ASSERT_EQUAL_UINT64(22u, g_session.current_card()->record.card_id);
    TEST_ASSERT_TRUE(g_session.is_revealed());

    ink::StudySnapshot bad{};
    bad.deck_id = 404u;
    TEST_ASSERT_FALSE(g_session.restore_snapshot(bad));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_empty_storage);
    RUN_TEST(test_reload_select_deck_and_deleted_card);
    RUN_TEST(test_rate_all_ratings_and_replay);
    RUN_TEST(test_append_failure_keeps_state);
    RUN_TEST(test_snapshot_roundtrip);
    return UNITY_END();
}
