/* Design: docs/design/data-and-sync.md */
#pragma once

/*
 * Pure C++23 FSRS-5 spaced-repetition scheduler. Includes nothing from ESP-IDF
 * or FreeRTOS and uses zero heap allocation.
 */
#include <array>
#include <cstdint>
#include <expected>
#include <type_traits>

namespace ink {

/* ---- Errors ---- */

/** Errors returned by FSRS scheduling functions. */
enum class FsrsError : uint8_t {
    Ok = 0,
    InvalidArgument,
};

/* ---- Types ---- */

/** Review rating chosen by the user.
 * NOTE: fixed 1-byte underlying type for compact storage in review logs. */
enum class FsrsRating : uint8_t {
    Again = 1,
    Hard  = 2,
    Good  = 3,
    Easy  = 4,
};

/** Scheduling state of a card.
 * NOTE: fixed 1-byte underlying type for compact storage in review logs. */
enum class FsrsState : uint8_t {
    New        = 0,
    Learning   = 1,
    Review     = 2,
    Relearning = 3,
};

/** FSRS memory state for one card. */
struct FsrsCard {
    float                  stability  = 0.0f;           /**< memory stability in days; >= 0.1 after first review */
    float                  difficulty = 0.0f;           /**< item difficulty in [1.0, 10.0] */
    uint16_t               reps       = 0;              /**< total reviews applied to this card */
    uint16_t               lapses     = 0;              /**< total Again ratings while in Review state */
    FsrsState              state      = FsrsState::New; /**< current scheduling state */
    std::array<uint8_t, 3> reserved{};                  /**< explicit zero padding to 16 bytes */
};

static_assert(std::is_trivially_copyable_v<FsrsCard> && sizeof(FsrsCard) == 16);

/** Tunable FSRS-5 model parameters and interval bounds. */
struct FsrsParams {
    std::array<float, 19> w;                     /**< FSRS-5 weight vector (w[0]..w[18]) */
    float                 desired_retention;     /**< target recall probability in (0.0, 1.0) */
    uint16_t              maximum_interval_days; /**< upper bound for scheduled intervals, days */
};

/** Default FSRS-5 parameters. */
inline constexpr FsrsParams kFsrsDefaultParams{
    {0.40255f, 1.18385f, 3.173f, 15.69105f, 7.1949f, 0.5345f, 1.4604f, 0.0046f, 1.54575f, 0.1192f, 1.01925f, 1.9395f, 0.11f, 0.29605f,
     2.2698f, 0.2315f, 2.9898f, 0.51655f, 0.6621f},
    0.9f,
    36500u,
};

/** Output of one FSRS review transition. */
struct FsrsResult {
    FsrsCard card{};                 /**< updated card state */
    uint16_t next_interval_days = 0; /**< 0 for Again; [1, maximum_interval_days] otherwise */
};

/* ---- Public API ---- */

/**
 * @brief Compute recall probability using the FSRS-5 power forgetting curve.
 * @par Called from
 * Main task, core modules, or host tests.
 * @param stability Memory stability in days.
 * @param elapsed_days Days elapsed since the previous review.
 * @return Retrievability in [0.0, 1.0]; returns 0.0 when stability <= 0 or non-finite.
 */
[[nodiscard]] float fsrs_retrievability(float stability, uint16_t elapsed_days) noexcept;

/**
 * @brief Apply one review rating to a card and compute its next interval.
 * @par Called from
 * Main task, ink_study, or host tests.
 * @param card Previous FSRS card state.
 * @param rating User rating (Again, Hard, Good, Easy).
 * @param elapsed_days Days elapsed since the previous review.
 * @param params FSRS-5 model parameters and interval bounds.
 * @return Updated card state and next interval in days, or FsrsError::InvalidArgument on invalid input.
 */
[[nodiscard]] std::expected<FsrsResult, FsrsError> fsrs_review(const FsrsCard &card, FsrsRating rating, uint16_t elapsed_days,
                                                               const FsrsParams &params = kFsrsDefaultParams) noexcept;

} // namespace ink
