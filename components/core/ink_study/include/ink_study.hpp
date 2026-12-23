/* Design: docs/design/data-and-sync.md */
#pragma once

/*
 * Pure C++23 study session engine combining ink_fsrs and ink_record with static
 * pools and zero heap allocation. Storage and clock are injected via interfaces
 * so host tests can exercise replay, durability, and snapshots deterministically.
 */
#include "ink_fsrs.hpp"
#include "ink_record.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <type_traits>

namespace ink {

/* ---- Pool limits ---- */

inline constexpr size_t kStudyMaxDecks = 4u;
inline constexpr size_t kStudyMaxCards = 32u;

/* ---- Injected interfaces ---- */

/** Clock interface injected by the platform shell or host tests. It must keep counting through deep sleep. */
class StudyClock {
  public:
    virtual ~StudyClock() = default;

    /**
     * @brief Return the current Unix time in seconds.
     * @par Called from
     * StudySession::reload and StudySession::rate.
     * @return Unix timestamp in seconds; while the clock is untrusted, seconds that only move forward.
     */
    [[nodiscard]] virtual uint32_t now_seconds() const noexcept = 0;

    /**
     * @brief Move an untrusted clock forward to a time known to have passed; the clock stays untrusted.
     * @par Called from
     * StudySession::reload, after power loss set the clock back.
     * @param now_s Later than now_seconds(), in seconds.
     */
    virtual void advance_to(uint32_t now_s) noexcept = 0;

    /**
     * @brief Report whether the current wall clock is trusted.
     * @par Called from
     * StudySession::rate when tagging review record flags.
     * @retval true Clock is valid.
     * @retval false Clock may be invalid after power loss; records get kRecordFlagClockUntrusted.
     */
    [[nodiscard]] virtual bool time_trusted() const noexcept {
        return true;
    }
};

/** Persistent storage interface injected by the platform shell or host tests. */
class StudyStorage {
  public:
    virtual ~StudyStorage() = default;

    /**
     * @brief Load deck records into the caller-supplied span.
     * @par Called from
     * StudySession::reload.
     * @return Number of decks written to out.
     */
    [[nodiscard]] virtual size_t load_decks(std::span<DeckRecord> out) noexcept = 0;

    /**
     * @brief Load card records into the caller-supplied span.
     * @par Called from
     * StudySession::reload.
     * @return Number of cards written to out.
     */
    [[nodiscard]] virtual size_t load_cards(std::span<CardRecord> out) noexcept = 0;

    /** Receives one review; `context` is the pointer given to for_each_review(). */
    using ReviewCallback = void (*)(void *context, const ReviewRecord &review);

    /**
     * @brief Read the whole review log and hand each record to the callback, in log order.
     * @par Called from
     * StudySession::reload.
     * @param on_review Called on the caller's task for every valid record.
     * @param context Passed to on_review unchanged.
     */
    virtual void for_each_review(ReviewCallback on_review, void *context) noexcept = 0;

    /**
     * @brief Append one review record to persistent storage.
     * @par Called from
     * StudySession::rate before committing the in-memory state transition.
     * @retval true Review record was persisted.
     * @retval false Persistence failed; caller keeps prior in-memory state.
     */
    [[nodiscard]] virtual bool append_review(const ReviewRecord &review) noexcept = 0;

    /**
     * @brief Load the time saved by save_last_time().
     * @par Called from
     * StudySession::reload.
     * @return Time in seconds, or 0 if none was saved.
     */
    [[nodiscard]] virtual uint32_t load_last_time() noexcept = 0;

