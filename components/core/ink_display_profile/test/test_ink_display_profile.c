/* Design: docs/design/display/display.md */

/* Host test: runs on the PC with gcc and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_display_profile.h"
#include "unity.h"

#define ARRAY_COUNT(a) (sizeof(a) / sizeof((a)[0]))

/* Ids differ from indices so tests catch index/id mix-ups. */
static const ink_display_profile_info_t s_profiles[] = {
    {.id = 10, .name = "otp",  .source = 0,                                 .draw_ms = 500},
    {.id = 20, .name = "cold", .source = INK_DISPLAY_PROFILE_SOURCE_CUSTOM, .draw_ms = 700},
    {.id = 30, .name = "warm", .source = INK_DISPLAY_PROFILE_SOURCE_CUSTOM, .draw_ms = 400},
};

static const ink_display_band_t s_bands[] = {
    {.max_celsius = 0,  .profile_id = 20},
    {.max_celsius = 25, .profile_id = 30},
};

void setUp(void) {
}

void tearDown(void) {
}

static void test_picks_first_band_below_first_max(void) {
    const ink_display_profile_pick_t pick =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), s_bands, ARRAY_COUNT(s_bands), -5);
    TEST_ASSERT_TRUE(pick.found);
    TEST_ASSERT_EQUAL_size_t(1, pick.index);
    TEST_ASSERT_EQUAL_UINT16(20, pick.id);
}

static void test_picks_band_at_and_above_max_celsius_boundary(void) {
    const ink_display_profile_pick_t at_max =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), s_bands, ARRAY_COUNT(s_bands), 0);
    TEST_ASSERT_TRUE(at_max.found);
    TEST_ASSERT_EQUAL_size_t(1, at_max.index);
    TEST_ASSERT_EQUAL_UINT16(20, at_max.id);

    const ink_display_profile_pick_t above_max =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), s_bands, ARRAY_COUNT(s_bands), 1);
    TEST_ASSERT_TRUE(above_max.found);
    TEST_ASSERT_EQUAL_size_t(2, above_max.index);
    TEST_ASSERT_EQUAL_UINT16(30, above_max.id);
}

static void test_picks_last_band_above_last_max(void) {
    const ink_display_profile_pick_t pick =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), s_bands, ARRAY_COUNT(s_bands), 40);
    TEST_ASSERT_TRUE(pick.found);
    TEST_ASSERT_EQUAL_size_t(2, pick.index);
    TEST_ASSERT_EQUAL_UINT16(30, pick.id);
}

static void test_single_band_covers_all_temperatures(void) {
    static const ink_display_band_t single_band[] = {
        {.max_celsius = 10, .profile_id = 20},
    };
    const int8_t temps[] = {-20, 10, 50};
    for (size_t i = 0; i < ARRAY_COUNT(temps); i++) {
        const ink_display_profile_pick_t pick =
            ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), single_band, ARRAY_COUNT(single_band), temps[i]);
        TEST_ASSERT_TRUE(pick.found);
        TEST_ASSERT_EQUAL_size_t(1, pick.index);
        TEST_ASSERT_EQUAL_UINT16(20, pick.id);
    }
}

static void test_unknown_profile_id_returns_not_found(void) {
    static const ink_display_band_t unknown_band[] = {
        {.max_celsius = 25, .profile_id = 99},
    };
    const ink_display_profile_pick_t pick =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), unknown_band, ARRAY_COUNT(unknown_band), 20);
    TEST_ASSERT_FALSE(pick.found);
    TEST_ASSERT_EQUAL_UINT16(99, pick.id);
}

/* Push preset: index 0 is the OTP profile; a band pointing to a missing id must report found == false. */
static void test_missing_push_profile_does_not_fall_back_to_otp(void) {
    static const ink_display_profile_info_t profiles[] = {
        {.id = 10, .name = "otp",  .source = 0,                                 .draw_ms = 500},
        {.id = 20, .name = "push", .source = INK_DISPLAY_PROFILE_SOURCE_CUSTOM, .draw_ms = 300},
    };
    static const ink_display_band_t push_bands[] = {
        {.max_celsius = 25, .profile_id = 99},
    };
    const ink_display_profile_pick_t pick =
        ink_display_profile_pick(profiles, ARRAY_COUNT(profiles), push_bands, ARRAY_COUNT(push_bands), 20);
    TEST_ASSERT_FALSE(pick.found);
    TEST_ASSERT_EQUAL_UINT16(99, pick.id);
}

static void test_empty_bands_or_null_returns_not_found(void) {
    const ink_display_profile_pick_t no_bands = ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), s_bands, 0, 25);
    TEST_ASSERT_FALSE(no_bands.found);

    const ink_display_profile_pick_t null_profiles =
        ink_display_profile_pick(nullptr, ARRAY_COUNT(s_profiles), s_bands, ARRAY_COUNT(s_bands), 25);
    TEST_ASSERT_FALSE(null_profiles.found);

    const ink_display_profile_pick_t null_bands =
        ink_display_profile_pick(s_profiles, ARRAY_COUNT(s_profiles), nullptr, ARRAY_COUNT(s_bands), 25);
    TEST_ASSERT_FALSE(null_bands.found);

    const ink_display_profile_pick_t empty_profiles = ink_display_profile_pick(s_profiles, 0, s_bands, ARRAY_COUNT(s_bands), 25);
    TEST_ASSERT_FALSE(empty_profiles.found);
}

static void test_celsius_trusted_bounds(void) {
    TEST_ASSERT_FALSE(ink_display_profile_celsius_trusted(-11));
    TEST_ASSERT_TRUE(ink_display_profile_celsius_trusted(-10));
    TEST_ASSERT_TRUE(ink_display_profile_celsius_trusted(25));
    TEST_ASSERT_TRUE(ink_display_profile_celsius_trusted(60));
    TEST_ASSERT_FALSE(ink_display_profile_celsius_trusted(61));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_picks_first_band_below_first_max);
    RUN_TEST(test_picks_band_at_and_above_max_celsius_boundary);
    RUN_TEST(test_picks_last_band_above_last_max);
    RUN_TEST(test_single_band_covers_all_temperatures);
    RUN_TEST(test_unknown_profile_id_returns_not_found);
    RUN_TEST(test_missing_push_profile_does_not_fall_back_to_otp);
    RUN_TEST(test_empty_bands_or_null_returns_not_found);
    RUN_TEST(test_celsius_trusted_bounds);
    return UNITY_END();
}
