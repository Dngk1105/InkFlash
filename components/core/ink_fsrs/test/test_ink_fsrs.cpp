/* Design: docs/design/data-and-sync.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. */
#include "ink_fsrs.hpp"
#include "unity.h"

#include <limits>
#include <utility>

void setUp(void) {
}

void tearDown(void) {
}

static void test_retrievability_curve(void) {
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 1.0f, ink::fsrs_retrievability(10.0f, 0));
    TEST_ASSERT_FLOAT_WITHIN(1e-4f, 0.9f, ink::fsrs_retrievability(10.0f, 10));
    TEST_ASSERT_TRUE(ink::fsrs_retrievability(10.0f, 30) < ink::fsrs_retrievability(10.0f, 10));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, ink::fsrs_retrievability(0.0f, 5));
    TEST_ASSERT_FLOAT_WITHIN(1e-5f, 0.0f, ink::fsrs_retrievability(-1.0f, 5));
}

static void test_new_card_all_ratings_and_monotonicity(void) {
    const ink::FsrsCard card{};

    const auto again = ink::fsrs_review(card, ink::FsrsRating::Again, 0);
    const auto hard  = ink::fsrs_review(card, ink::FsrsRating::Hard, 0);
    const auto good  = ink::fsrs_review(card, ink::FsrsRating::Good, 0);
    const auto easy  = ink::fsrs_review(card, ink::FsrsRating::Easy, 0);

    TEST_ASSERT_TRUE(again.has_value());
    TEST_ASSERT_TRUE(hard.has_value());
    TEST_ASSERT_TRUE(good.has_value());
    TEST_ASSERT_TRUE(easy.has_value());

    TEST_ASSERT_EQUAL_UINT16(0, again->next_interval_days);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::FsrsState::Learning), std::to_underlying(again->card.state));
    TEST_ASSERT_EQUAL_UINT16(1, again->card.reps);
    TEST_ASSERT_EQUAL_UINT16(0, again->card.lapses);

    TEST_ASSERT_TRUE(hard->next_interval_days >= 1);
    TEST_ASSERT_TRUE(again->next_interval_days <= hard->next_interval_days);
    TEST_ASSERT_TRUE(hard->next_interval_days <= good->next_interval_days);
    TEST_ASSERT_TRUE(good->next_interval_days <= easy->next_interval_days);
    TEST_ASSERT_TRUE(again->card.stability <= hard->card.stability);
    TEST_ASSERT_TRUE(hard->card.stability <= good->card.stability);
    TEST_ASSERT_TRUE(good->card.stability <= easy->card.stability);
    TEST_ASSERT_TRUE(easy->card.difficulty <= good->card.difficulty);
    TEST_ASSERT_TRUE(good->card.difficulty <= hard->card.difficulty);
    TEST_ASSERT_TRUE(hard->card.difficulty <= again->card.difficulty);
}

static void test_review_recall_and_lapse(void) {
    const ink::FsrsCard fresh{};
    const auto          first = ink::fsrs_review(fresh, ink::FsrsRating::Good, 0);
    TEST_ASSERT_TRUE(first.has_value());

    const ink::FsrsCard reviewed = first->card;
    const uint16_t      elapsed  = first->next_interval_days;

    const auto again = ink::fsrs_review(reviewed, ink::FsrsRating::Again, elapsed);
    const auto hard  = ink::fsrs_review(reviewed, ink::FsrsRating::Hard, elapsed);
    const auto good  = ink::fsrs_review(reviewed, ink::FsrsRating::Good, elapsed);
    const auto easy  = ink::fsrs_review(reviewed, ink::FsrsRating::Easy, elapsed);

    TEST_ASSERT_TRUE(again.has_value());
    TEST_ASSERT_TRUE(hard.has_value());
    TEST_ASSERT_TRUE(good.has_value());
    TEST_ASSERT_TRUE(easy.has_value());

    TEST_ASSERT_EQUAL_UINT16(0, again->next_interval_days);
    TEST_ASSERT_EQUAL_UINT16(1, again->card.lapses);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::FsrsState::Relearning), std::to_underlying(again->card.state));
    TEST_ASSERT_TRUE(again->card.stability >= 0.1f);
    TEST_ASSERT_TRUE(again->card.stability <= reviewed.stability);

    TEST_ASSERT_TRUE(good->card.stability > reviewed.stability);
    TEST_ASSERT_TRUE(again->next_interval_days <= hard->next_interval_days);
    TEST_ASSERT_TRUE(hard->next_interval_days <= good->next_interval_days);
    TEST_ASSERT_TRUE(good->next_interval_days <= easy->next_interval_days);
    TEST_ASSERT_EQUAL_UINT16(2, good->card.reps);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::FsrsState::Review), std::to_underlying(good->card.state));
}

static void test_max_interval_clamp(void) {
    ink::FsrsParams params       = ink::kFsrsDefaultParams;
    params.maximum_interval_days = 10;

    const ink::FsrsCard card{};
    const auto          easy = ink::fsrs_review(card, ink::FsrsRating::Easy, 0, params);
    TEST_ASSERT_TRUE(easy.has_value());
    TEST_ASSERT_EQUAL_UINT16(10, easy->next_interval_days);
}

static void test_invalid_arguments(void) {
    const ink::FsrsCard card{};

    const auto bad_rating = ink::fsrs_review(card, static_cast<ink::FsrsRating>(0), 0);
    TEST_ASSERT_FALSE(bad_rating.has_value());
    TEST_ASSERT_EQUAL(std::to_underlying(ink::FsrsError::InvalidArgument), std::to_underlying(bad_rating.error()));

    ink::FsrsParams bad_retention   = ink::kFsrsDefaultParams;
    bad_retention.desired_retention = 1.0f;
    TEST_ASSERT_FALSE(ink::fsrs_review(card, ink::FsrsRating::Good, 0, bad_retention).has_value());

    bad_retention.desired_retention = 0.0f;
    TEST_ASSERT_FALSE(ink::fsrs_review(card, ink::FsrsRating::Good, 0, bad_retention).has_value());

    ink::FsrsParams zero_max       = ink::kFsrsDefaultParams;
    zero_max.maximum_interval_days = 0;
    TEST_ASSERT_FALSE(ink::fsrs_review(card, ink::FsrsRating::Good, 0, zero_max).has_value());

    ink::FsrsCard bad_card;
    bad_card.state      = ink::FsrsState::Review;
    bad_card.stability  = std::numeric_limits<float>::quiet_NaN();
    bad_card.difficulty = 5.0f;
    TEST_ASSERT_FALSE(ink::fsrs_review(bad_card, ink::FsrsRating::Good, 1).has_value());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_retrievability_curve);
    RUN_TEST(test_new_card_all_ratings_and_monotonicity);
    RUN_TEST(test_review_recall_and_lapse);
    RUN_TEST(test_max_interval_clamp);
    RUN_TEST(test_invalid_arguments);
    return UNITY_END();
}