    /**
     * @brief Save the current time, so the clock can continue from it after power loss.
     * @par Called from
     * StudySession::reload.
     * @retval true Time was persisted.
     * @retval false Persistence failed; the previous saved time is kept.
     */
    [[nodiscard]] virtual bool save_last_time(uint32_t now_s) noexcept = 0;
};

/* ---- Session state structs ---- */

/** Card record paired with its replayed FSRS state and due timestamp. */
struct StudyCard {
    CardRecord record{};
    FsrsCard   fsrs{};
    uint32_t   due_at_s       = 0; /**< Unix seconds when card becomes due; 0 means due now */
    uint32_t   last_review_s  = 0; /**< Unix seconds of the most recent review; 0 if unreviewed */
    uint32_t   last_device_id = 0; /**< device of the review last replayed */
    uint32_t   last_seq       = 0; /**< sequence number of the review last replayed */
};

/** Cards of one deck: all of them, then those due now by what the learner has to do. */
struct DeckCounts {
    uint16_t total    = 0;
    uint16_t fresh    = 0; /**< due, never rated */
    uint16_t learning = 0; /**< due, still being learned or learned again */
    uint16_t review   = 0; /**< due, known before */
};

/** The latest day with reviews. */
struct StudyDay {
    uint16_t reviewed    = 0; /**< ratings given that day; 0 = never studied */
    uint16_t remembered  = 0; /**< of them, not Again */
    uint32_t last_time_s = 0; /**< time of the last one, Unix seconds */
    uint32_t days_ago    = 0; /**< 0 = today */
};

/** Compact snapshot saved across sleep cycles in RTC memory. */
struct StudySnapshot {
    uint64_t               current_card_id = 0;
    uint32_t               deck_id         = 0;
    uint8_t                revealed        = 0; /**< non-zero when the answer side is visible */
    std::array<uint8_t, 3> reserved{};
};

static_assert(std::is_trivially_copyable_v<StudySnapshot> && sizeof(StudySnapshot) == 16);

/**
 * @brief Write how long ago the last cards were studied and how many, or that nothing was studied yet.
 * @par Called from
 * Main task (Home, Flashcard).
 * @param out At least 48 bytes; always terminated.
 */
void study_day_text(const StudyDay &day, std::span<char> out) noexcept;

/* ---- Study session ---- */

/** Pure C++23 study session holding static deck, card, and replay pools. */
class StudySession {
  public:
    /**
     * @brief Construct a study session bound to storage and clock interfaces.
     * @par Called from
     * App boot or host tests.
     * @param storage Storage backend whose lifetime must exceed this session.
     * @param clock Clock source whose lifetime must exceed this session.
     * @param device_id Device identifier written to newly created ReviewRecord entries.
     */
    explicit StudySession(StudyStorage &storage, StudyClock &clock, uint32_t device_id = 1u) noexcept;

    /**
     * @brief Reload decks, cards, and review log from storage and rebuild due queues.
     * @par Called from
     * Boot, sync completion, or host tests.
     */
    void reload() noexcept;

    /**
     * @brief Return the number of active loaded decks.
     * @par Called from
     * Main task or host tests.
     * @return Count of active decks in [0, kStudyMaxDecks].
     */
    [[nodiscard]] size_t deck_count() const noexcept;

    /**
     * @brief Return the active deck at index.
     * @par Called from
     * Main task or host tests.
     * @return Pointer to deck record, or nullptr if index is out of range.
     */
    [[nodiscard]] const DeckRecord *deck_at(size_t index) const noexcept;

    /**
     * @brief Return the currently selected deck identifier.
     * @par Called from
     * Main task or host tests.
     * @return Selected deck_id, or 0 if no deck is loaded.
     */
    [[nodiscard]] uint32_t selected_deck_id() const noexcept;

    /**
     * @brief Switch the active deck and rebuild its due queue.
     * @par Called from
     * Main task or host tests.
     * @retval true Deck exists and is now selected; revealed is cleared.
     * @retval false deck_id was not found; current selection is unchanged.
     */
    [[nodiscard]] bool select_deck(uint32_t deck_id) noexcept;

    /**
     * @brief Return the number of due cards in the currently selected deck.
     * @par Called from
     * Main task or host tests.
     * @return Due card count for the selected deck.
     */
    [[nodiscard]] uint16_t due_count() const noexcept;

    /**
     * @brief Return the cached due count for a specific deck without altering active state.
     * @par Called from
     * Main task or host tests.
     * @return Due card count for deck_id, or 0 if not found.
     */
    [[nodiscard]] uint16_t due_count_for_deck(uint32_t deck_id) noexcept;

    /**
     * @brief Return the cached total due count across all active decks.
     * @par Called from
     * Main task or host tests.
     * @return Sum of due cards across all active decks.
     */
    [[nodiscard]] uint16_t total_due_count() noexcept;

    /**
     * @brief Return the card at the front of the active due queue.
     * @par Called from
     * Main task or host tests.
     * @return Pointer to the current due card, or nullptr if the due queue is empty.
     */
    [[nodiscard]] const StudyCard *current_card() const noexcept;

    /**
     * @brief Report whether the current card answer side is revealed.
     * @par Called from
     * Main task or host tests.
     * @retval true Answer side is revealed.
     * @retval false Only the prompt side is shown.
     */
    [[nodiscard]] bool is_revealed() const noexcept;

