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

static void expect_text(std::string_view wanted, const ink::CardRecord &card, ink::CardField field) {
    const std::string_view got = ink::card_text(card, field);
    TEST_ASSERT_EQUAL_UINT32(wanted.size(), got.size());
    if (!wanted.empty()) { TEST_ASSERT_EQUAL_MEMORY(wanted.data(), got.data(), wanted.size()); }
}

static ink::CardRecord make_word_card(void) {
    ink::CardRecord card{};
    card.card_id      = 0x0123456789ABCDEFULL;
    card.deck_id      = 3u;
    card.updated_at_s = 1700000456u;
    card.device_id    = 42u;
    card.flags        = ink::kRecordFlagDeleted;
    card.kind         = ink::CardKind::Word;
    TEST_ASSERT_TRUE(ink::card_set_texts(card, {"acknowledge\u00ADment", "n.  /əkˈnɒlɪdʒmənt/", "sự thừa nhận", "", "Hay đi với of."}));
    return card;
}

/* Purpose: every field of a card survives flash, an empty field included, and only the text in use is stored.
 * Does: encodes and decodes a word card without an example. */
static void test_card_roundtrip(void) {
    const ink::CardRecord                        card = make_word_card();
    std::array<uint8_t, ink::kCardFrameMaxBytes> buf{};
    const auto                                   written = ink::encode_card(card, buf);
    TEST_ASSERT_TRUE(written.has_value());
    TEST_ASSERT_LESS_THAN_UINT32(150u, *written);
    TEST_ASSERT_EQUAL_UINT32(*written, ink::record_frame_size(buf).value());

    const auto decoded = ink::decode_card(std::span{buf.data(), *written});
    TEST_ASSERT_TRUE(decoded.has_value());
    TEST_ASSERT_EQUAL_UINT64(card.card_id, decoded->card_id);
    TEST_ASSERT_EQUAL_UINT32(card.deck_id, decoded->deck_id);
    TEST_ASSERT_EQUAL_UINT32(card.updated_at_s, decoded->updated_at_s);
    TEST_ASSERT_EQUAL_UINT32(card.device_id, decoded->device_id);
    TEST_ASSERT_EQUAL_UINT8(card.flags, decoded->flags);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::CardKind::Word), std::to_underlying(decoded->kind));
    expect_text("acknowledge\u00ADment", *decoded, ink::CardField::Term);
    expect_text("n.  /əkˈnɒlɪdʒmənt/", *decoded, ink::CardField::Detail);
    expect_text("sự thừa nhận", *decoded, ink::CardField::Body);
    expect_text("", *decoded, ink::CardField::Example);
    expect_text("Hay đi với of.", *decoded, ink::CardField::Note);
}

/* Test vector: bytes of a card written by firmware with card version 1. Never change them: old flash holds such frames.
 * Card 5 of deck 1, updated at 1 by device 1, front and back as below. */
static size_t version_1_frame(std::span<uint8_t> out) {
    constexpr std::array<uint8_t, 12> kHeader{'I', 'N', 'K', 'R', 1, 0, 1, 0, 248, 0, 0, 0};
    constexpr std::string_view        kFront = "lucid";
    constexpr std::string_view        kBack  = "Rõ ràng";
    std::memset(out.data(), 0, out.size());
    std::memcpy(out.data(), kHeader.data(), kHeader.size());
    uint8_t *p = out.data() + kHeader.size();
    p[0]       = 5; /* card id */
    p[8]       = 1; /* deck id */
    p[12]      = 1; /* updated at */
    p[16]      = 1; /* device id */
    p[21]      = kFront.size();
    p[22]      = kBack.size();
    std::memcpy(p + 24, kFront.data(), kFront.size());
    std::memcpy(p + 24 + 96, kBack.data(), kBack.size());
    constexpr std::array<uint8_t, 4> kCrc{0x2B, 0x10, 0xEB, 0x7E};
    std::memcpy(p + 248, kCrc.data(), kCrc.size());
    return kHeader.size() + 248 + kCrc.size();
}

/* Purpose: cards made with older firmware stay readable.
 * Does: decodes the version 1 test vector, encodes it again as version 2, decodes that. */
static void test_card_version_1_is_read(void) {
    std::array<uint8_t, ink::kCardFrameMaxBytes> old_frame{};
    const size_t                                 size = version_1_frame(old_frame);
    TEST_ASSERT_EQUAL_UINT32(size, ink::record_frame_size(old_frame).value());
    const auto card = ink::decode_card(std::span{old_frame}.first(size));
    TEST_ASSERT_TRUE(card.has_value());
    TEST_ASSERT_EQUAL_UINT64(5u, card->card_id);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::CardKind::Basic), std::to_underlying(card->kind));
    expect_text("lucid", *card, ink::CardField::Term);
    expect_text("Rõ ràng", *card, ink::CardField::Body);

    std::array<uint8_t, ink::kCardFrameMaxBytes> new_frame{};
    const auto                                   written = ink::encode_card(*card, new_frame);
    TEST_ASSERT_TRUE(written.has_value());
    TEST_ASSERT_EQUAL_UINT8(ink::kCardRecordVersion, new_frame[4]);
    expect_text("Rõ ràng", ink::decode_card(std::span{new_frame}.first(*written)).value(), ink::CardField::Body);
}

/* Purpose: a text that is too long is refused as a whole, and wrong lengths never read past the buffer.
 * Does: sets fields of 641 bytes, then encodes a record with broken lengths, then breaks a length inside a frame. */
static void test_card_limits(void) {
    static std::array<char, ink::kCardTextMaxBytes + 1> long_text{};
    long_text.fill('x');
    ink::CardRecord card = make_word_card();
    TEST_ASSERT_FALSE(ink::card_set_texts(card,
                                          {
                                              std::string_view{long_text.data(), long_text.size()},
                                              {},
                                              {},
                                              {},
                                              {}
    }));
    expect_text("sự thừa nhận", card, ink::CardField::Body);
    TEST_ASSERT_TRUE(ink::card_set_texts(card,
                                         {
                                             std::string_view{long_text.data(), ink::kCardTextMaxBytes},
                                             {},
                                             {},
                                             {},
                                             {}
    }));

    std::array<uint8_t, ink::kCardFrameMaxBytes> buf{};
    TEST_ASSERT_EQUAL_UINT32(ink::kCardFrameMaxBytes, ink::encode_card(card, buf).value());
    card.lengths[1] = 1u;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::RecordError::InvalidArgument), std::to_underlying(ink::encode_card(card, buf).error()));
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
    RUN_TEST(test_card_roundtrip);
    RUN_TEST(test_card_version_1_is_read);
    RUN_TEST(test_card_limits);
    RUN_TEST(test_review_roundtrip);
    RUN_TEST(test_error_conditions);
    return UNITY_END();
}
