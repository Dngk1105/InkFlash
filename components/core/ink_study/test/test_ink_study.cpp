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

    void advance_to(uint32_t time_s) noexcept override {
        now_s = time_s;
    }
};

class MockStorage final : public ink::StudyStorage {
  public:
    std::array<ink::DeckRecord, ink::kStudyMaxDecks> decks{};
    size_t                                           deck_count = 0u;
    std::array<ink::CardRecord, ink::kStudyMaxCards> cards{};
    size_t                                           card_count = 0u;
    std::array<ink::ReviewRecord, 600>               reviews{};
    size_t                                           review_count = 0u;
    bool                                             allow_append = true;
    uint32_t                                         last_time_s  = 0u;
    uint32_t                                         save_count   = 0u;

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

    void for_each_review(ReviewCallback on_review, void *context) noexcept override {
        for (size_t i = 0u; i < review_count; ++i) { on_review(context, reviews[i]); }
    }

    [[nodiscard]] uint32_t load_last_time() noexcept override {
        return last_time_s;
    }

    [[nodiscard]] bool save_last_time(uint32_t now_s) noexcept override {
        last_time_s = now_s;
        ++save_count;
        return true;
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
    c.card_id = id;
    c.deck_id = deck_id;
    c.flags   = flags;
    TEST_ASSERT_TRUE(ink::card_set_texts(c, {front, {}, back, {}, {}}));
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

/* First power on, `now_s` seconds ago: nothing set the time and nothing was saved. */
static void start_new_machine(uint32_t now_s) {
    g_clock.trusted       = false;
    g_clock.now_s         = now_s;
    g_storage.last_time_s = 0u;
}

/* One deck and one card, rated Good; returns the interval in days. */
static uint16_t rate_single_card_good(void) {
    g_storage.decks[0]   = make_deck(1u, "Clock");
    g_storage.deck_count = 1u;
    g_storage.cards[0]   = make_card(1u, 1u, "q", "a");
    g_storage.card_count = 1u;
    g_session.reload();
    const auto result = g_session.rate(ink::FsrsRating::Good);
    TEST_ASSERT_TRUE(result.has_value());
    TEST_ASSERT_GREATER_THAN_UINT16(0u, result->next_interval_days);
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());
    return result->next_interval_days;
}

static void test_card_comes_due_after_sleep(void) {
    start_new_machine(40u);
    const uint32_t wait_s = rate_single_card_good() * 86400u;

    g_clock.now_s = 40u + wait_s - 1u;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());

    g_clock.now_s = 40u + wait_s;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());
}

static void test_untrusted_clock_catches_up_after_power_loss(void) {
    start_new_machine(500000u);
    const uint32_t wait_s = rate_single_card_good() * 86400u;

    g_clock.now_s = 3u; /* power loss */
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(500000u, g_clock.now_s);

    /* The next reload must not pull the clock back. */
    g_clock.now_s += wait_s;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(500000u + wait_s, g_clock.now_s);
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.due_count());

    /* A review made after the power loss sorts last, so replay keeps it. */
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Good).has_value());
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());
}

/* The power switch is used every day, long after the last review. */
static void test_clock_keeps_time_seen_before_power_loss(void) {
    start_new_machine(40u);
    const uint32_t wait_s = rate_single_card_good() * 86400u;

    uint32_t days = 0u;
    while (g_session.due_count() == 0u && days < 60u) {
        g_clock.now_s += 43200u; /* 12 h on, then the machine wakes once more */
        g_session.reload();
        g_clock.now_s = 0u; /* switched off */
        g_session.reload();
        ++days;
    }
    TEST_ASSERT_EQUAL_UINT32(wait_s / 43200u, days);
}

static void test_last_time_is_saved_at_most_hourly(void) {
    g_clock.now_s += 3599u; /* the fixture saved the start time */
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(1u, g_storage.save_count);
    g_clock.now_s += 1u;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(2u, g_storage.save_count);
}

