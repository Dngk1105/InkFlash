/* Design: docs/design/data-and-sync.md */
#include "ink_record.hpp"

#include <bit>
#include <cstring>

namespace ink {
namespace {

constexpr size_t kDeckPayloadBytes   = 44u;
constexpr size_t kReviewPayloadBytes = 40u;

/* Card, version 2: ids and times (20), flags, kind, five lengths (10), then the text. */
constexpr size_t kCardLengthsAt = 22u;
constexpr size_t kCardTextAt    = 32u;
static_assert(kCardLengthsAt + kCardFieldCount * sizeof(uint16_t) == kCardTextAt);
static_assert(kRecordFrameOverhead + kCardTextAt + kCardTextMaxBytes == kCardFrameMaxBytes);

/* Card, version 1: ids and times (20), flags, two lengths, one unused byte, front and back at fixed places. */
constexpr size_t kCardV1FrontAt       = 24u;
constexpr size_t kCardV1FrontMaxBytes = 96u;
constexpr size_t kCardV1BackMaxBytes  = 128u;
constexpr size_t kCardV1PayloadBytes  = kCardV1FrontAt + kCardV1FrontMaxBytes + kCardV1BackMaxBytes;

/* ---- Little-endian helpers ---- */

void write_u16_le(uint8_t *dst, uint16_t value) noexcept {
    dst[0] = static_cast<uint8_t>(value & 0xFFu);
    dst[1] = static_cast<uint8_t>((value >> 8) & 0xFFu);
}

void write_u32_le(uint8_t *dst, uint32_t value) noexcept {
    dst[0] = static_cast<uint8_t>(value & 0xFFu);
    dst[1] = static_cast<uint8_t>((value >> 8) & 0xFFu);
    dst[2] = static_cast<uint8_t>((value >> 16) & 0xFFu);
    dst[3] = static_cast<uint8_t>((value >> 24) & 0xFFu);
}

void write_u64_le(uint8_t *dst, uint64_t value) noexcept {
    write_u32_le(dst, static_cast<uint32_t>(value & 0xFFFFFFFFu));
    write_u32_le(dst + 4, static_cast<uint32_t>(value >> 32));
}

void write_f32_le(uint8_t *dst, float value) noexcept {
    write_u32_le(dst, std::bit_cast<uint32_t>(value));
}

[[nodiscard]] uint16_t read_u16_le(const uint8_t *src) noexcept {
    return static_cast<uint16_t>(static_cast<uint16_t>(src[0]) | (static_cast<uint16_t>(src[1]) << 8));
}

[[nodiscard]] uint32_t read_u32_le(const uint8_t *src) noexcept {
    return static_cast<uint32_t>(src[0])
        | (static_cast<uint32_t>(src[1]) << 8)
        | (static_cast<uint32_t>(src[2]) << 16)
        | (static_cast<uint32_t>(src[3]) << 24);
}

[[nodiscard]] uint64_t read_u64_le(const uint8_t *src) noexcept {
    return static_cast<uint64_t>(read_u32_le(src)) | (static_cast<uint64_t>(read_u32_le(src + 4)) << 32);
}

[[nodiscard]] float read_f32_le(const uint8_t *src) noexcept {
    return std::bit_cast<float>(read_u32_le(src));
}

/* ---- Frame helpers ---- */

void write_header(uint8_t *dst, RecordKind kind, uint8_t flags, uint32_t payload_len) noexcept {
    write_u32_le(dst + 0, kRecordMagic);
    write_u16_le(dst + 4, kind == RecordKind::Card ? kCardRecordVersion : kRecordVersion);
    dst[6] = static_cast<uint8_t>(kind);
    dst[7] = flags;
    write_u32_le(dst + 8, payload_len);
}

[[nodiscard]] size_t finalize_frame(std::span<uint8_t> out, RecordKind kind, uint8_t flags, size_t payload_len) noexcept {
    write_header(out.data(), kind, flags, static_cast<uint32_t>(payload_len));
    const size_t   crc_offset = kRecordHeaderBytes + payload_len;
    const uint32_t crc        = record_crc32(out.subspan(0, crc_offset));
    write_u32_le(out.data() + crc_offset, crc);
    return crc_offset + kRecordCrcBytes;
}

/* Checks the payload length the header claims, for the kind and version it names. */
[[nodiscard]] RecordError check_payload_len(RecordKind kind, uint16_t version, uint32_t payload_len) noexcept {
    if (kind == RecordKind::Card && version == kCardRecordVersion) {
        return payload_len >= kCardTextAt && payload_len <= kCardTextAt + kCardTextMaxBytes ? RecordError::Ok : RecordError::BadLength;
    }
    if (version != kRecordVersion) { return RecordError::UnsupportedVersion; }
    size_t expected = 0u;
    switch (kind) {
        case RecordKind::Card:
            expected = kCardV1PayloadBytes;
            break;
        case RecordKind::Review:
            expected = kReviewPayloadBytes;
            break;
        case RecordKind::Deck:
            expected = kDeckPayloadBytes;
            break;
        default:
            return RecordError::BadKind;
    }
    return payload_len == expected ? RecordError::Ok : RecordError::BadLength;
}

[[nodiscard]] std::expected<std::span<const uint8_t>, RecordError> verify_frame(std::span<const uint8_t> in,
                                                                                RecordKind               expected_kind) noexcept {
    const auto frame_sz = record_frame_size(in);
    if (!frame_sz.has_value()) { return std::unexpected(frame_sz.error()); }
    if (in[6] != static_cast<uint8_t>(expected_kind)) { return std::unexpected(RecordError::BadKind); }
    if (in.size() < *frame_sz) { return std::unexpected(RecordError::BufferTooSmall); }

    const size_t   crc_offset = *frame_sz - kRecordCrcBytes;
    const uint32_t expected   = read_u32_le(in.data() + crc_offset);
    const uint32_t actual     = record_crc32(in.subspan(0, crc_offset));
    if (actual != expected) { return std::unexpected(RecordError::BadCrc); }
    return in.subspan(kRecordHeaderBytes, crc_offset - kRecordHeaderBytes);
}

/* 16-entry nibble lookup table for IEEE 802.3 reflected polynomial 0xEDB88320. */
constexpr std::array<uint32_t, 16> kCrc32NibbleTable{
    0x00000000u, 0x1DB71064u, 0x3B6E20C8u, 0x26D930ACu, 0x76DC4190u, 0x6B6B51F4u, 0x4DB26158u, 0x5005713Cu,
    0xEDB88320u, 0xF00F9344u, 0xD6D6A3E8u, 0xCB61B38Cu, 0x9B64C2B0u, 0x86D3D2D4u, 0xA00AE278u, 0xBDBDF21Cu,
};

} // namespace

/* ---- Public API ---- */

uint32_t record_crc32(std::span<const uint8_t> bytes) noexcept {
    uint32_t crc = 0xFFFFFFFFu;
    for (const uint8_t b : bytes) {
        crc ^= b;
        crc = (crc >> 4) ^ kCrc32NibbleTable[crc & 0x0Fu];
        crc = (crc >> 4) ^ kCrc32NibbleTable[crc & 0x0Fu];
    }
    return ~crc;
}

std::expected<size_t, RecordError> record_frame_size(std::span<const uint8_t> stream) noexcept {
    if (stream.size() < kRecordHeaderBytes) { return std::unexpected(RecordError::BufferTooSmall); }
    if (read_u32_le(stream.data()) != kRecordMagic) { return std::unexpected(RecordError::BadMagic); }

    const uint32_t    payload_len = read_u32_le(stream.data() + 8);
    const RecordError error       = check_payload_len(static_cast<RecordKind>(stream[6]), read_u16_le(stream.data() + 4), payload_len);
    if (error != RecordError::Ok) { return std::unexpected(error); }
    return kRecordFrameOverhead + static_cast<size_t>(payload_len);
}

/* ---- Cards ---- */

std::string_view card_text(const CardRecord &card, CardField field) noexcept {
    size_t start = 0u;
    for (size_t i = 0u; i < static_cast<size_t>(field); i++) { start += card.lengths[i]; }
    return {card.text.data() + start, card.lengths[static_cast<size_t>(field)]};
}

bool card_set_texts(CardRecord &card, const std::array<std::string_view, kCardFieldCount> &texts) noexcept {
    size_t total = 0u;
    for (const std::string_view text : texts) { total += text.size(); }
    if (total > kCardTextMaxBytes) { return false; }

    card.text.fill('\0');
    size_t at = 0u;
    for (size_t i = 0u; i < texts.size(); i++) {
        card.lengths[i] = static_cast<uint16_t>(texts[i].size());
        if (!texts[i].empty()) { std::memcpy(card.text.data() + at, texts[i].data(), texts[i].size()); }
        at += texts[i].size();
    }
    return true;
}

namespace {

/* Bytes of text in use; more than kCardTextMaxBytes for a record whose lengths are wrong. */
[[nodiscard]] size_t card_text_bytes(const CardRecord &card) noexcept {
    size_t total = 0u;
    for (const uint16_t length : card.lengths) { total += length; }
    return total;
}

[[nodiscard]] bool decode_card_v1(const uint8_t *p, CardRecord &card) noexcept {
    const size_t front_len = p[21];
    const size_t back_len  = p[22];
    if (front_len > kCardV1FrontMaxBytes || back_len > kCardV1BackMaxBytes) { return false; }
    const auto *front = reinterpret_cast<const char *>(p + kCardV1FrontAt);
    return card_set_texts(card,
                          {
                              std::string_view{front, front_len},
                              {},
                              std::string_view{front + kCardV1FrontMaxBytes, back_len},
                              {},
                              {}
    });
}

[[nodiscard]] bool decode_card_v2(std::span<const uint8_t> payload, CardRecord &card) noexcept {
    card.kind = static_cast<CardKind>(payload[21]);
    for (size_t i = 0u; i < card.lengths.size(); i++) { card.lengths[i] = read_u16_le(payload.data() + kCardLengthsAt + 2u * i); }
    const size_t text_len = card_text_bytes(card);
    if (card.kind > CardKind::Concept || kCardTextAt + text_len != payload.size()) { return false; }
    std::memcpy(card.text.data(), payload.data() + kCardTextAt, text_len);
    return true;
}

} // namespace

/* ---- Codecs ---- */

std::expected<size_t, RecordError> encode_deck(const DeckRecord &deck, std::span<uint8_t> out) noexcept {
    if (deck.name_len > kDeckNameMaxBytes) { return std::unexpected(RecordError::InvalidArgument); }
    if (out.size() < kRecordFrameOverhead + kDeckPayloadBytes) { return std::unexpected(RecordError::BufferTooSmall); }

    uint8_t *p = out.data() + kRecordHeaderBytes;
    write_u32_le(p + 0, deck.deck_id);
    write_u32_le(p + 4, deck.updated_at_s);
    p[8]  = deck.flags;
    p[9]  = deck.name_len;
    p[10] = 0u;
    p[11] = 0u;
    std::memset(p + 12, 0, kDeckNameMaxBytes);
    if (deck.name_len > 0u) { std::memcpy(p + 12, deck.name.data(), deck.name_len); }

    return finalize_frame(out, RecordKind::Deck, deck.flags, kDeckPayloadBytes);
}

std::expected<DeckRecord, RecordError> decode_deck(std::span<const uint8_t> in) noexcept {
    const auto payload = verify_frame(in, RecordKind::Deck);
    if (!payload.has_value()) { return std::unexpected(payload.error()); }

    const uint8_t *p = payload->data();
    DeckRecord     deck{};
    deck.deck_id      = read_u32_le(p + 0);
    deck.updated_at_s = read_u32_le(p + 4);
    deck.flags        = p[8];
    deck.name_len     = p[9];
    if (deck.name_len > kDeckNameMaxBytes) { return std::unexpected(RecordError::BadLength); }
    if (deck.name_len > 0u) { std::memcpy(deck.name.data(), p + 12, deck.name_len); }
    return deck;
}

std::expected<size_t, RecordError> encode_card(const CardRecord &card, std::span<uint8_t> out) noexcept {
    const size_t text_len = card_text_bytes(card);
    if (text_len > kCardTextMaxBytes || card.kind > CardKind::Concept) { return std::unexpected(RecordError::InvalidArgument); }
    if (out.size() < kRecordFrameOverhead + kCardTextAt + text_len) { return std::unexpected(RecordError::BufferTooSmall); }

    uint8_t *p = out.data() + kRecordHeaderBytes;
    write_u64_le(p + 0, card.card_id);
    write_u32_le(p + 8, card.deck_id);
    write_u32_le(p + 12, card.updated_at_s);
    write_u32_le(p + 16, card.device_id);
    p[20] = card.flags;
    p[21] = static_cast<uint8_t>(card.kind);
    for (size_t i = 0u; i < card.lengths.size(); i++) { write_u16_le(p + kCardLengthsAt + 2u * i, card.lengths[i]); }
    std::memcpy(p + kCardTextAt, card.text.data(), text_len);

    return finalize_frame(out, RecordKind::Card, card.flags, kCardTextAt + text_len);
}

std::expected<CardRecord, RecordError> decode_card(std::span<const uint8_t> in) noexcept {
    const auto payload = verify_frame(in, RecordKind::Card);
    if (!payload.has_value()) { return std::unexpected(payload.error()); }

    const uint8_t *p = payload->data();
    CardRecord     card{};
    card.card_id      = read_u64_le(p + 0);
    card.deck_id      = read_u32_le(p + 8);
    card.updated_at_s = read_u32_le(p + 12);
    card.device_id    = read_u32_le(p + 16);
    card.flags        = p[20];
    const bool is_v1  = read_u16_le(in.data() + 4) == kRecordVersion;
    if (!(is_v1 ? decode_card_v1(p, card) : decode_card_v2(*payload, card))) { return std::unexpected(RecordError::BadLength); }
    return card;
}

std::expected<size_t, RecordError> encode_review(const ReviewRecord &review, std::span<uint8_t> out) noexcept {
    if (out.size() < kRecordFrameOverhead + kReviewPayloadBytes) { return std::unexpected(RecordError::BufferTooSmall); }

    uint8_t *p = out.data() + kRecordHeaderBytes;
    write_u64_le(p + 0, review.card_id);
    write_u32_le(p + 8, review.reviewed_at_s);
    write_u32_le(p + 12, review.device_id);
    write_u32_le(p + 16, review.seq);
    write_u16_le(p + 20, review.elapsed_days);
    write_u16_le(p + 22, review.next_interval_days);
    p[24] = review.rating;
    p[25] = review.flags;
    write_u16_le(p + 26, review.reps);
    write_f32_le(p + 28, review.stability);
    write_f32_le(p + 32, review.difficulty);
    write_u16_le(p + 36, review.lapses);
    p[38] = review.state;
    p[39] = 0u;

    return finalize_frame(out, RecordKind::Review, review.flags, kReviewPayloadBytes);
}

std::expected<ReviewRecord, RecordError> decode_review(std::span<const uint8_t> in) noexcept {
    const auto payload = verify_frame(in, RecordKind::Review);
    if (!payload.has_value()) { return std::unexpected(payload.error()); }

    const uint8_t *p = payload->data();
    ReviewRecord   review{};
    review.card_id            = read_u64_le(p + 0);
    review.reviewed_at_s      = read_u32_le(p + 8);
    review.device_id          = read_u32_le(p + 12);
    review.seq                = read_u32_le(p + 16);
    review.elapsed_days       = read_u16_le(p + 20);
    review.next_interval_days = read_u16_le(p + 22);
    review.rating             = p[24];
    review.flags              = p[25];
    review.reps               = read_u16_le(p + 26);
    review.stability          = read_f32_le(p + 28);
    review.difficulty         = read_f32_le(p + 32);
    review.lapses             = read_u16_le(p + 36);
    review.state              = p[38];
    return review;
}

} // namespace ink
