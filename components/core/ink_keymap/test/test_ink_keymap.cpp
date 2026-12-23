/* Design: docs/design/input/input.md */

/* Host test of the C++23 keymap API (ink::keymap_lookup, ink::keymap_validate, ink::keymap_wait_mask). */
#include "ink_keymap.hpp"
#include "unity.h"

#include <array>
#include <optional>

void setUp(void) {
}

void tearDown(void) {
}

namespace {

/* ---- Sample keymap tables ---- */

constexpr auto kIntentGradeGood  = static_cast<ink_keymap_command_t>(INK_KEYMAP_COMMAND_APP_BASE);
constexpr auto kIntentGradeAgain = static_cast<ink_keymap_command_t>(INK_KEYMAP_COMMAND_APP_BASE + 1);

constexpr ink_gesture_t make_gesture(ink_gesture_modifier_t mod, ink_gesture_button_t btn, ink_gesture_type_t typ) {
    return {.modifier = mod, .source = INK_GESTURE_SOURCE_BUTTON, .button = btn, .type = typ};
}

constexpr ink_gesture_t kBPress  = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS);
constexpr ink_gesture_t kAPress  = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS);
constexpr ink_gesture_t kBHold   = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD);
constexpr ink_gesture_t kAHold   = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD);
constexpr ink_gesture_t kBDouble = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_DOUBLE_PRESS);
constexpr ink_gesture_t kAThenB  = make_gesture(INK_GESTURE_MODIFIER_A, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS);

/* Sample Flashcard app */
constexpr ink_keymap_table_t make_app() {
    return {
        .count   = 4,
        .entries = {{kBPress, INK_KEYMAP_COMMAND_NEXT},
                    {kAPress, INK_KEYMAP_COMMAND_PREV},
                    {kBHold, INK_KEYMAP_COMMAND_SELECT},
                    {kAHold, INK_KEYMAP_COMMAND_BACK}},
    };
}

ink_keymap_command_t lookup_ok(const ink_keymap_table_t *scene, const ink_keymap_table_t &app, const ink_gesture_t &gesture) {
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(scene, app, gesture);
    TEST_ASSERT_TRUE(command.has_value());
    return *command;
}

} // namespace

/* ---- Fixed codes ---- */

static void test_command_codes_are_fixed(void) {
    TEST_ASSERT_EQUAL(0, INK_KEYMAP_COMMAND_NEXT);
    TEST_ASSERT_EQUAL(1, INK_KEYMAP_COMMAND_PREV);
    TEST_ASSERT_EQUAL(2, INK_KEYMAP_COMMAND_SELECT);
    TEST_ASSERT_EQUAL(3, INK_KEYMAP_COMMAND_BACK);
    TEST_ASSERT_EQUAL(16, INK_KEYMAP_COMMAND_APP_BASE);
}

/* ---- Lookup ---- */

static void test_lookup_app_table(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_EQUAL(INK_KEYMAP_COMMAND_NEXT, lookup_ok(nullptr, app, kBPress));
    TEST_ASSERT_EQUAL(INK_KEYMAP_COMMAND_BACK, lookup_ok(nullptr, app, kAHold));
}

static void test_lookup_unassigned_gesture_is_dropped(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_FALSE(ink::keymap_lookup(nullptr, app, kBDouble).has_value());
}

static void test_lookup_scene_overrides_app(void) {
    const ink_keymap_table_t app   = make_app();
    const ink_keymap_table_t scene = {.count = 1, .entries = {{kBPress, kIntentGradeGood}}};
    TEST_ASSERT_EQUAL(kIntentGradeGood, lookup_ok(&scene, app, kBPress));
    TEST_ASSERT_EQUAL(INK_KEYMAP_COMMAND_PREV, lookup_ok(&scene, app, kAPress)); /* not in the scene table: falls back to the app table */
}

static void test_lookup_modifier_is_part_of_gesture(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_FALSE(ink::keymap_lookup(nullptr, app, kAThenB).has_value()); /* B PRESS with modifier A differs from B PRESS */
}

static void test_lookup_missing_in_both_and_empty_scene(void) {
    const ink_keymap_table_t app         = make_app();
    const ink_keymap_table_t scene       = {.count = 1, .entries = {{kBPress, kIntentGradeGood}}};
    const ink_keymap_table_t empty_scene = {.count = 0, .entries = {}};

    TEST_ASSERT_FALSE(ink::keymap_lookup(&scene, app, kBDouble).has_value());
    TEST_ASSERT_EQUAL(INK_KEYMAP_COMMAND_NEXT, lookup_ok(&empty_scene, app, kBPress));
    TEST_ASSERT_FALSE(ink::keymap_lookup(&empty_scene, app, kBDouble).has_value());
}

/* ---- Validate ---- */

static void test_validate_accepts_sample(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_TRUE(ink::keymap_validate(nullptr, app).has_value());
}