static void test_long_log_keeps_newest_review(void) {
    start_new_machine(1000u);
    g_storage.decks[0]   = make_deck(1u, "Long");
    g_storage.deck_count = 1u;
    g_storage.cards[0]   = make_card(1u, 1u, "q", "a");
    g_storage.card_count = 1u;
    g_session.reload();
    for (uint32_t i = 0u; i < 300u; ++i) {
        TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Again).has_value());
        g_clock.now_s += 60u;
    }
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Good).has_value());
    const uint32_t newest_s = g_clock.now_s;

    g_storage.last_time_s = 0u;
    g_clock.now_s         = 0u; /* power loss */
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(newest_s, g_clock.now_s);
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());

    g_storage.cards[1]   = make_card(2u, 1u, "q2", "a2");
    g_storage.card_count = 2u;
    g_session.reload();
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Good).has_value());
    TEST_ASSERT_EQUAL_UINT32(302u, g_storage.reviews[301].seq);
}

static void test_replay_ignores_log_order_and_duplicates(void) {
    (void)rate_single_card_good();
    const ink::ReviewRecord newest = g_storage.reviews[0];
    ink::ReviewRecord       older  = newest;
    older.seq                      = 9u;
    older.reviewed_at_s -= 100u;
    older.next_interval_days = 0u;
    g_storage.reviews[1]     = newest;
    g_storage.reviews[2]     = older;
    g_storage.review_count   = 3u;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.due_count());
}

static void test_trusted_clock_is_never_moved(void) {
    (void)rate_single_card_good();
    g_clock.now_s -= 100u;
    const uint32_t before_s = g_clock.now_s;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT32(before_s, g_clock.now_s);
}

static void test_reload_merges_duplicates(void) {
    g_storage.decks[0]              = make_deck(1u, "Old");
    g_storage.decks[1]              = make_deck(1u, "New");
    g_storage.decks[1].updated_at_s = 5u;
    g_storage.deck_count            = 2u;

    g_storage.cards[0]              = make_card(1u, 1u, "new", "a");
    g_storage.cards[0].updated_at_s = 9u;
    g_storage.cards[1]              = make_card(1u, 1u, "old", "a");
    g_storage.cards[2]              = make_card(2u, 1u, "gone", "a");
    g_storage.cards[3]              = make_card(2u, 1u, "", "", ink::kRecordFlagDeleted);
    g_storage.cards[3].updated_at_s = 9u;
    g_storage.card_count            = 4u;
    g_session.reload();

    TEST_ASSERT_EQUAL_UINT32(1u, static_cast<uint32_t>(g_session.deck_count()));
    TEST_ASSERT_EQUAL_MEMORY("New", g_session.deck_at(0u)->name.data(), 3u);
    TEST_ASSERT_EQUAL_UINT16(1u, g_session.total_due_count());
    TEST_ASSERT_EQUAL_MEMORY("new", g_session.current_card()->record.text.data(), 3u);
}

/* Purpose: the screens must show the same numbers the due queue works with.
 * Does: five cards of two decks, one rated Again, one Good; checks the counts now and a day later. */