    /**
     * @brief Mark the current card answer side as revealed when a due card exists.
     * @par Called from
     * Main task or host tests.
     */
    void reveal() noexcept;

    /**
     * @brief Rate the current card, persist the review log entry, and advance the due queue.
     * @par Called from
     * Main task or host tests.
     * @return FSRS transition result, or FsrsError::InvalidArgument if no card is due, rating is invalid, or storage append failed.
     */
    [[nodiscard]] std::expected<FsrsResult, FsrsError> rate(FsrsRating rating) noexcept;

    /**
     * @brief Count the cards of a deck. All zeros if deck_id is not found.
     * @par Called from
     * Main task or host tests.
     */
    [[nodiscard]] DeckCounts counts_for_deck(uint32_t deck_id) const noexcept;

    /**
     * @brief Count the cards of every deck that will be due a day from now, those due already included.
     * @par Called from
     * Main task or host tests.
     */
    [[nodiscard]] uint16_t tomorrow_count() const noexcept;

    /**
     * @brief Return the numbers of the latest day with reviews.
     * @par Called from
     * Main task or host tests.
     */
    [[nodiscard]] StudyDay last_day() const noexcept;

    /**
     * @brief Return the card last rated Again or Hard; the sleep screen shows it.
     * @par Called from
     * Main task or host tests.
     * @return Valid until the next reload(); nullptr if there is none.
     */
    [[nodiscard]] const StudyCard *hard_card() const noexcept;

    /**
     * @brief Tell when the current card would come back for a rating, without rating it.
     * @par Called from
     * Main task or host tests.
     * @return Days; 0 = again in this session, or no card is due.
     */
    [[nodiscard]] uint16_t preview_days(FsrsRating rating) const noexcept;

    /**
     * @brief Capture the active deck, front card, and reveal flag into a compact snapshot.
     * @par Called from
     * Before deep sleep or host tests.
     * @return Snapshot value suitable for RTC memory storage.
     */
    [[nodiscard]] StudySnapshot export_snapshot() const noexcept;

    /**
     * @brief Restore the active deck, front card position, and reveal flag from a snapshot.
     * @par Called from
     * After wake or host tests.
     * @retval true Snapshot deck was found and state restored.
     * @retval false Snapshot deck was not found.
     */
    [[nodiscard]] bool restore_snapshot(const StudySnapshot &snapshot) noexcept;

  private:
    void                   load_decks() noexcept;
    void                   load_cards() noexcept;
    void                   replay_reviews() noexcept;
    void                   apply_review(const ReviewRecord &review) noexcept;
    void                   note_review(const ReviewRecord &review) noexcept;
    void                   catch_up_clock() noexcept;
    void                   select_deck_or_first(uint32_t deck_id) noexcept;
    void                   rebuild_due_counts(uint32_t now_s) noexcept;
    void                   rebuild_due_queue(uint32_t now_s) noexcept;
    [[nodiscard]] uint16_t elapsed_days(const StudyCard &card, uint32_t now_s) const noexcept;
    [[nodiscard]] int      find_deck_index(uint32_t deck_id) const noexcept;
    [[nodiscard]] int      find_card_index(uint64_t card_id) const noexcept;

    StudyStorage &storage_;
    StudyClock   &clock_;
    uint32_t      device_id_        = 1u;
    uint32_t      next_seq_         = 1u;
    uint32_t      newest_review_s_  = 0u;
    uint32_t      selected_deck_id_ = 0u;
    bool          revealed_         = false;
    StudyDay      last_day_{};          /* days_ago is computed when asked for */
    uint64_t      hard_card_id_   = 0u; /* card last rated Again or Hard, and when */
    uint32_t      hard_card_at_s_ = 0u;

    size_t                                 deck_count_ = 0u;
    std::array<DeckRecord, kStudyMaxDecks> decks_{};
    std::array<uint16_t, kStudyMaxDecks>   deck_due_counts_{};

    size_t                                card_count_ = 0u;
    std::array<StudyCard, kStudyMaxCards> cards_{};

    uint16_t                            due_count_ = 0u;
    std::array<uint8_t, kStudyMaxCards> due_queue_{};

    std::array<CardRecord, kStudyMaxCards> stored_cards_{}; /* buffer of load_cards(): too large for a task stack */
};

} // namespace ink
