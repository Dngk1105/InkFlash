/* Design: docs/design/data-and-sync.md */
#include "ink_study.hpp"

#include <algorithm>
#include <cstdio>
#include <limits>
#include <tuple>
#include <utility>

namespace ink {
namespace {

constexpr uint32_t kSecondsPerDay  = 86400u;
constexpr uint32_t kClockSaveStepS = 3600u; /* flash wear: at most one save per hour */
/* REVIEW(study): a study day starts at midnight in Vietnam (UTC+7); there is no time zone setting. */
constexpr uint32_t kDayOffsetS = 7u * 3600u;

/* Number of the local day a time falls on. */
[[nodiscard]] constexpr uint32_t day_of(uint32_t time_s) noexcept {
    return static_cast<uint32_t>((static_cast<uint64_t>(time_s) + kDayOffsetS) / kSecondsPerDay);
}

[[nodiscard]] constexpr uint32_t saturating_add_days(uint32_t base_s, uint16_t days) noexcept {
    const uint64_t due = static_cast<uint64_t>(base_s) + static_cast<uint64_t>(days) * kSecondsPerDay;
    return (due > std::numeric_limits<uint32_t>::max()) ? std::numeric_limits<uint32_t>::max() : static_cast<uint32_t>(due);
}

/* Ties on time are broken by device, then sequence number, so every device replays the log to the same state. */
[[nodiscard]] bool is_newer_review(const ReviewRecord &review, const StudyCard &card) noexcept {
    return std::tie(review.reviewed_at_s, review.device_id, review.seq) > std::tie(card.last_review_s, card.last_device_id, card.last_seq);
}

[[nodiscard]] bool is_deck_newer(const DeckRecord &candidate, const DeckRecord &existing) noexcept {
    return candidate.updated_at_s >= existing.updated_at_s;
}

[[nodiscard]] bool is_card_newer(const CardRecord &candidate, const CardRecord &existing) noexcept {
    if (candidate.updated_at_s != existing.updated_at_s) { return candidate.updated_at_s > existing.updated_at_s; }
    return candidate.device_id >= existing.device_id;
}

[[nodiscard]] bool is_deleted(uint8_t flags) noexcept {
    return (flags & kRecordFlagDeleted) != 0u;
}

[[nodiscard]] bool is_valid_state_byte(uint8_t value) noexcept {
    return value <= static_cast<uint8_t>(FsrsState::Relearning);
}

} // namespace

void study_day_text(const StudyDay &day, std::span<char> out) noexcept {
    const auto reviewed = static_cast<unsigned>(day.reviewed);
    if (day.reviewed == 0u) {
        std::snprintf(out.data(), out.size(), "Chưa học lần nào");
    } else if (day.days_ago == 0u) {
        std::snprintf(out.data(), out.size(), "Lần cuối: hôm nay, %u thẻ", reviewed);
    } else if (day.days_ago == 1u) {
        std::snprintf(out.data(), out.size(), "Lần cuối: hôm qua, %u thẻ", reviewed);
    } else {
        std::snprintf(out.data(), out.size(), "Lần cuối: %u ngày trước, %u thẻ", static_cast<unsigned>(day.days_ago), reviewed);
    }
}

StudySession::StudySession(StudyStorage &storage, StudyClock &clock, uint32_t device_id) noexcept
    : storage_(storage), clock_(clock), device_id_(device_id) {
}

/* ---- Rebuild from storage ---- */

void StudySession::reload() noexcept {
    const uint32_t previous_deck_id = selected_deck_id_;
    load_decks();
    load_cards();
    replay_reviews();
    catch_up_clock();
    select_deck_or_first(previous_deck_id);

    const uint32_t now_s = clock_.now_seconds();
    rebuild_due_counts(now_s);
    rebuild_due_queue(now_s);
    revealed_ = false;
}

void StudySession::load_decks() noexcept {
    std::array<DeckRecord, kStudyMaxDecks> stored{};
    const size_t                           stored_count = std::min(storage_.load_decks(stored), stored.size());

    deck_count_ = 0u;
    for (const DeckRecord &deck : std::span{stored}.first(stored_count)) {
        const int index = find_deck_index(deck.deck_id);
        if (index < 0) {
            decks_[deck_count_++] = deck;
        } else if (is_deck_newer(deck, decks_[static_cast<size_t>(index)])) {
            decks_[static_cast<size_t>(index)] = deck;
        }
    }

    /* A tombstone must win the merge above before it is dropped. */
    const auto live     = std::span{decks_}.first(deck_count_);
    const auto live_end = std::remove_if(live.begin(), live.end(), [](const DeckRecord &deck) { return is_deleted(deck.flags); });
    deck_count_         = static_cast<size_t>(live_end - live.begin());
}

void StudySession::load_cards() noexcept {
    const size_t stored_count = std::min(storage_.load_cards(stored_cards_), stored_cards_.size());

    card_count_ = 0u;
    for (const CardRecord &card : std::span{stored_cards_}.first(stored_count)) {
        const int index = find_card_index(card.card_id);
        if (index < 0) {
            cards_[card_count_++] = StudyCard{.record = card};
        } else if (is_card_newer(card, cards_[static_cast<size_t>(index)].record)) {
            cards_[static_cast<size_t>(index)].record = card;
        }
    }

    /* A tombstone must win the merge above before it is dropped. */
    const auto live     = std::span{cards_}.first(card_count_);
    const auto live_end = std::remove_if(live.begin(), live.end(), [](const StudyCard &card) { return is_deleted(card.record.flags); });
    card_count_         = static_cast<size_t>(live_end - live.begin());
}

/* Every review stores the card state it produced, so the newest review of each card is enough: no sorting, no buffer.
 * PERF(study): reads the whole log on every reload; not measured with a long log. */
void StudySession::replay_reviews() noexcept {
    next_seq_        = 1u;
    newest_review_s_ = 0u;
    last_day_        = {};
    hard_card_id_    = 0u;
    hard_card_at_s_  = 0u;
    storage_.for_each_review([](void *context, const ReviewRecord &review) { static_cast<StudySession *>(context)->apply_review(review); },
                             this);
}

void StudySession::apply_review(const ReviewRecord &review) noexcept {
    if (review.device_id == device_id_ && review.seq >= next_seq_) {
        next_seq_ = (review.seq < UINT32_MAX) ? (review.seq + 1u) : UINT32_MAX;
    }
    /* TODO(study): once sync exists, reject a review far in the future: it would drag an untrusted clock with it. */
    newest_review_s_ = std::max(newest_review_s_, review.reviewed_at_s);
    note_review(review);

    const int index = find_card_index(review.card_id);
    if (index < 0) { return; }
    StudyCard &card = cards_[static_cast<size_t>(index)];
    if (!is_newer_review(review, card)) { return; }
    card.fsrs.stability  = review.stability;
    card.fsrs.difficulty = review.difficulty;
    card.fsrs.reps       = review.reps;
    card.fsrs.lapses     = review.lapses;
    card.fsrs.state      = is_valid_state_byte(review.state) ? static_cast<FsrsState>(review.state) : FsrsState::Review;
    card.last_review_s   = review.reviewed_at_s;
    card.last_device_id  = review.device_id;
    card.last_seq        = review.seq;
    card.due_at_s        = saturating_add_days(review.reviewed_at_s, review.next_interval_days);
}

/* Power loss restarts the clock near 0. New reviews would then count as older than the old ones and no card would come
 * due, so an untrusted clock continues from the latest time known to have passed. */
void StudySession::catch_up_clock() noexcept {
    const uint32_t saved_s = storage_.load_last_time();
    const uint32_t known_s = std::max(saved_s, newest_review_s_);
    if (!clock_.time_trusted() && clock_.now_seconds() < known_s) { clock_.advance_to(known_s); }

    /* Unsigned: a trusted clock behind saved_s wraps to a large step, so a wrong saved time is replaced too. */
    const uint32_t now_s = clock_.now_seconds();
    if (now_s - saved_s >= kClockSaveStepS) { (void)storage_.save_last_time(now_s); }
}

void StudySession::select_deck_or_first(uint32_t deck_id) noexcept {
    if (find_deck_index(deck_id) >= 0) {
        selected_deck_id_ = deck_id;
    } else {
        selected_deck_id_ = (deck_count_ > 0u) ? decks_[0].deck_id : 0u;
    }
}

/* ---- Decks and due cards ---- */

size_t StudySession::deck_count() const noexcept {
    return deck_count_;
}

const DeckRecord *StudySession::deck_at(size_t index) const noexcept {
    if (index >= deck_count_) { return nullptr; }
    return &decks_[index];
}

uint32_t StudySession::selected_deck_id() const noexcept {
    return selected_deck_id_;
}

bool StudySession::select_deck(uint32_t deck_id) noexcept {
    if (find_deck_index(deck_id) < 0) { return false; }
    selected_deck_id_ = deck_id;
    rebuild_due_queue(clock_.now_seconds());
    revealed_ = false;
    return true;
}

uint16_t StudySession::due_count() const noexcept {
    return due_count_;
}

uint16_t StudySession::due_count_for_deck(uint32_t deck_id) noexcept {
    const int idx = find_deck_index(deck_id);
    if (idx < 0) { return 0u; }
    return deck_due_counts_[static_cast<size_t>(idx)];
}

uint16_t StudySession::total_due_count() noexcept {
    uint16_t total = 0u;
    for (size_t i = 0u; i < deck_count_; ++i) { total = static_cast<uint16_t>(total + deck_due_counts_[i]); }
    return total;
}

const StudyCard *StudySession::current_card() const noexcept {
    if (due_count_ == 0u) { return nullptr; }
    return &cards_[due_queue_[0]];
}

bool StudySession::is_revealed() const noexcept {
    return revealed_;
}

void StudySession::reveal() noexcept {
    if (due_count_ > 0u) { revealed_ = true; }
}

std::expected<FsrsResult, FsrsError> StudySession::rate(FsrsRating rating) noexcept {
    if (due_count_ == 0u) { return std::unexpected(FsrsError::InvalidArgument); }

    const uint8_t  card_idx = due_queue_[0];
    StudyCard     &card     = cards_[card_idx];
    const uint32_t now_s    = clock_.now_seconds();

    const uint16_t elapsed = elapsed_days(card, now_s);
    const auto     result  = fsrs_review(card.fsrs, rating, elapsed);
    if (!result.has_value()) { return std::unexpected(result.error()); }

    ReviewRecord rec{};
    rec.card_id            = card.record.card_id;
    rec.reviewed_at_s      = now_s;
    rec.device_id          = device_id_;
    rec.seq                = next_seq_;
    rec.elapsed_days       = elapsed;
    rec.next_interval_days = result->next_interval_days;
    rec.rating             = static_cast<uint8_t>(rating);
    rec.flags              = clock_.time_trusted() ? 0u : kRecordFlagClockUntrusted;
    rec.reps               = result->card.reps;
    rec.stability          = result->card.stability;
    rec.difficulty         = result->card.difficulty;
    rec.lapses             = result->card.lapses;
    rec.state              = static_cast<uint8_t>(result->card.state);

    /* Commit in-memory state only after storage append succeeds (flash-first durability). */
    if (!storage_.append_review(rec)) { return std::unexpected(FsrsError::InvalidArgument); }

    if (next_seq_ < UINT32_MAX) { ++next_seq_; }
    note_review(rec);
    card.fsrs          = result->card;
    card.last_review_s = now_s;

    if (rating == FsrsRating::Again) {
        card.due_at_s = now_s;
        for (uint16_t i = 1u; i < due_count_; ++i) { due_queue_[i - 1u] = due_queue_[i]; }
        due_queue_[due_count_ - 1u] = card_idx;
    } else {
        card.due_at_s = saturating_add_days(now_s, result->next_interval_days);
        for (uint16_t i = 1u; i < due_count_; ++i) { due_queue_[i - 1u] = due_queue_[i]; }
        --due_count_;
        const int deck_idx = find_deck_index(card.record.deck_id);
        if (deck_idx >= 0 && deck_due_counts_[static_cast<size_t>(deck_idx)] > 0u) { --deck_due_counts_[static_cast<size_t>(deck_idx)]; }
    }

    revealed_ = false;
    return *result;
}

/* ---- Numbers for the screens ---- */

/* Keep the totals of the latest day and the latest hard card. The log may hold reviews of several devices out of order. */
void StudySession::note_review(const ReviewRecord &review) noexcept {
    const uint32_t day    = day_of(review.reviewed_at_s);
    const uint32_t latest = day_of(last_day_.last_time_s);
    if (last_day_.reviewed == 0u || day > latest) { last_day_ = {}; }
    if (last_day_.reviewed == 0u || day == latest) {
        ++last_day_.reviewed;
        if (review.rating != static_cast<uint8_t>(FsrsRating::Again)) { ++last_day_.remembered; }
        last_day_.last_time_s = std::max(last_day_.last_time_s, review.reviewed_at_s);
    }
    if (review.rating <= static_cast<uint8_t>(FsrsRating::Hard) && review.reviewed_at_s >= hard_card_at_s_) {
        hard_card_id_   = review.card_id;
        hard_card_at_s_ = review.reviewed_at_s;
    }
}

uint16_t StudySession::elapsed_days(const StudyCard &card, uint32_t now_s) const noexcept {
    if (card.last_review_s == 0u || now_s <= card.last_review_s) { return 0u; }
    return static_cast<uint16_t>(std::min<uint32_t>((now_s - card.last_review_s) / kSecondsPerDay, UINT16_MAX));
}

DeckCounts StudySession::counts_for_deck(uint32_t deck_id) const noexcept {
    DeckCounts     counts{};
    const uint32_t now_s = clock_.now_seconds();
    for (const StudyCard &card : std::span{cards_}.first(card_count_)) {
        if (card.record.deck_id != deck_id) { continue; }
        ++counts.total;
        if (card.due_at_s > now_s) { continue; }
        switch (card.fsrs.state) {
            case FsrsState::New:
                ++counts.fresh;
                break;
            case FsrsState::Learning:
            case FsrsState::Relearning:
                ++counts.learning;
                break;
            case FsrsState::Review:
                ++counts.review;
                break;
        }
    }
    return counts;
}

uint16_t StudySession::tomorrow_count() const noexcept {
    const uint32_t tomorrow_s = saturating_add_days(clock_.now_seconds(), 1u);
    return static_cast<uint16_t>(std::ranges::count_if(std::span{cards_}.first(card_count_), [&](const StudyCard &card) {
        return card.due_at_s <= tomorrow_s && find_deck_index(card.record.deck_id) >= 0;
    }));
}

StudyDay StudySession::last_day() const noexcept {
    StudyDay       day   = last_day_;
    const uint32_t today = day_of(clock_.now_seconds());
    if (day.reviewed != 0u && today > day_of(day.last_time_s)) { day.days_ago = today - day_of(day.last_time_s); }
    return day;
}

const StudyCard *StudySession::hard_card() const noexcept {
    const int index = hard_card_id_ != 0u ? find_card_index(hard_card_id_) : -1;
    return index >= 0 ? &cards_[static_cast<size_t>(index)] : nullptr;
}

uint16_t StudySession::preview_days(FsrsRating rating) const noexcept {
    const StudyCard *card = current_card();
    if (card == nullptr) { return 0u; }
    const auto result = fsrs_review(card->fsrs, rating, elapsed_days(*card, clock_.now_seconds()));
    return result.has_value() ? result->next_interval_days : uint16_t{0};
}

/* ---- Snapshot ---- */

StudySnapshot StudySession::export_snapshot() const noexcept {
    StudySnapshot snap{};
    snap.deck_id  = selected_deck_id_;
    snap.revealed = revealed_ ? 1u : 0u;
    if (const StudyCard *card = current_card(); card != nullptr) { snap.current_card_id = card->record.card_id; }
    return snap;
}

bool StudySession::restore_snapshot(const StudySnapshot &snapshot) noexcept {
    if (!select_deck(snapshot.deck_id)) { return false; }

    if (snapshot.current_card_id != 0u) {
        for (uint16_t i = 0u; i < due_count_; ++i) {
            if (cards_[due_queue_[i]].record.card_id == snapshot.current_card_id) {
                const uint8_t target = due_queue_[i];
                for (uint16_t j = i; j > 0u; --j) { due_queue_[j] = due_queue_[j - 1u]; }
                due_queue_[0] = target;
                break;
            }
        }
    }

    revealed_ = (snapshot.revealed != 0u) && (due_count_ > 0u);
    return true;
}

void StudySession::rebuild_due_counts(uint32_t now_s) noexcept {
    deck_due_counts_.fill(0u);
    for (size_t i = 0u; i < card_count_; ++i) {
        if (cards_[i].due_at_s > now_s) { continue; }
        const int deck_idx = find_deck_index(cards_[i].record.deck_id);
        if (deck_idx >= 0) { ++deck_due_counts_[static_cast<size_t>(deck_idx)]; }
    }
}

void StudySession::rebuild_due_queue(uint32_t now_s) noexcept {
    due_count_ = 0u;
    for (size_t i = 0u; i < card_count_; ++i) {
        if (cards_[i].record.deck_id == selected_deck_id_ && cards_[i].due_at_s <= now_s) {
            due_queue_[due_count_++] = static_cast<uint8_t>(i);
        }
    }
}

int StudySession::find_deck_index(uint32_t deck_id) const noexcept {
    for (size_t i = 0u; i < deck_count_; ++i) {
        if (decks_[i].deck_id == deck_id) { return static_cast<int>(i); }
    }
    return -1;
}

int StudySession::find_card_index(uint64_t card_id) const noexcept {
    for (size_t i = 0u; i < card_count_; ++i) {
        if (cards_[i].record.card_id == card_id) { return static_cast<int>(i); }
    }
    return -1;
}

} // namespace ink
