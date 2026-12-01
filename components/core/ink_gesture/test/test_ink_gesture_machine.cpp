/* Design: docs/design/input/input.md */

/* Host test of the C++ API (ink::GestureMachine). test_ink_gesture.c covers the state machine through the C facade. */
#include "ink_gesture.hpp"
#include "unity.h"

static constexpr ink_gesture_config_t kConfig = {
    .debounce_ms   = 20,
    .double_ms     = 300,
    .hold_short_ms = 600,
    .hold_ms       = 2000,
    .hold_long_ms  = 8000,
    .combo_ms      = 100,
    .ab_short_ms   = 10000,
    .ab_long_ms    = 30000,
};

void setUp(void) {
}

void tearDown(void) {
}

static void test_create_rejects_bad_config(void) {
    ink_gesture_config_t bad                                              = kConfig;
    bad.hold_ms                                                           = bad.hold_short_ms;
    const std::expected<ink::GestureMachine, ink_gesture_error_t> machine = ink::GestureMachine::create(bad);
    TEST_ASSERT_FALSE(machine.has_value());
    TEST_ASSERT_EQUAL(INK_GESTURE_ERROR_CONFIG, machine.error());
}

static void test_press_then_release_emits_press(void) {
    std::expected<ink::GestureMachine, ink_gesture_error_t> machine = ink::GestureMachine::create(kConfig);
    TEST_ASSERT_TRUE(machine.has_value());

    const ink::GestureResult down = machine->feed({.button = INK_GESTURE_BUTTON_A, .level = INK_GESTURE_LEVEL_PRESSED, .time_ms = 0});
    TEST_ASSERT_TRUE(down.has_value());
    TEST_ASSERT_EQUAL(0, ink::gesture_items(*down).size());
    TEST_ASSERT_TRUE(machine->progress(100).has_value());

    const ink::GestureResult up = machine->feed({.button = INK_GESTURE_BUTTON_A, .level = INK_GESTURE_LEVEL_RELEASED, .time_ms = 100});
    const std::span<const ink_gesture_t> items = ink::gesture_items(*up);
    TEST_ASSERT_EQUAL(1, items.size());
    TEST_ASSERT_EQUAL(INK_GESTURE_BUTTON_A, items[0].button);
    TEST_ASSERT_EQUAL(INK_GESTURE_TYPE_PRESS, items[0].type);
    TEST_ASSERT_FALSE(machine->progress(200).has_value());
}

static void test_hold_long_fires_at_deadline(void) {
    std::expected<ink::GestureMachine, ink_gesture_error_t> machine = ink::GestureMachine::create(kConfig);
    (void)machine->feed({.button = INK_GESTURE_BUTTON_B, .level = INK_GESTURE_LEVEL_PRESSED, .time_ms = 0});
    (void)machine->tick(kConfig.debounce_ms);

    const std::optional<uint32_t> deadline = machine->next_deadline();
    TEST_ASSERT_TRUE(deadline.has_value());
    TEST_ASSERT_EQUAL_UINT32(kConfig.hold_long_ms, *deadline);

    const ink_gesture_output_t out = machine->tick(*deadline);
    TEST_ASSERT_EQUAL(1, ink::gesture_items(out).size());
    TEST_ASSERT_EQUAL(INK_GESTURE_TYPE_HOLD_LONG, out.items[0].type);
    TEST_ASSERT_FALSE(machine->next_deadline().has_value());
}

/* feed() and tick() return only their own gestures: the PRESS of the first call is not repeated. */
static void test_each_call_starts_empty(void) {
    std::expected<ink::GestureMachine, ink_gesture_error_t> machine = ink::GestureMachine::create(kConfig);
    (void)machine->feed({.button = INK_GESTURE_BUTTON_A, .level = INK_GESTURE_LEVEL_PRESSED, .time_ms = 0});
    const ink::GestureResult up = machine->feed({.button = INK_GESTURE_BUTTON_A, .level = INK_GESTURE_LEVEL_RELEASED, .time_ms = 100});
    TEST_ASSERT_EQUAL(1, ink::gesture_items(*up).size());

    const ink_gesture_output_t later = machine->tick(200);
    TEST_ASSERT_EQUAL(0, ink::gesture_items(later).size());
    const ink::GestureResult again = machine->feed({.button = INK_GESTURE_BUTTON_B, .level = INK_GESTURE_LEVEL_PRESSED, .time_ms = 300});
    TEST_ASSERT_EQUAL(0, ink::gesture_items(*again).size());
}

static void test_bad_arguments(void) {
    std::expected<ink::GestureMachine, ink_gesture_error_t> machine = ink::GestureMachine::create(kConfig);
    TEST_ASSERT_FALSE(machine->feed({.button = INK_GESTURE_BUTTON_AB, .level = INK_GESTURE_LEVEL_PRESSED, .time_ms = 0}).has_value());
    TEST_ASSERT_FALSE(machine->set_wait_mask(INK_GESTURE_BUTTON_AB, INK_GESTURE_WAIT_DOUBLE).has_value());
    TEST_ASSERT_FALSE(ink::gesture_button_of_index(INK_GESTURE_BUTTON_COUNT).has_value());
    TEST_ASSERT_FALSE(ink::gesture_index_of_button(INK_GESTURE_BUTTON_AB).has_value());
    TEST_ASSERT_EQUAL(1, *ink::gesture_index_of_button(INK_GESTURE_BUTTON_B));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_create_rejects_bad_config);
    RUN_TEST(test_press_then_release_emits_press);
    RUN_TEST(test_hold_long_fires_at_deadline);
    RUN_TEST(test_each_call_starts_empty);
    RUN_TEST(test_bad_arguments);
    return UNITY_END();
}
