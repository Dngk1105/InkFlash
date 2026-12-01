/* Design: docs/design/display/display.md */

/* Host test: runs on the PC with gcc and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_display_profile.h"
#include "unity.h"

void setUp(void) {
}

void tearDown(void) {
}

static void test_room_temperature_is_trusted(void) {
    TEST_ASSERT_TRUE(ink_display_profile_celsius_trusted(25));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_room_temperature_is_trusted);
    return UNITY_END();
}