static void test_validate_rejects_duplicate_gesture(void) {
    ink_keymap_table_t app         = make_app();
    app.entries[app.count++]       = {.gesture = kBPress, .command = INK_KEYMAP_COMMAND_SELECT};
    const ink::KeymapStatus status = ink::keymap_validate(nullptr, app);
    TEST_ASSERT_FALSE(status.has_value());
    TEST_ASSERT_TRUE(status.error() == ink::KeymapError::Duplicate);
}

static void test_validate_allows_many_gestures_for_one_command(void) {
    ink_keymap_table_t app   = make_app();
    app.entries[app.count++] = {.gesture = kBDouble, .command = INK_KEYMAP_COMMAND_NEXT};
    TEST_ASSERT_TRUE(ink::keymap_validate(nullptr, app).has_value());
}

static void test_validate_rejects_system_gestures(void) {
    constexpr std::array<ink_gesture_type_t, 2> types = {INK_GESTURE_TYPE_HOLD_AB_SHORT, INK_GESTURE_TYPE_HOLD_AB_LONG};
    for (const ink_gesture_type_t type : types) {
        ink_keymap_table_t  app        = make_app();
        const ink_gesture_t reserved   = make_gesture(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, type);
        app.entries[app.count++]       = {.gesture = reserved, .command = INK_KEYMAP_COMMAND_SELECT};
        const ink::KeymapStatus status = ink::keymap_validate(nullptr, app);
        TEST_ASSERT_FALSE(status.has_value());
        TEST_ASSERT_TRUE(status.error() == ink::KeymapError::Reserved);
    }
}

static void test_validate_rejects_count_over_max(void) {
    ink_keymap_table_t app         = make_app();
    app.count                      = INK_KEYMAP_ENTRY_MAX + 1;
    const ink::KeymapStatus status = ink::keymap_validate(nullptr, app);
    TEST_ASSERT_FALSE(status.has_value());
    TEST_ASSERT_TRUE(status.error() == ink::KeymapError::Count);
}

static void test_validate_requires_back(void) {
    ink_keymap_table_t app         = make_app();
    app.entries[3].command         = INK_KEYMAP_COMMAND_SELECT; /* A HOLD is no longer BACK */
    const ink::KeymapStatus status = ink::keymap_validate(nullptr, app);
    TEST_ASSERT_FALSE(status.has_value());
    TEST_ASSERT_TRUE(status.error() == ink::KeymapError::NoBack);
}

static void test_validate_rejects_scene_that_shadows_back(void) {
    const ink_keymap_table_t app   = make_app();
    const ink_keymap_table_t scene = {.count = 1, .entries = {{kAHold, kIntentGradeAgain}}};
    TEST_ASSERT_TRUE(ink::keymap_validate(nullptr, app).has_value());
    const ink::KeymapStatus status = ink::keymap_validate(&scene, app);
    TEST_ASSERT_FALSE(status.has_value());
    TEST_ASSERT_TRUE(status.error() == ink::KeymapError::NoBack);
}

static void test_validate_accepts_scene_that_moves_back(void) {
    const ink_keymap_table_t app   = make_app();
    const ink_keymap_table_t scene = {
        .count   = 2,
        .entries = {{kAHold, kIntentGradeAgain}, {kBDouble, INK_KEYMAP_COMMAND_BACK}},
    };
    TEST_ASSERT_TRUE(ink::keymap_validate(&scene, app).has_value());
}

static void test_validate_allows_scene_to_reuse_app_gesture(void) {
    const ink_keymap_table_t app   = make_app();
    const ink_keymap_table_t scene = {.count = 1, .entries = {{kBPress, kIntentGradeGood}}};
    TEST_ASSERT_TRUE(ink::keymap_validate(&scene, app).has_value());
}

/* ---- Wait mask ---- */

static void test_wait_mask_defaults_to_none(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_NONE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_A));
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_NONE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_B));
}

static void test_wait_mask_double_only_on_that_button(void) {
    ink_keymap_table_t app   = make_app();
    app.entries[app.count++] = {.gesture = kBDouble, .command = INK_KEYMAP_COMMAND_NEXT};
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_DOUBLE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_B));
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_NONE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_A));
}

static void test_wait_mask_modifier_on_held_button(void) {
    ink_keymap_table_t app   = make_app();
    app.entries[app.count++] = {.gesture = kAThenB, .command = kIntentGradeGood};
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_MODIFIER, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_A));
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_NONE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_B));
}

static void test_wait_mask_merges_scene_and_app(void) {
    ink_keymap_table_t       app   = make_app();
    const ink_keymap_table_t scene = {.count = 1, .entries = {{kBDouble, INK_KEYMAP_COMMAND_NEXT}}};
    app.entries[app.count++]       = {.gesture = kAThenB, .command = kIntentGradeGood};
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_DOUBLE, ink::keymap_wait_mask(&scene, app, INK_GESTURE_BUTTON_B));
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_MODIFIER, ink::keymap_wait_mask(&scene, app, INK_GESTURE_BUTTON_A));
}

