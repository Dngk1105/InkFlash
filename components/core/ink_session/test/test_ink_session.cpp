/* Design: docs/design/wake-session.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_session.hpp"
#include "unity.h"

#include <array>
#include <cstring>
#include <limits>
#include <utility>

namespace {

constexpr uint32_t kIdleMs = 60000;

ink::Session s_session;

ink::SessionOutput send(ink::SessionEventType type, uint32_t time_ms, uint32_t value) {
    const ink::SessionEvent event = {.type = type, .time_ms = time_ms, .value = value};
    const auto              out   = s_session.handle(event);
    TEST_ASSERT_TRUE(out.has_value());
    return *out;
}

/* Boot (cold) and restore at `time_ms`: the session is Active afterwards. */
void go_active(uint32_t time_ms) {
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionAction::ColdBoot),
                      std::to_underlying(send(ink::SessionEventType::Boot, time_ms, 0).action));
    const ink::SessionOutput out = send(ink::SessionEventType::Restored, time_ms, 0);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionAction::ArmTimer), std::to_underlying(out.action));
    TEST_ASSERT_EQUAL_UINT32(kIdleMs, out.delay_ms);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionPhase::Active), std::to_underlying(s_session.phase()));
}

void expect_action(ink::SessionAction expected, ink::SessionEventType type, uint32_t time_ms, uint32_t value) {
    TEST_ASSERT_EQUAL(std::to_underlying(expected), std::to_underlying(send(type, time_ms, value).action));
}

void expect_phase(ink::SessionPhase expected) {
    TEST_ASSERT_EQUAL(std::to_underlying(expected), std::to_underlying(s_session.phase()));
}

} // namespace

void setUp(void) {
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::Ok), std::to_underlying(s_session.init(kIdleMs)));
}

void tearDown(void) {
}

static void test_init_rejects_bad_arguments(void) {
    ink::Session session;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(session.init(0)));
    /* A rejected init leaves the state unchanged: still Boot, and a good init after a used session resets to Boot. */
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionPhase::Boot), std::to_underlying(session.phase()));
    go_active(0);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(s_session.init(0)));
    expect_phase(ink::SessionPhase::Active);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::Ok), std::to_underlying(s_session.init(kIdleMs)));
    expect_phase(ink::SessionPhase::Boot);
}

static void test_handle_rejects_bad_arguments(void) {
    const ink::SessionEvent bad = {.type = static_cast<ink::SessionEventType>(7), .time_ms = 0, .value = 0};
    const auto              out = s_session.handle(bad);
    TEST_ASSERT_FALSE(out.has_value());
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(out.error()));
    const ink::SessionEvent worse = {.type = static_cast<ink::SessionEventType>(255), .time_ms = 0, .value = 0};
    TEST_ASSERT_FALSE(s_session.handle(worse).has_value());
    expect_phase(ink::SessionPhase::Boot); /* the state is unchanged */
}

static void test_deep_sleep_wake_restores(void) {
    expect_action(ink::SessionAction::Restore, ink::SessionEventType::Boot, 0, 1);
    expect_phase(ink::SessionPhase::Restore);
}

static void test_events_before_restored_are_ignored(void) {
    expect_action(ink::SessionAction::None, ink::SessionEventType::Activity, 0, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Sleep, 0, 0);
    expect_action(ink::SessionAction::ColdBoot, ink::SessionEventType::Boot, 0, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Boot, 0, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Timer, 0, 0);
}

static void test_activity_pushes_deadline(void) {
    go_active(1000);
    const ink::SessionOutput out = send(ink::SessionEventType::Activity, 21000, 0);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionAction::ArmTimer), std::to_underlying(out.action));
    TEST_ASSERT_EQUAL_UINT32(kIdleMs, out.delay_ms);
    /* The timer armed at Restored fires at 61000: 20 s are still left. */
    const ink::SessionOutput early = send(ink::SessionEventType::Timer, 61000, 0);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionAction::ArmTimer), std::to_underlying(early.action));
    TEST_ASSERT_EQUAL_UINT32(20000, early.delay_ms);
}

static void test_timer_at_deadline_saves_then_sleeps(void) {
    go_active(0);
    expect_action(ink::SessionAction::Save, ink::SessionEventType::Timer, kIdleMs, 0);
    expect_phase(ink::SessionPhase::Save);
    expect_action(ink::SessionAction::DeepSleep, ink::SessionEventType::PowerOff, kIdleMs + 500, 0);
    expect_phase(ink::SessionPhase::Sleep);
}

static void test_events_while_saving_are_ignored(void) {
    go_active(0);
    expect_action(ink::SessionAction::Save, ink::SessionEventType::Sleep, 100, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Activity, 200, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Timer, 300, 0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::KeepAwake, 300, 1000);
    expect_action(ink::SessionAction::None, ink::SessionEventType::Sleep, 300, 0);
}

static void test_power_off_while_active_is_ignored(void) {
    go_active(0);
    expect_action(ink::SessionAction::None, ink::SessionEventType::PowerOff, 100, 0);
    expect_phase(ink::SessionPhase::Active);
}

static void test_keep_awake_is_capped(void) {
    go_active(0);
    /* 50 s after the last activity, ask for 100 s: capped to 30 s, so the deadline moves from 60 s to 80 s. */
    const ink::SessionOutput out = send(ink::SessionEventType::KeepAwake, 50000, 100000);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionAction::ArmTimer), std::to_underlying(out.action));
    TEST_ASSERT_EQUAL_UINT32(ink::kSessionKeepAwakeMaxMs, out.delay_ms);
    expect_action(ink::SessionAction::ArmTimer, ink::SessionEventType::Timer, 60000, 0);
    expect_action(ink::SessionAction::Save, ink::SessionEventType::Timer, 80000, 0);
}

