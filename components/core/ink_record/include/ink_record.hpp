/* Design: docs/design/data-and-sync.md */
#pragma once

/*
 * Pure C++23 binary record codec with IEEE 802.3 CRC32 framing for decks, cards,
 * and append-only review logs. Includes nothing from ESP-IDF or FreeRTOS and
 * uses zero heap allocation.
 */
#include <array>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <span>
#include <string_view>
#include <type_traits>

namespace ink {

/* ---- Wire format constants ---- */

inline constexpr uint32_t kRecordMagic         = 0x524B4E49u; /**< "INKR" in little-endian bytes */
inline constexpr uint16_t kRecordVersion       = 1u;          /**< decks, reviews, and cards of older firmware */
inline constexpr uint16_t kCardRecordVersion   = 2u;          /**< cards written now; version 1 is still read */
inline constexpr size_t   kRecordHeaderBytes   = 12u;         /**< magic(4) + version(2) + kind(1) + flags(1) + payload_len(4) */
inline constexpr size_t   kRecordCrcBytes      = 4u;          /**< trailing IEEE 802.3 CRC32 */
inline constexpr size_t   kRecordFrameOverhead = kRecordHeaderBytes + kRecordCrcBytes;

inline constexpr size_t kDeckNameMaxBytes = 32u;
inline constexpr size_t kCardTextMaxBytes = 640u; /**< all fields of one card together, UTF-8 */

inline constexpr uint8_t kRecordFlagDeleted        = 1u << 0; /**< tombstone marker */
inline constexpr uint8_t kRecordFlagClockUntrusted = 1u << 1; /**< recorded while RTC time was untrusted */

/* ---- Errors and kinds ---- */

/** Errors returned by record framing and codec functions. */
enum class RecordError : uint8_t {
    Ok = 0,
    InvalidArgument,
    BufferTooSmall,
    BadMagic,
    UnsupportedVersion,
    BadKind,
    BadLength,
    BadCrc,
};

/** Record payload type stored in the frame header.
 * NOTE: values are stored in flash; append only. */
enum class RecordKind : uint8_t {
    Card   = 1,
    Review = 2,
    Deck   = 3,
};

/* ---- Record structs ---- */

/** Fixed-layout deck metadata record. */
struct DeckRecord {
    uint32_t                            deck_id      = 0;
    uint32_t                            updated_at_s = 0; /**< Unix seconds */
    uint8_t                             flags        = 0;
    uint8_t                             name_len     = 0; /**< UTF-8 bytes valid in name */
    std::array<uint8_t, 2>              reserved{};
    std::array<char, kDeckNameMaxBytes> name{};
};

static_assert(std::is_trivially_copyable_v<DeckRecord> && sizeof(DeckRecord) == 44);

/** What a card teaches; decides which screen shows it. NOTE: stored in flash; append only. */
enum class CardKind : uint8_t {
    Basic   = 0, /**< prompt and answer; every card of record version 1 */
    Word    = 1, /**< word, pronunciation, meaning, example, note */
    Concept = 2, /**< term, question, answer in one or more paragraphs */
};

/** Text fields of a card. NOTE: stored order in flash; append only. */
enum class CardField : uint8_t {
    Term = 0, /**< prompt, word or concept; U+00AD marks where a long word may be broken */
    Detail,   /**< Word: part of speech and pronunciation. Concept: the question */
    Body,     /**< answer or meaning; '\n' starts a new paragraph */
    Example,  /**< Word only */
    Note,     /**< Word only; left out when it does not fit the screen */
    Count,
};

inline constexpr size_t kCardFieldCount = static_cast<size_t>(CardField::Count);

/** Flashcard content. The fields share one text buffer, one after the other, so a long answer may use the room a short word
 * leaves. Read them with card_text(), write them with card_set_texts(). */
struct CardRecord {
    uint64_t                              card_id      = 0;
    uint32_t                              deck_id      = 0;
    uint32_t                              updated_at_s = 0; /**< Unix seconds */
    uint32_t                              device_id    = 0; /**< tie-breaker when timestamps match */
    uint8_t                               flags        = 0;
    CardKind                              kind         = CardKind::Basic;
    std::array<uint16_t, kCardFieldCount> lengths{}; /**< bytes of each field, in CardField order */
    std::array<char, kCardTextMaxBytes>   text{};
};

static_assert(std::is_trivially_copyable_v<CardRecord> && sizeof(CardRecord) == 672);

/** @brief Read one field. @return One field of a card, not terminated; empty when the card has none. Valid as long as `card`. */
[[nodiscard]] std::string_view card_text(const CardRecord &card, CardField field) noexcept;

/**
 * @brief Replace all fields of a card.
 * @return False, with the card unchanged, when the fields together exceed kCardTextMaxBytes.
 */
[[nodiscard]] bool card_set_texts(CardRecord &card, const std::array<std::string_view, kCardFieldCount> &texts) noexcept;

/** Fixed-layout append-only review log record. */
struct ReviewRecord {
    uint64_t card_id            = 0;
    uint32_t reviewed_at_s      = 0; /**< Unix seconds */
    uint32_t device_id          = 0; /**< originating device identifier */
    uint32_t seq                = 0; /**< monotonic per-device sequence number */
    uint16_t elapsed_days       = 0;
    uint16_t next_interval_days = 0;
    uint8_t  rating             = 0; /**< FsrsRating wire value */
    uint8_t  flags              = 0;
    uint16_t reps               = 0;
    float    stability          = 0.0f;
    float    difficulty         = 0.0f;
    uint16_t lapses             = 0;
    uint8_t  state              = 0; /**< FsrsState wire value */
    uint8_t  reserved           = 0;
};

static_assert(std::is_trivially_copyable_v<ReviewRecord> && sizeof(ReviewRecord) == 40);

inline constexpr size_t kCardFrameMaxBytes = kRecordFrameOverhead + 32u + kCardTextMaxBytes; /**< buffer for any card frame */

/* ---- Framing and CRC ---- */

/**
 * @brief Compute IEEE 802.3 CRC32 matching esp_rom_crc32_le(0, data, len).
 * @par Called from
 * Codec functions, storage layers, or host tests.
 * @param bytes Input byte span.
 * @return 32-bit CRC checksum.
 */
[[nodiscard]] uint32_t record_crc32(std::span<const uint8_t> bytes) noexcept;

/**
 * @brief Inspect the frame header and return total frame size including overhead.
 * @par Called from
 * Sequential log scanners, decoders, or host tests.
 * @param stream Buffer starting at the beginning of a framed record.
 * @return Total frame bytes (header + payload + CRC), or RecordError on invalid header.
 */
[[nodiscard]] std::expected<size_t, RecordError> record_frame_size(std::span<const uint8_t> stream) noexcept;

/* ---- Deck codec ---- */

/**
 * @brief Encode a DeckRecord into a CRC-protected binary frame.
 * @par Called from
 * Storage writers or host tests.
 * @param deck Record to encode; name_len must be <= kDeckNameMaxBytes.
 * @param out Destination buffer.
 * @return Number of bytes written to out, or RecordError on invalid input or small buffer.
 */
[[nodiscard]] std::expected<size_t, RecordError> encode_deck(const DeckRecord &deck, std::span<uint8_t> out) noexcept;

/**
 * @brief Decode and verify a framed DeckRecord.
 * @par Called from
 * Storage readers or host tests.
 * @param in Buffer starting at a framed deck record.
 * @return Decoded DeckRecord, or RecordError on framing, length, or CRC failure.
 */
[[nodiscard]] std::expected<DeckRecord, RecordError> decode_deck(std::span<const uint8_t> in) noexcept;

/* ---- Card codec ---- */

/**
 * @brief Encode a CardRecord into a CRC-protected binary frame of version kCardRecordVersion; only the text in use is
 *        written, so the frame length varies.
 * @par Called from
 * Storage writers or host tests.
 * @param card Record to encode; its lengths must fit kCardTextMaxBytes.
 * @param out Destination buffer.
 * @return Number of bytes written to out, or RecordError on invalid input or small buffer.
 */
[[nodiscard]] std::expected<size_t, RecordError> encode_card(const CardRecord &card, std::span<uint8_t> out) noexcept;

/**
 * @brief Decode and verify a framed CardRecord, of version 2 or 1. Front and back of version 1 become Term and Body.
 * @par Called from
 * Storage readers or host tests.
 * @param in Buffer starting at a framed card record.
 * @return Decoded CardRecord, or RecordError on framing, length, or CRC failure.
 */
[[nodiscard]] std::expected<CardRecord, RecordError> decode_card(std::span<const uint8_t> in) noexcept;

/* ---- Review codec ---- */

/**
 * @brief Encode a ReviewRecord into a CRC-protected binary frame.
 * @par Called from
 * Storage writers or host tests.
 * @param review Record to encode.
 * @param out Destination buffer.
 * @return Number of bytes written to out, or RecordError on small buffer.
 */
[[nodiscard]] std::expected<size_t, RecordError> encode_review(const ReviewRecord &review, std::span<uint8_t> out) noexcept;

/**
 * @brief Decode and verify a framed ReviewRecord.
 * @par Called from
 * Storage readers or host tests.
 * @param in Buffer starting at a framed review record.
 * @return Decoded ReviewRecord, or RecordError on framing, length, or CRC failure.
 */
[[nodiscard]] std::expected<ReviewRecord, RecordError> decode_review(std::span<const uint8_t> in) noexcept;

} // namespace ink
