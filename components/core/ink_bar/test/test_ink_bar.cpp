/* Design: docs/design/app-framework.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_bar.hpp"
#include "unity.h"

#include <utility>

static ink::Bar s_bar;

void setUp(void) {
    s_bar.reset();
}

void tearDown(void) {
}

static void emit(uint8_t modifier, uint8_t button, ink_gesture_type_t type, uint32_t now_ms) {
    const ink_gesture_t gesture = {
        .modifier = static_cast<ink_gesture_modifier_t>(modifier),
        .source   = INK_GESTURE_SOURCE_BUTTON,
        .button   = static_cast<ink_gesture_button_t>(button),
        .type     = type,
    };
    s_bar.on_gesture(gesture, now_ms);
}

static void hold(uint8_t button, ink_gesture_type_t on_release) {
    const ink_gesture_progress_t progress = {
        .modifier   = INK_GESTURE_MODIFIER_NONE,
        .button     = static_cast<ink_gesture_button_t>(button),
        .on_release = on_release,
        .has_next   = false,
        .next       = INK_GESTURE_TYPE_PRESS,
        .start_ms   = 0,
        .next_ms    = 0,
    };
    s_bar.on_progress(&progress);
}

static void expect(ink::BarButton a, ink::BarButton b, bool hug, bool is_held) {
    const ink::BarLook &look = s_bar.look();
    TEST_ASSERT_EQUAL(std::to_underlying(a), std::to_underlying(look.buttons[0]));
    TEST_ASSERT_EQUAL(std::to_underlying(b), std::to_underlying(look.buttons[1]));
    TEST_ASSERT_EQUAL(hug, look.hug);
    TEST_ASSERT_EQUAL(is_held, look.is_held);
}

static void test_every_type_has_its_picture(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    expect(ink::BarButton::Press, ink::BarButton::Idle, false, false);
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_DOUBLE_PRESS, 0);
    expect(ink::BarButton::Idle, ink::BarButton::DoublePress, false, false);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT, 0);
    expect(ink::BarButton::HoldShort, ink::BarButton::Idle, false, false);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD, 0);
    expect(ink::BarButton::Hold, ink::BarButton::Idle, false, false);
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_LONG, 0);
    expect(ink::BarButton::Idle, ink::BarButton::HoldLong, false, false);
}

static void test_ab_and_modifier(void) {
    emit(0, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_PRESS, 0);
    expect(ink::BarButton::Reach, ink::BarButton::Reach, false, false);
    emit(0, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_SHORT, 0);
    expect(ink::BarButton::Reach, ink::BarButton::Reach, true, false);
    emit(INK_GESTURE_MODIFIER_B, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    expect(ink::BarButton::Press, ink::BarButton::Modifier, false, false);
}

static void test_reverts_after_the_last_gesture(void) {
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 100);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 500);
    const auto deadline = s_bar.next_deadline();
    TEST_ASSERT_TRUE(deadline.has_value());
    TEST_ASSERT_EQUAL_UINT32(500 + ink::kBarRevertMs, *deadline);
    s_bar.tick(*deadline - 1);
    expect(ink::BarButton::Press, ink::BarButton::Idle, false, false);
    s_bar.tick(*deadline);
    expect(ink::BarButton::Idle, ink::BarButton::Idle, false, false);
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
}

static void test_deadline_wraps(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, UINT32_MAX - 10);
    s_bar.tick(UINT32_MAX);
    expect(ink::BarButton::Press, ink::BarButton::Idle, false, false);
    s_bar.tick(ink::kBarRevertMs);
    expect(ink::BarButton::Idle, ink::BarButton::Idle, false, false);
}

static void test_hold_shows_each_threshold_until_release(void) {
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS);
    expect(ink::BarButton::Idle, ink::BarButton::Idle, false, false);
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_SHORT);
    expect(ink::BarButton::Idle, ink::BarButton::HoldShort, false, true);
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD);
    expect(ink::BarButton::Idle, ink::BarButton::Hold, false, true);
    TEST_ASSERT_EQUAL(INK_GESTURE_TYPE_HOLD, s_bar.look().held.type);
    /* the release emits the gesture, then nothing is held */
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD, 0);
    s_bar.on_progress(nullptr);
    expect(ink::BarButton::Idle, ink::BarButton::Hold, false, false);
}

static void test_hold_cancelled_goes_idle(void) {
    hold(INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_SHORT);
    expect(ink::BarButton::Reach, ink::BarButton::Reach, true, true);
    s_bar.on_progress(nullptr);
    expect(ink::BarButton::Idle, ink::BarButton::Idle, false, false);
}

static void test_hold_stops_the_revert_of_an_older_gesture(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT);
    s_bar.tick(ink::kBarRevertMs);
    expect(ink::BarButton::HoldShort, ink::BarButton::Idle, false, true);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_every_type_has_its_picture);
    RUN_TEST(test_ab_and_modifier);
    RUN_TEST(test_reverts_after_the_last_gesture);
    RUN_TEST(test_deadline_wraps);
    RUN_TEST(test_hold_shows_each_threshold_until_release);
    RUN_TEST(test_hold_cancelled_goes_idle);
    RUN_TEST(test_hold_stops_the_revert_of_an_older_gesture);
    return UNITY_END();
}
