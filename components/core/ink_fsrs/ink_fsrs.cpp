/* Design: docs/design/data-and-sync.md */
#include "ink_fsrs.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>

namespace ink {
namespace {

/* FSRS-5 power forgetting curve constants: at elapsed_days == stability, R == 0.9. */
constexpr float kDecay         = -0.5f;
constexpr float kFactor        = 19.0f / 81.0f;
constexpr float kMinStability  = 0.1f;
constexpr float kMinDifficulty = 1.0f;
constexpr float kMaxDifficulty = 10.0f;

[[nodiscard]] bool is_valid_rating(FsrsRating rating) noexcept {
    switch (rating) {
        case FsrsRating::Again:
        case FsrsRating::Hard:
        case FsrsRating::Good:
        case FsrsRating::Easy:
            return true;
    }
    return false;
}

[[nodiscard]] bool is_valid_state(FsrsState state) noexcept {
    switch (state) {
        case FsrsState::New:
        case FsrsState::Learning:
        case FsrsState::Review:
        case FsrsState::Relearning:
            return true;
    }
    return false;
}

[[nodiscard]] float clamp_difficulty(float value) noexcept {
    return std::clamp(value, kMinDifficulty, kMaxDifficulty);
}

[[nodiscard]] float initial_stability(FsrsRating rating, const FsrsParams &params) noexcept {
    const auto idx = static_cast<size_t>(rating) - 1u;
    return std::max(kMinStability, params.w[idx]);
}

[[nodiscard]] float initial_difficulty(FsrsRating rating, const FsrsParams &params) noexcept {
    const float grade = static_cast<float>(rating);
    const float raw   = params.w[4] - std::exp(params.w[5] * (grade - 1.0f)) + 1.0f;
    return clamp_difficulty(raw);
}

[[nodiscard]] float next_difficulty(float difficulty, FsrsRating rating, const FsrsParams &params) noexcept {
    const float grade   = static_cast<float>(rating);
    const float delta_d = -params.w[6] * (grade - 3.0f);
    const float damped  = difficulty + delta_d * (kMaxDifficulty - difficulty) / 9.0f;
    const float d0_easy = initial_difficulty(FsrsRating::Easy, params);
    return clamp_difficulty(params.w[7] * d0_easy + (1.0f - params.w[7]) * damped);
}

[[nodiscard]] float short_term_stability(float stability, FsrsRating rating, const FsrsParams &params) noexcept {
    const float grade = static_cast<float>(rating);
    const float next  = stability * std::exp(params.w[17] * (grade - 3.0f + params.w[18]));
    return std::max(kMinStability, next);
}

[[nodiscard]] float recall_stability(float difficulty, float stability, float retrievability, FsrsRating rating,
                                     const FsrsParams &params) noexcept {
    const float hard_penalty = (rating == FsrsRating::Hard) ? params.w[15] : 1.0f;
    const float easy_bonus   = (rating == FsrsRating::Easy) ? params.w[16] : 1.0f;
    const float growth       = std::exp(params.w[8])
        * (11.0f - difficulty)
        * std::pow(stability, -params.w[9])
        * (std::exp(params.w[10] * (1.0f - retrievability)) - 1.0f)
        * hard_penalty
        * easy_bonus;
    return std::max(kMinStability, stability * (1.0f + growth));
}

[[nodiscard]] float forget_stability(float difficulty, float stability, float retrievability, const FsrsParams &params) noexcept {
    const float next = params.w[11]
        * std::pow(difficulty, -params.w[12])
        * (std::pow(stability + 1.0f, params.w[13]) - 1.0f)
        * std::exp(params.w[14] * (1.0f - retrievability));
    return std::clamp(next, kMinStability, std::max(kMinStability, stability));
}

[[nodiscard]] uint16_t compute_interval_days(float stability, const FsrsParams &params) noexcept {
    const float raw = (stability / kFactor) * (std::pow(params.desired_retention, 1.0f / kDecay) - 1.0f);
    if (!std::isfinite(raw) || raw <= 1.0f) { return 1u; }
    const float max_days = static_cast<float>(params.maximum_interval_days);
    if (raw >= max_days) { return params.maximum_interval_days; }
    const float rounded = std::round(raw);
    return static_cast<uint16_t>(std::clamp(rounded, 1.0f, max_days));
}

} // namespace

float fsrs_retrievability(float stability, uint16_t elapsed_days) noexcept {
    if (!std::isfinite(stability) || stability <= 0.0f) { return 0.0f; }
    if (elapsed_days == 0u) { return 1.0f; }
    const float ratio = static_cast<float>(elapsed_days) / stability;
    const float value = std::pow(1.0f + kFactor * ratio, kDecay);
    return std::clamp(value, 0.0f, 1.0f);
}

std::expected<FsrsResult, FsrsError> fsrs_review(const FsrsCard &card, FsrsRating rating, uint16_t elapsed_days,
                                                 const FsrsParams &params) noexcept {
    if (!is_valid_rating(rating) || !is_valid_state(card.state)) { return std::unexpected(FsrsError::InvalidArgument); }
    if (!std::isfinite(params.desired_retention)
        || params.desired_retention <= 0.0f
        || params.desired_retention >= 1.0f
        || params.maximum_interval_days == 0u) {
        return std::unexpected(FsrsError::InvalidArgument);
    }
    if (card.state != FsrsState::New) {
        if (!std::isfinite(card.stability) || card.stability <= 0.0f || !std::isfinite(card.difficulty)) {
            return std::unexpected(FsrsError::InvalidArgument);
        }
    }

    FsrsCard next = card;
    next.reps     = (card.reps < UINT16_MAX) ? static_cast<uint16_t>(card.reps + 1u) : UINT16_MAX;

    if (card.state == FsrsState::New) {
        next.stability  = initial_stability(rating, params);
        next.difficulty = initial_difficulty(rating, params);
        if (rating == FsrsRating::Again) {
            next.state = FsrsState::Learning;
            return FsrsResult{next, 0u};
        }
        next.state = FsrsState::Review;
        return FsrsResult{next, compute_interval_days(next.stability, params)};
    }

    const float clamped_s      = std::max(kMinStability, card.stability);
    const float clamped_d      = clamp_difficulty(card.difficulty);
    const float retrievability = fsrs_retrievability(clamped_s, elapsed_days);

    next.difficulty = next_difficulty(clamped_d, rating, params);

    if ((card.state == FsrsState::Learning || card.state == FsrsState::Relearning) && elapsed_days == 0u) {
        next.stability = short_term_stability(clamped_s, rating, params);
        if (rating == FsrsRating::Again) {
            next.state = card.state;
            return FsrsResult{next, 0u};
        }
        next.state = FsrsState::Review;
        return FsrsResult{next, compute_interval_days(next.stability, params)};
    }

    if (rating == FsrsRating::Again) {
        next.stability = forget_stability(clamped_d, clamped_s, retrievability, params);
        if (card.state == FsrsState::Review && next.lapses < UINT16_MAX) { next.lapses = static_cast<uint16_t>(next.lapses + 1u); }
        next.state = FsrsState::Relearning;
        return FsrsResult{next, 0u};
    }

    next.stability = recall_stability(clamped_d, clamped_s, retrievability, rating, params);
    next.state     = FsrsState::Review;
    return FsrsResult{next, compute_interval_days(next.stability, params)};
}

} // namespace ink