static void test_counts_for_the_screens(void) {
    g_storage.decks[0]   = make_deck(1u, "A");
    g_storage.decks[1]   = make_deck(2u, "B");
    g_storage.deck_count = 2u;
    for (uint8_t i = 0u; i < 5u; ++i) { g_storage.cards[i] = make_card(i + 1u, i < 3u ? 1u : 2u, "t", "b"); }
    g_storage.card_count = 5u;
    g_session.reload();

    TEST_ASSERT_EQUAL_UINT16(0u, g_session.preview_days(ink::FsrsRating::Again));
    const uint16_t good_days = g_session.preview_days(ink::FsrsRating::Good);
    TEST_ASSERT_GREATER_THAN_UINT16(0u, good_days);
    TEST_ASSERT_GREATER_THAN_UINT16(good_days, g_session.preview_days(ink::FsrsRating::Easy));

    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Again).has_value());
    TEST_ASSERT_EQUAL_UINT16(good_days, g_session.rate(ink::FsrsRating::Good)->next_interval_days);
    const ink::DeckCounts counts = g_session.counts_for_deck(1u);
    TEST_ASSERT_EQUAL_UINT16(3u, counts.total);
    TEST_ASSERT_EQUAL_UINT16(1u, counts.fresh);
    TEST_ASSERT_EQUAL_UINT16(1u, counts.learning);
    TEST_ASSERT_EQUAL_UINT16(0u, counts.review);
    TEST_ASSERT_EQUAL_UINT16(g_session.due_count_for_deck(1u), counts.fresh + counts.learning + counts.review);
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.counts_for_deck(9u).total);
    TEST_ASSERT_EQUAL_UINT16(4u, g_session.tomorrow_count()); /* all but the one rated Good */

    g_clock.now_s += good_days * 86400u;
    TEST_ASSERT_EQUAL_UINT16(5u, g_session.tomorrow_count());
}

/* Purpose: "last studied" and the hard card must be the same after a reboot, which only has the log.
 * Does: studies on two days, reloads, asks again; then looks at them three days later. */
static void test_last_day_and_hard_card(void) {
    g_storage.decks[0]   = make_deck(1u, "A");
    g_storage.deck_count = 1u;
    for (uint8_t i = 0u; i < 4u; ++i) { g_storage.cards[i] = make_card(i + 1u, 1u, "t", "b"); }
    g_storage.card_count = 4u;
    g_session.reload();
    TEST_ASSERT_EQUAL_UINT16(0u, g_session.last_day().reviewed);
    TEST_ASSERT_NULL(g_session.hard_card());

    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Good).has_value()); /* card 1, first day */
    g_clock.now_s += 86400u;
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Hard).has_value()); /* card 2 */
    g_clock.now_s += 60u;
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Again).has_value()); /* card 3 */
    g_clock.now_s += 60u;
    TEST_ASSERT_TRUE(g_session.rate(ink::FsrsRating::Easy).has_value()); /* card 4 */

    for (int pass = 0; pass < 2; pass++) {
        const ink::StudyDay day = g_session.last_day();
        TEST_ASSERT_EQUAL_UINT16(3u, day.reviewed);
        TEST_ASSERT_EQUAL_UINT16(2u, day.remembered);
        TEST_ASSERT_EQUAL_UINT32(0u, day.days_ago);
        TEST_ASSERT_EQUAL_UINT64(3u, g_session.hard_card()->record.card_id);
        g_session.reload();
    }
    g_clock.now_s += 3u * 86400u;
    TEST_ASSERT_EQUAL_UINT32(3u, g_session.last_day().days_ago);
    std::array<char, 48> text{};
    ink::study_day_text(g_session.last_day(), text);
    TEST_ASSERT_EQUAL_STRING("Lần cuối: 3 ngày trước, 3 thẻ", text.data());
    ink::study_day_text({}, text);
    TEST_ASSERT_EQUAL_STRING("Chưa học lần nào", text.data());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_counts_for_the_screens);
    RUN_TEST(test_last_day_and_hard_card);
    RUN_TEST(test_empty_storage);
    RUN_TEST(test_reload_select_deck_and_deleted_card);
    RUN_TEST(test_rate_all_ratings_and_replay);
    RUN_TEST(test_append_failure_keeps_state);
    RUN_TEST(test_snapshot_roundtrip);
    RUN_TEST(test_card_comes_due_after_sleep);
    RUN_TEST(test_untrusted_clock_catches_up_after_power_loss);
    RUN_TEST(test_clock_keeps_time_seen_before_power_loss);
    RUN_TEST(test_last_time_is_saved_at_most_hourly);
    RUN_TEST(test_long_log_keeps_newest_review);
    RUN_TEST(test_replay_ignores_log_order_and_duplicates);
    RUN_TEST(test_trusted_clock_is_never_moved);
    RUN_TEST(test_reload_merges_duplicates);
    return UNITY_END();
}
