/* Design: docs/design/app-framework.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_bar.hpp"
#include "unity.h"

namespace {

ink::Bar s_bar;

ink_gesture_t gesture(ink_gesture_button_t button, ink_gesture_type_t type, ink_gesture_modifier_t modifier = INK_GESTURE_MODIFIER_NONE) {
    return {.modifier = modifier, .source = INK_GESTURE_SOURCE_BUTTON, .button = button, .type = type};
}

void hold(ink_gesture_button_t button, ink_gesture_type_t on_release, uint32_t now_ms) {
    ink_gesture_progress_t progress{};
    progress.button     = button;
    progress.on_release = on_release;
    s_bar.on_progress(&progress, now_ms);
}

void expect(ink_kit_gesture_t glyphs) {
    TEST_ASSERT_EQUAL_HEX32(INK_KIT_GESTURE_IDLE | glyphs, s_bar.glyphs());
}

} // namespace

void setUp(void) {
    s_bar.reset();
}

void tearDown(void) {
}

/* Purpose: a held button only adds ink.
 * Does: goes through the thresholds of A; every glyph passed must still be shown. */
static void test_hold_adds_glyphs(void) {
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    expect(INK_KIT_GESTURE_PRESS_A);
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT, 600);
    expect(INK_KIT_GESTURE_PRESS_A | INK_KIT_GESTURE_HOLD_SHORT_A);
    s_bar.on_gesture(gesture(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD), 2000);
    expect(INK_KIT_GESTURE_PRESS_A | INK_KIT_GESTURE_HOLD_SHORT_A | INK_KIT_GESTURE_HOLD_A);
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
}

/* Purpose: glyphs stay kBarRevertMs after release, then go back in one step.
 * Does: presses B, releases it with its gesture, ticks just before and at the deadline. */
static void test_reverts_after_release(void) {
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS, 100);
    s_bar.on_gesture(gesture(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS), 180);
    s_bar.on_progress(nullptr, 180);
    TEST_ASSERT_EQUAL_UINT32(180 + ink::kBarRevertMs, s_bar.next_deadline().value());
    s_bar.tick(179 + ink::kBarRevertMs);
    expect(INK_KIT_GESTURE_PRESS_B);
    s_bar.tick(180 + ink::kBarRevertMs);
    expect(INK_KIT_GESTURE_NONE);
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
}

/* Purpose: pressing the same button again redraws nothing; the other button replaces the old glyph.
 * Does: presses B twice within the revert time, then A. */
static void test_next_press_replaces_the_old_glyph(void) {
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS, 0);
    s_bar.on_progress(nullptr, 80);
    hold(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS, 300);
    expect(INK_KIT_GESTURE_PRESS_B);
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
    s_bar.on_progress(nullptr, 380);
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 500);
    expect(INK_KIT_GESTURE_PRESS_A);
}

/* Purpose: a double press is only known at its end, and joins the press already shown.
 * Does: emits DOUBLE_PRESS after the second release. */
static void test_double_press_is_added(void) {
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    s_bar.on_progress(nullptr, 80);
    s_bar.on_gesture(gesture(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_DOUBLE_PRESS), 300);
    expect(INK_KIT_GESTURE_PRESS_A | INK_KIT_GESTURE_DOUBLE_A);
}

/* Purpose: the setting hides plain presses only.
 * Does: turns presses off, then presses, holds, and presses with a modifier. */
static void test_press_can_be_hidden(void) {
    s_bar.set_show_press(false);
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, 0);
    s_bar.on_gesture(gesture(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS), 50);
    s_bar.on_progress(nullptr, 50);
    expect(INK_KIT_GESTURE_NONE);
    TEST_ASSERT_FALSE(s_bar.next_deadline().has_value());
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT, 700);
    expect(INK_KIT_GESTURE_HOLD_SHORT_A);
    s_bar.on_progress(nullptr, 900);
    s_bar.tick(900 + ink::kBarRevertMs);
    s_bar.on_gesture(gesture(INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS, INK_GESTURE_MODIFIER_A), 3000);
    expect(INK_KIT_GESTURE_MOD_A_PRESS_B);
}

/* Purpose: the deadline works when the 32-bit clock wraps.
 * Does: releases just before the wrap. */
static void test_deadline_wraps(void) {
    const uint32_t now_ms = UINT32_MAX - 100;
    hold(INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS, now_ms - 50);
    s_bar.on_progress(nullptr, now_ms);
    s_bar.tick(now_ms + 50);
    expect(INK_KIT_GESTURE_PRESS_A);
    s_bar.tick(now_ms + ink::kBarRevertMs);
    expect(INK_KIT_GESTURE_NONE);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_hold_adds_glyphs);
    RUN_TEST(test_reverts_after_release);
    RUN_TEST(test_next_press_replaces_the_old_glyph);
    RUN_TEST(test_double_press_is_added);
    RUN_TEST(test_press_can_be_hidden);
    RUN_TEST(test_deadline_wraps);
    return UNITY_END();
}
