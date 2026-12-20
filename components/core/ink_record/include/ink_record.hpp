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
#include <type_traits>

namespace ink {

/* ---- Wire format constants ---- */

inline constexpr uint32_t kRecordMagic         = 0x524B4E49u; /**< "INKR" in little-endian bytes */
inline constexpr uint16_t kRecordVersion       = 1u;
inline constexpr size_t   kRecordHeaderBytes   = 12u; /**< magic(4) + version(2) + kind(1) + flags(1) + payload_len(4) */
inline constexpr size_t   kRecordCrcBytes      = 4u;  /**< trailing IEEE 802.3 CRC32 */
inline constexpr size_t   kRecordFrameOverhead = kRecordHeaderBytes + kRecordCrcBytes;

inline constexpr size_t kDeckNameMaxBytes  = 32u;
inline constexpr size_t kCardFrontMaxBytes = 96u;
inline constexpr size_t kCardBackMaxBytes  = 128u;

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

/** Fixed-layout flashcard content record. */
struct CardRecord {
    uint64_t                             card_id      = 0;
    uint32_t                             deck_id      = 0;
    uint32_t                             updated_at_s = 0; /**< Unix seconds */
    uint32_t                             device_id    = 0; /**< tie-breaker when timestamps match */
    uint8_t                              flags        = 0;
    uint8_t                              front_len    = 0; /**< UTF-8 bytes valid in front */
    uint8_t                              back_len     = 0; /**< UTF-8 bytes valid in back */
    uint8_t                              reserved     = 0;
    std::array<char, kCardFrontMaxBytes> front{};
    std::array<char, kCardBackMaxBytes>  back{};
};

static_assert(std::is_trivially_copyable_v<CardRecord> && sizeof(CardRecord) == 248);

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
 * @brief Encode a CardRecord into a CRC-protected binary frame.
 * @par Called from
 * Storage writers or host tests.
 * @param card Record to encode; front_len and back_len must fit their maximums.
 * @param out Destination buffer.
 * @return Number of bytes written to out, or RecordError on invalid input or small buffer.
 */
[[nodiscard]] std::expected<size_t, RecordError> encode_card(const CardRecord &card, std::span<uint8_t> out) noexcept;

/**
 * @brief Decode and verify a framed CardRecord.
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