static void test_wait_mask_ignores_non_button_trigger(void) {
    const ink_keymap_table_t app = make_app();
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_NONE, ink::keymap_wait_mask(nullptr, app, INK_GESTURE_BUTTON_AB));
}

/* Purpose: the user's gestures reach the shared commands only; gestures printed on the screen stay.
 * Does: binds a table with BACK and one app command to bindings where BACK is a double press of A. */
static void test_bind_changes_shared_commands_only(void) {
    ink::KeymapBindings bindings = ink::kDefaultBindings;
    const ink_gesture_t double_a = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A,
                                    INK_GESTURE_TYPE_DOUBLE_PRESS};
    const ink_gesture_t press_b  = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS};
    TEST_ASSERT_TRUE(ink::keymap_rebind(bindings, INK_KEYMAP_COMMAND_BACK, double_a));
    ink_keymap_table_t table{};
    table.count                    = 2;
    table.entries[0]               = {ink::kDefaultBindings[INK_KEYMAP_COMMAND_BACK], INK_KEYMAP_COMMAND_BACK};
    table.entries[1]               = {press_b, INK_KEYMAP_COMMAND_APP_BASE};
    const ink_keymap_table_t bound = ink::keymap_bind(table, bindings);
    TEST_ASSERT_TRUE(ink::keymap_same_gesture(double_a, bound.entries[0].gesture));
    TEST_ASSERT_TRUE(ink::keymap_same_gesture(press_b, bound.entries[1].gesture));
    TEST_ASSERT_EQUAL(INK_GESTURE_WAIT_DOUBLE, ink::keymap_wait_mask(nullptr, bound, INK_GESTURE_BUTTON_A));
}

/* Purpose: no command may lose its gesture, whatever the user picks.
 * Does: gives NEXT the gesture of BACK (they swap), then tries the reserved and the impossible gestures. */
static void test_rebind_swaps_and_rejects(void) {
    ink::KeymapBindings bindings = ink::kDefaultBindings;
    TEST_ASSERT_TRUE(ink::keymap_bindings_valid(bindings));
    TEST_ASSERT_TRUE(ink::keymap_rebind(bindings, INK_KEYMAP_COMMAND_NEXT, ink::kDefaultBindings[INK_KEYMAP_COMMAND_BACK]));
    TEST_ASSERT_TRUE(ink::keymap_same_gesture(ink::kDefaultBindings[INK_KEYMAP_COMMAND_NEXT], bindings[INK_KEYMAP_COMMAND_BACK]));
    TEST_ASSERT_TRUE(ink::keymap_bindings_valid(bindings));

    const ink_gesture_t home = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_AB,
                                INK_GESTURE_TYPE_HOLD_AB_SHORT};
    const ink_gesture_t self = {INK_GESTURE_MODIFIER_A, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS};
    TEST_ASSERT_FALSE(ink::keymap_rebind(bindings, INK_KEYMAP_COMMAND_NEXT, home));
    TEST_ASSERT_FALSE(ink::keymap_rebind(bindings, INK_KEYMAP_COMMAND_NEXT, self));
    TEST_ASSERT_FALSE(ink::keymap_rebind(bindings, INK_KEYMAP_COMMAND_APP_BASE, ink::kDefaultBindings[0]));
    bindings[0] = bindings[1];
    TEST_ASSERT_FALSE(ink::keymap_bindings_valid(bindings));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_bind_changes_shared_commands_only);
    RUN_TEST(test_rebind_swaps_and_rejects);
    RUN_TEST(test_command_codes_are_fixed);
    RUN_TEST(test_lookup_app_table);
    RUN_TEST(test_lookup_unassigned_gesture_is_dropped);
    RUN_TEST(test_lookup_scene_overrides_app);
    RUN_TEST(test_lookup_modifier_is_part_of_gesture);
    RUN_TEST(test_lookup_missing_in_both_and_empty_scene);
    RUN_TEST(test_validate_accepts_sample);
    RUN_TEST(test_validate_rejects_duplicate_gesture);
    RUN_TEST(test_validate_allows_many_gestures_for_one_command);
    RUN_TEST(test_validate_rejects_system_gestures);
    RUN_TEST(test_validate_rejects_count_over_max);
    RUN_TEST(test_validate_requires_back);
    RUN_TEST(test_validate_rejects_scene_that_shadows_back);
    RUN_TEST(test_validate_accepts_scene_that_moves_back);
    RUN_TEST(test_validate_allows_scene_to_reuse_app_gesture);
    RUN_TEST(test_wait_mask_defaults_to_none);
    RUN_TEST(test_wait_mask_double_only_on_that_button);
    RUN_TEST(test_wait_mask_modifier_on_held_button);
    RUN_TEST(test_wait_mask_merges_scene_and_app);
    RUN_TEST(test_wait_mask_ignores_non_button_trigger);
    return UNITY_END();
}
