/* Design: docs/design/code-structure.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. */
#include "ink_cpp_example.hpp"
#include "unity.h"

#include <array>
#include <utility>

void setUp(void) {
}

void tearDown(void) {
}

static void test_init_rejects_zero_limit(void) {
    ink::Example ex;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleError::InvalidArgument), std::to_underlying(ex.init(0)));
}

static void test_handle_requires_init(void) {
    ink::Example                ex;
    constexpr ink::ExampleEvent tick{ink::ExampleEventType::Tick, 0};
    const auto                  action = ex.handle(tick);
    TEST_ASSERT_FALSE(action.has_value());
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleError::InvalidArgument), std::to_underlying(action.error()));
}

static void test_notify_after_limit_ticks(void) {
    ink::Example ex;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleError::Ok), std::to_underlying(ex.init(3)));
    constexpr ink::ExampleEvent tick{ink::ExampleEventType::Tick, 0};
    for (int i = 0; i < 2; i++) {
        const auto action = ex.handle(tick);
        TEST_ASSERT_TRUE(action.has_value());
        TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleAction::None), std::to_underlying(*action));
    }
    const auto action = ex.handle(tick);
    TEST_ASSERT_TRUE(action.has_value());
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleAction::Notify), std::to_underlying(*action));
    TEST_ASSERT_EQUAL_UINT32(0, ex.count());
}

static void test_reset_clears_count(void) {
    ink::Example ex;
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleError::Ok), std::to_underlying(ex.init(2)));
    constexpr std::array<ink::ExampleEvent, 3> seq{
        {
         {ink::ExampleEventType::Tick, 0},
         {ink::ExampleEventType::Reset, 10},
         {ink::ExampleEventType::Tick, 20},
         }
    };
    const auto action = ex.handle_batch(seq);
    TEST_ASSERT_TRUE(action.has_value());
    TEST_ASSERT_EQUAL(std::to_underlying(ink::ExampleAction::None), std::to_underlying(*action));
    TEST_ASSERT_EQUAL_UINT32(1, ex.count());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_init_rejects_zero_limit);
    RUN_TEST(test_handle_requires_init);
    RUN_TEST(test_notify_after_limit_ticks);
    RUN_TEST(test_reset_clears_count);
    return UNITY_END();
}
