/* Design: docs/design/data-and-sync.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. */
#include "ink_record.hpp"
#include "unity.h"

#include <array>
#include <cstring>
#include <string_view>
#include <utility>

void setUp(void) {
}

void tearDown(void) {
}

static void copy_str(auto &dst, uint8_t &len_out, std::string_view text) {
    TEST_ASSERT_TRUE(text.size() <= dst.size());
    std::memcpy(dst.data(), text.data(), text.size());
    len_out = static_cast<uint8_t>(text.size());
}

static void test_crc32_known_vector(void) {
    constexpr std::string_view     input = "123456789";
    const std::span<const uint8_t> bytes{reinterpret_cast<const uint8_t *>(input.data()), input.size()};
    TEST_ASSERT_EQUAL_HEX32(0xCBF43926u, ink::record_crc32(bytes));
}

static void test_deck_roundtrip_utf8(void) {
    ink::DeckRecord deck{};
    deck.deck_id      = 7u;
    deck.updated_at_s = 1700000123u;
    deck.flags        = 0u;
    copy_str(deck.name, deck.name_len, "Ti\xE1\xBA\xBFng Vi\xE1\xBB\x87t N5");

    std::array<uint8_t, 128> buf{};
    const auto               written = ink::encode_deck(deck, buf);
    TEST_ASSERT_TRUE(written.has_value());
    TEST_ASSERT_EQUAL_UINT32(ink::kRecordFrameOverhead + 44u, *written);

    const auto frame_sz = ink::record_frame_size(buf);
    TEST_ASSERT_TRUE(frame_sz.has_value());
    TEST_ASSERT_EQUAL_UINT32(*written, *frame_sz);

    const auto decoded = ink::decode_deck(std::span{buf.data(), *written});
    TEST_ASSERT_TRUE(decoded.has_value());
    TEST_ASSERT_EQUAL_UINT32(deck.deck_id, decoded->deck_id);
    TEST_ASSERT_EQUAL_UINT32(deck.updated_at_s, decoded->updated_at_s);
    TEST_ASSERT_EQUAL_UINT8(deck.name_len, decoded->name_len);
    TEST_ASSERT_EQUAL_MEMORY(deck.name.data(), decoded->name.data(), deck.name_len);
    TEST_ASSERT_EQUAL_CHAR('\0', decoded->name[deck.name_len]);
}

static void test_card_roundtrip_and_utf8(void) {
    ink::CardRecord card{};
    card.card_id      = 0x0123456789ABCDEFULL;
    card.deck_id      = 3u;
    card.updated_at_s = 1700000456u;
    card.device_id    = 42u;
    card.flags        = ink::kRecordFlagDeleted;
    copy_str(card.front, card.front_len, "xin ch\xC3\xA0o");
    copy_str(card.back, card.back_len, "hello \xE2\x80\x94 ch\xC3\xA0o b\xE1\xBA\xA1n");

    std::array<uint8_t, 320> buf{};
    const auto               written = ink::encode_card(card, buf);
    TEST_ASSERT_TRUE(written.has_value());
    TEST_ASSERT_EQUAL_UINT32(ink::kRecordFrameOverhead + 248u, *written);

    const auto decoded = ink::decode_card(std::span{buf.data(), *written});
    TEST_ASSERT_TRUE(decoded.has_value());
    TEST_ASSERT_EQUAL_UINT64(card.card_id, decoded->card_id);
    TEST_ASSERT_EQUAL_UINT32(card.deck_id, decoded->deck_id);
    TEST_ASSERT_EQUAL_UINT32(card.updated_at_s, decoded->updated_at_s);
    TEST_ASSERT_EQUAL_UINT32(card.device_id, decoded->device_id);
    TEST_ASSERT_EQUAL_UINT8(card.flags, decoded->flags);
    TEST_ASSERT_EQUAL_UINT8(card.front_len, decoded->front_len);
    TEST_ASSERT_EQUAL_UINT8(card.back_len, decoded->back_len);
    TEST_ASSERT_EQUAL_MEMORY(card.front.data(), decoded->front.data(), card.front_len);
    TEST_ASSERT_EQUAL_MEMORY(card.back.data(), decoded->back.data(), card.back_len);
}

