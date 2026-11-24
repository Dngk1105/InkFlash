/* Design: docs/design/app-framework.md */

/* Host test: runs on the PC with gcc and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_bar.h"
#include "unity.h"

static ink_bar_state_t s_state;

void setUp(void) {
    ink_bar_init(&s_state);
}

void tearDown(void) {
}

static void emit(uint8_t modifier, uint8_t button, ink_gesture_type_t type, uint32_t now_ms) {
    const ink_gesture_t gesture = {
        .modifier = (ink_gesture_modifier_t)modifier,
        .source   = INK_GESTURE_SOURCE_BUTTON,
        .button   = (ink_gesture_button_t)button,
        .type     = type,
    };
    ink_bar_gesture(&s_state, &gesture, now_ms);
}

static void hold(uint8_t button, ink_gesture_type_t on_release) {
    const ink_gesture_progress_t progress = {.button = (ink_gesture_button_t)button, .on_release = on_release};
    ink_bar_progress(&s_state, &progress);
}

static void expect(ink_bar_button_t a, ink_bar_button_t b, bool hug, bool is_held) {
    const ink_bar_look_t look = ink_bar_look(&s_state);
    TEST_ASSERT_EQUAL(a, look.buttons[0]);
    TEST_ASSERT_EQUAL(b, look.buttons[1]);
    TEST_ASSERT_EQUAL(hug, look.hug);
    TEST_ASSERT_EQUAL(is_held, look.is_held);
}

static void test_every_type_has_its_picture(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    expect(INK_BAR_BUTTON_PRESS, INK_BAR_BUTTON_IDLE, false, false);
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_DOUBLE_PRESS, 0);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_DOUBLE_PRESS, false, false);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT, 0);
    expect(INK_BAR_BUTTON_HOLD_SHORT, INK_BAR_BUTTON_IDLE, false, false);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD, 0);
    expect(INK_BAR_BUTTON_HOLD, INK_BAR_BUTTON_IDLE, false, false);
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_LONG, 0);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_HOLD_LONG, false, false);
}

static void test_ab_and_modifier(void) {
    emit(0, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_PRESS, 0);
    expect(INK_BAR_BUTTON_REACH, INK_BAR_BUTTON_REACH, false, false);
    emit(0, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_SHORT, 0);
    expect(INK_BAR_BUTTON_REACH, INK_BAR_BUTTON_REACH, true, false);
    emit(INK_GESTURE_MODIFIER_B, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    expect(INK_BAR_BUTTON_PRESS, INK_BAR_BUTTON_MODIFIER, false, false);
}

static void test_reverts_after_the_last_gesture(void) {
    uint32_t deadline = 0;
    TEST_ASSERT_FALSE(ink_bar_next_deadline(&s_state, &deadline));
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 100);
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 500);
    TEST_ASSERT_TRUE(ink_bar_next_deadline(&s_state, &deadline));
    TEST_ASSERT_EQUAL(500 + INK_BAR_REVERT_MS, deadline);
    ink_bar_tick(&s_state, deadline - 1);
    expect(INK_BAR_BUTTON_PRESS, INK_BAR_BUTTON_IDLE, false, false);
    ink_bar_tick(&s_state, deadline);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_IDLE, false, false);
    TEST_ASSERT_FALSE(ink_bar_next_deadline(&s_state, &deadline));
}

static void test_deadline_wraps(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, UINT32_MAX - 10);
    ink_bar_tick(&s_state, UINT32_MAX);
    expect(INK_BAR_BUTTON_PRESS, INK_BAR_BUTTON_IDLE, false, false);
    ink_bar_tick(&s_state, INK_BAR_REVERT_MS);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_IDLE, false, false);
}

static void test_hold_shows_each_threshold_until_release(void) {
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_IDLE, false, false);
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_SHORT);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_HOLD_SHORT, false, true);
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_HOLD, false, true);
    TEST_ASSERT_EQUAL(INK_GESTURE_TYPE_HOLD, ink_bar_look(&s_state).held.type);
    /* the release emits the gesture, then nothing is held */
    emit(0, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD, 0);
    ink_bar_progress(&s_state, nullptr);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_HOLD, false, false);
}

static void test_hold_cancelled_goes_idle(void) {
    hold(INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_SHORT);
    expect(INK_BAR_BUTTON_REACH, INK_BAR_BUTTON_REACH, true, true);
    ink_bar_progress(&s_state, nullptr);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_IDLE, false, false);
}

static void test_hold_stops_the_revert_of_an_older_gesture(void) {
    emit(0, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT);
    ink_bar_tick(&s_state, INK_BAR_REVERT_MS);
    expect(INK_BAR_BUTTON_HOLD_SHORT, INK_BAR_BUTTON_IDLE, false, true);
}

static void test_null_is_safe(void) {
    uint32_t deadline = 0;
    ink_bar_init(nullptr);
    ink_bar_gesture(&s_state, nullptr, 0);
    ink_bar_progress(nullptr, nullptr);
    ink_bar_tick(nullptr, 0);
    TEST_ASSERT_FALSE(ink_bar_next_deadline(nullptr, &deadline));
    TEST_ASSERT_FALSE(ink_bar_look(nullptr).hug);
    expect(INK_BAR_BUTTON_IDLE, INK_BAR_BUTTON_IDLE, false, false);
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
    RUN_TEST(test_null_is_safe);
    return UNITY_END();
}