static void test_short_keep_awake_does_not_shorten(void) {
    go_active(0);
    const ink::SessionOutput out = send(ink::SessionEventType::KeepAwake, 1000, 1000);
    TEST_ASSERT_EQUAL_UINT32(kIdleMs - 1000, out.delay_ms);
}

static void test_deadline_across_clock_wrap(void) {
    go_active(std::numeric_limits<uint32_t>::max() - 1000);
    expect_action(ink::SessionAction::ArmTimer, ink::SessionEventType::Timer, 5000, 0);
    expect_action(ink::SessionAction::Save, ink::SessionEventType::Timer, kIdleMs - 1001, 0);
}

/* ---- RTC slot header ---- */

namespace {

constexpr size_t kSlotSize = 32;

uint32_t sum_crc(const uint8_t *data, size_t length) {
    uint32_t sum = 0x1234;
    for (size_t i = 0; i < length; i++) { sum = sum * 31 + data[i]; }
    return sum;
}

void seal_sample(std::array<uint8_t, kSlotSize> &slot) {
    slot.fill(0);
    const std::span<uint8_t> payload = ink::slot_payload(std::span<uint8_t>(slot));
    TEST_ASSERT_FALSE(payload.empty());
    std::memcpy(payload.data(), "abcd", 4);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::Ok), std::to_underlying(ink::slot_seal(slot, 3, 4, sum_crc)));
}

} // namespace

static void test_slot_round_trip(void) {
    std::array<uint8_t, kSlotSize> slot;
    seal_sample(slot);
    const auto length = ink::slot_check(slot, 3, sum_crc);
    TEST_ASSERT_TRUE(length.has_value());
    TEST_ASSERT_EQUAL_size_t(4, *length);
}

static void test_slot_rejects_wrong_version(void) {
    std::array<uint8_t, kSlotSize> slot;
    seal_sample(slot);
    TEST_ASSERT_FALSE(ink::slot_check(slot, 4, sum_crc).has_value());
}

static void test_slot_rejects_corrupt_payload(void) {
    std::array<uint8_t, kSlotSize> slot;
    seal_sample(slot);
    ink::slot_payload(std::span<uint8_t>(slot))[1] ^= 0x01;
    TEST_ASSERT_FALSE(ink::slot_check(slot, 3, sum_crc).has_value());
}

static void test_slot_rejects_bad_magic_and_length(void) {
    std::array<uint8_t, kSlotSize> slot;
    seal_sample(slot);
    slot[0] ^= 0xFF;
    TEST_ASSERT_FALSE(ink::slot_check(slot, 3, sum_crc).has_value());
    seal_sample(slot);
    ink::SlotHeader header;
    std::memcpy(&header, slot.data(), sizeof(header));
    header.length = kSlotSize; /* longer than the payload area */
    std::memcpy(slot.data(), &header, sizeof(header));
    TEST_ASSERT_FALSE(ink::slot_check(slot, 3, sum_crc).has_value());
}

static void test_slot_seal_rejects_oversize(void) {
    std::array<uint8_t, kSlotSize> slot{};
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument),
                      std::to_underlying(ink::slot_seal(slot, 1, kSlotSize, sum_crc)));
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(ink::slot_seal(slot, 1, 4, nullptr)));
    TEST_ASSERT_TRUE(ink::slot_payload(std::span<uint8_t>(slot).first(sizeof(ink::SlotHeader))).empty());
}

/* New: the old NULL-pointer and UINT16_MAX checks, expressed through spans. */
static void test_slot_rejects_empty_and_huge(void) {
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(ink::slot_seal({}, 1, 0, sum_crc)));
    TEST_ASSERT_FALSE(ink::slot_check({}, 1, sum_crc).has_value());
    std::array<uint8_t, kSlotSize> slot{};
    TEST_ASSERT_FALSE(ink::slot_check(slot, 1, nullptr).has_value());
    static uint8_t big[sizeof(ink::SlotHeader) + 70000];
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::InvalidArgument), std::to_underlying(ink::slot_seal(big, 1, 65536, sum_crc)));
    TEST_ASSERT_EQUAL(std::to_underlying(ink::SessionError::Ok), std::to_underlying(ink::slot_seal(big, 1, 65535, sum_crc)));
    const auto length = ink::slot_check(big, 1, sum_crc);
    TEST_ASSERT_TRUE(length.has_value());
    TEST_ASSERT_EQUAL_size_t(65535, *length);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_init_rejects_bad_arguments);
    RUN_TEST(test_handle_rejects_bad_arguments);
    RUN_TEST(test_deep_sleep_wake_restores);
    RUN_TEST(test_events_before_restored_are_ignored);
    RUN_TEST(test_activity_pushes_deadline);
    RUN_TEST(test_timer_at_deadline_saves_then_sleeps);
    RUN_TEST(test_events_while_saving_are_ignored);
    RUN_TEST(test_power_off_while_active_is_ignored);
    RUN_TEST(test_keep_awake_is_capped);
    RUN_TEST(test_short_keep_awake_does_not_shorten);
    RUN_TEST(test_deadline_across_clock_wrap);
    RUN_TEST(test_slot_round_trip);
    RUN_TEST(test_slot_rejects_wrong_version);
    RUN_TEST(test_slot_rejects_corrupt_payload);
    RUN_TEST(test_slot_rejects_bad_magic_and_length);
    RUN_TEST(test_slot_seal_rejects_oversize);
    RUN_TEST(test_slot_rejects_empty_and_huge);
    return UNITY_END();
}