static void test_review_roundtrip(void) {
    ink::ReviewRecord review{};
    review.card_id            = 0xFEDCBA9876543210ULL;
    review.reviewed_at_s      = 1750000000u;
    review.device_id          = 9u;
    review.seq                = 17u;
    review.elapsed_days       = 5u;
    review.next_interval_days = 12u;
    review.rating             = 3u;
    review.flags              = ink::kRecordFlagClockUntrusted;
    review.reps               = 4u;
    review.stability          = 11.75f;
    review.difficulty         = 4.25f;
    review.lapses             = 1u;
    review.state              = 2u;

    std::array<uint8_t, 96> buf{};
    const auto              written = ink::encode_review(review, buf);
    TEST_ASSERT_TRUE(written.has_value());
    TEST_ASSERT_EQUAL_UINT32(ink::kRecordFrameOverhead + 40u, *written);

    const auto decoded = ink::decode_review(std::span{buf.data(), *written});
    TEST_ASSERT_TRUE(decoded.has_value());
    TEST_ASSERT_EQUAL_UINT64(review.card_id, decoded->card_id);
    TEST_ASSERT_EQUAL_UINT32(review.reviewed_at_s, decoded->reviewed_at_s);
    TEST_ASSERT_EQUAL_UINT32(review.device_id, decoded->device_id);
    TEST_ASSERT_EQUAL_UINT32(review.seq, decoded->seq);
    TEST_ASSERT_EQUAL_UINT16(review.elapsed_days, decoded->elapsed_days);
    TEST_ASSERT_EQUAL_UINT16(review.next_interval_days, decoded->next_interval_days);
    TEST_ASSERT_EQUAL_UINT8(review.rating, decoded->rating);
    TEST_ASSERT_EQUAL_UINT8(review.flags, decoded->flags);
    TEST_ASSERT_EQUAL_UINT16(review.reps, decoded->reps);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, review.stability, decoded->stability);
    TEST_ASSERT_FLOAT_WITHIN(1e-6f, review.difficulty, decoded->difficulty);
    TEST_ASSERT_EQUAL_UINT16(review.lapses, decoded->lapses);
    TEST_ASSERT_EQUAL_UINT8(review.state, decoded->state);
}

static void test_error_conditions(void) {
    ink::DeckRecord deck{};
    deck.deck_id = 1u;
    copy_str(deck.name, deck.name_len, "demo");

    std::array<uint8_t, 128> buf{};
    std::array<uint8_t, 8>   tiny{};

    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BufferTooSmall), std::to_underlying(ink::encode_deck(deck, tiny).error()));
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BufferTooSmall), std::to_underlying(ink::record_frame_size(tiny).error()));

    const auto written = ink::encode_deck(deck, buf);
    TEST_ASSERT_TRUE(written.has_value());
    const auto view = std::span{buf.data(), *written};

    /* Truncated payload. */
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BufferTooSmall),
                      std::to_underlying(ink::decode_deck(view.subspan(0, *written - 1)).error()));

    /* Wrong kind decoder. */
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BadKind), std::to_underlying(ink::decode_card(view).error()));

    /* 1-bit corruption in payload -> BadCrc. */
    auto bad_crc = buf;
    bad_crc[ink::kRecordHeaderBytes + 2] ^= 0x01u;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BadCrc),
                      std::to_underlying(ink::decode_deck(std::span{bad_crc.data(), *written}).error()));

    /* Bad magic. */
    auto bad_magic = buf;
    bad_magic[0] ^= 0xFFu;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BadMagic),
                      std::to_underlying(ink::decode_deck(std::span{bad_magic.data(), *written}).error()));

    /* Unsupported version. */
    auto bad_ver = buf;
    bad_ver[4]   = 99u;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::UnsupportedVersion),
                      std::to_underlying(ink::decode_deck(std::span{bad_ver.data(), *written}).error()));

    /* Oversized name length. */
    ink::DeckRecord bad_deck{};
    bad_deck.name_len = static_cast<uint8_t>(ink::kDeckNameMaxBytes + 1u);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::InvalidArgument), std::to_underlying(ink::encode_deck(bad_deck, buf).error()));

    /* Tampered payload length in header -> BadLength. */
    auto bad_len = buf;
    bad_len[8]   = 1u;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::BadLength),
                      std::to_underlying(ink::record_frame_size(std::span{bad_len.data(), *written}).error()));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_crc32_known_vector);
    RUN_TEST(test_deck_roundtrip_utf8);
    RUN_TEST(test_card_roundtrip_and_utf8);
    RUN_TEST(test_review_roundtrip);
    RUN_TEST(test_error_conditions);
    return UNITY_END();
}
