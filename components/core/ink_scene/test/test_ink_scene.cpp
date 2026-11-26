/* Design: docs/design/app-framework.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. One test_* function per case. */
#include "ink_scene.hpp"
#include "unity.h"

#include <array>
#include <cstring>
#include <type_traits>
#include <utility>

namespace {

using ink::kSceneStateBytes;
using State = std::array<uint8_t, kSceneStateBytes>;

constexpr State kState7{7, 0, 0, 0, 0, 0, 0, 0};
constexpr State kZeroes{};

void expect_error(ink::SceneError expected, ink::SceneError actual) {
    TEST_ASSERT_EQUAL(std::to_underlying(expected), std::to_underlying(actual));
}

void expect_state(const State &expected, const State &actual) {
    TEST_ASSERT_EQUAL_UINT8_ARRAY(expected.data(), actual.data(), kSceneStateBytes);
}

/* Byte compare of two stacks; SceneStack is trivially copyable. */
bool same_bytes(const ink::SceneStack &a, const ink::SceneStack &b) {
    static_assert(std::is_trivially_copyable_v<ink::SceneStack>);
    return std::memcmp(static_cast<const void *>(&a), static_cast<const void *>(&b), sizeof(a)) == 0;
}

} // namespace

void setUp(void) {
}

void tearDown(void) {
}

static void test_snapshot_fits_rtc_slot(void) {
    TEST_ASSERT_LESS_OR_EQUAL(40, sizeof(ink::SceneSnapshot));
}

static void test_push_up_to_max_depth_and_full(void) {
    ink::SceneStack stack;
    stack.init(0);

    expect_error(ink::SceneError::Ok, stack.push(1, kState7.data()));
    expect_error(ink::SceneError::Ok, stack.push(2, nullptr));
    expect_error(ink::SceneError::Ok, stack.push(3, nullptr));
    TEST_ASSERT_EQUAL(4, stack.depth());

    expect_error(ink::SceneError::Full, stack.push(4, nullptr));
    TEST_ASSERT_EQUAL(4, stack.depth());

    const ink::SceneEntry *top = stack.top();
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL(3, top->scene_id);
}

static void test_pop_stops_at_root(void) {
    ink::SceneStack stack;
    stack.init(0);
    expect_error(ink::SceneError::Ok, stack.push(1, nullptr));
    TEST_ASSERT_EQUAL(2, stack.depth());

    expect_error(ink::SceneError::Ok, stack.pop());
    TEST_ASSERT_EQUAL(1, stack.depth());

    expect_error(ink::SceneError::Empty, stack.pop());
    TEST_ASSERT_EQUAL(1, stack.depth());

    const ink::SceneEntry *top = stack.top();
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL(0, top->scene_id);
}

static void test_replace_overwrites_top_state_and_scene(void) {
    ink::SceneStack stack;
    stack.init(0);
    expect_error(ink::SceneError::Ok, stack.push(1, kState7.data()));
    TEST_ASSERT_EQUAL(2, stack.depth());

    expect_error(ink::SceneError::Ok, stack.replace(2, nullptr));
    TEST_ASSERT_EQUAL(2, stack.depth());

    const ink::SceneEntry *top = stack.top();
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL(2, top->scene_id);
    expect_state(kZeroes, top->state);
}

static void test_reset_drops_above_root_and_keeps_root_state(void) {
    ink::SceneStack stack;
    stack.init(0);
    const State state0{5, 0, 0, 0, 0, 0, 0, 0};
    expect_error(ink::SceneError::Ok, stack.replace(0, state0.data()));
    expect_error(ink::SceneError::Ok, stack.push(1, nullptr));
    expect_error(ink::SceneError::Ok, stack.push(2, nullptr));
    TEST_ASSERT_EQUAL(3, stack.depth());

    stack.reset();
    TEST_ASSERT_EQUAL(1, stack.depth());

    const ink::SceneEntry *top = stack.top();
    TEST_ASSERT_NOT_NULL(top);
    TEST_ASSERT_EQUAL(0, top->scene_id);
    expect_state(state0, top->state);
}

static void test_save_and_restore_round_trip(void) {
    ink::SceneStack stack;
    stack.init(0);
    expect_error(ink::SceneError::Ok, stack.push(1, kState7.data()));

    const ink::SceneSnapshot snapshot = stack.save();
    TEST_ASSERT_EQUAL(2, snapshot.depth);
    TEST_ASSERT_EQUAL(0, snapshot.entries[0].scene_id);
    TEST_ASSERT_EQUAL(1, snapshot.entries[1].scene_id);
    expect_state(kState7, snapshot.entries[1].state);

    ink::SceneStack restored;
    restored.init(99);
    expect_error(ink::SceneError::Ok, restored.restore(snapshot, 2));
    TEST_ASSERT_EQUAL(2, restored.depth());

    const ink::SceneEntry *entry0 = restored.at(0);
    TEST_ASSERT_NOT_NULL(entry0);
    TEST_ASSERT_EQUAL(0, entry0->scene_id);

    const ink::SceneEntry *entry1 = restored.at(1);
    TEST_ASSERT_NOT_NULL(entry1);
    TEST_ASSERT_EQUAL(1, entry1->scene_id);
    expect_state(kState7, entry1->state);

    const ink::SceneStack backup = restored;
    expect_error(ink::SceneError::Snapshot, restored.restore(snapshot, 1));
    TEST_ASSERT_TRUE(same_bytes(backup, restored));
}

/* The old test passed nullptr stacks and snapshots; what is left is the depth 0 (uninitialized) stack. */
static void test_uninitialized_stack_handled_safely(void) {
    ink::SceneStack stack;
    TEST_ASSERT_EQUAL(0, stack.depth());
    TEST_ASSERT_NULL(stack.top());
    TEST_ASSERT_NULL(stack.at(0));
    expect_error(ink::SceneError::Uninitialized, stack.replace(1, nullptr));
    expect_error(ink::SceneError::Empty, stack.pop());
    TEST_ASSERT_EQUAL(0, stack.depth());

    /* An uninitialized stack saves to an all-zero snapshot. */
    const ink::SceneSnapshot snapshot = stack.save();
    TEST_ASSERT_EQUAL(0, snapshot.depth);
    const ink::SceneSnapshot zero{};
    TEST_ASSERT_EQUAL(0, std::memcmp(&snapshot, &zero, sizeof(snapshot)));

    stack.reset(); /* gives the root entry */
    TEST_ASSERT_EQUAL(1, stack.depth());
}

static void test_push_state_copy(void) {
    ink::SceneStack stack;
    stack.init(0);

    expect_error(ink::SceneError::Ok, stack.push(1, nullptr));
    const ink::SceneEntry *entry1 = stack.at(1);
    TEST_ASSERT_NOT_NULL(entry1);
    TEST_ASSERT_EQUAL(1, entry1->scene_id);
    expect_state(kZeroes, entry1->state);

    const State sample_state{0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77, 0x88};
    expect_error(ink::SceneError::Ok, stack.push(2, sample_state.data()));
    const ink::SceneEntry *entry2 = stack.at(2);
    TEST_ASSERT_NOT_NULL(entry2);
    TEST_ASSERT_EQUAL(2, entry2->scene_id);
    expect_state(sample_state, entry2->state);
}

static void test_entry_at_beyond_depth_returns_null(void) {
    ink::SceneStack stack;
    stack.init(0);
    TEST_ASSERT_EQUAL(1, stack.depth());

    TEST_ASSERT_NOT_NULL(stack.at(0));
    TEST_ASSERT_NULL(stack.at(1));
    TEST_ASSERT_NULL(stack.at(2));
    TEST_ASSERT_NULL(stack.at(ink::kSceneStackMax));
    TEST_ASSERT_NULL(stack.at(255));

    const ink::SceneStack &const_stack = stack;
    TEST_ASSERT_NOT_NULL(const_stack.at(0));
    TEST_ASSERT_NULL(const_stack.at(1));
}

static void test_restore_rejects_out_of_range_depth(void) {
    ink::SceneStack stack;
    stack.init(0);

    ink::SceneSnapshot snapshot{};
    snapshot.depth = 0;
    expect_error(ink::SceneError::Snapshot, stack.restore(snapshot, 10));

    snapshot.depth = 5;
    expect_error(ink::SceneError::Snapshot, stack.restore(snapshot, 10));

    snapshot.depth = 255;
    expect_error(ink::SceneError::Snapshot, stack.restore(snapshot, 10));
}

static void test_restore_failure_leaves_stack_unchanged(void) {
    ink::SceneStack stack;
    stack.init(0);
    const State sample_state{1, 2, 3, 4, 5, 6, 7, 8};
    expect_error(ink::SceneError::Ok, stack.push(1, sample_state.data()));

    const ink::SceneStack expected = stack;

    ink::SceneSnapshot bad_snap{};
    bad_snap.depth = 0;
    expect_error(ink::SceneError::Snapshot, stack.restore(bad_snap, 5));
    TEST_ASSERT_TRUE(same_bytes(expected, stack));

    bad_snap.depth = 5;
    expect_error(ink::SceneError::Snapshot, stack.restore(bad_snap, 5));
    TEST_ASSERT_TRUE(same_bytes(expected, stack));

    bad_snap.depth               = 1;
    bad_snap.entries[0].scene_id = 5;
    expect_error(ink::SceneError::Snapshot, stack.restore(bad_snap, 5));
    TEST_ASSERT_TRUE(same_bytes(expected, stack));
}

/* New: init zeroes unused entries, so save() has no stale bytes after pop or re-init. */
static void test_save_zeroes_unused_entries(void) {
    ink::SceneStack stack;
    stack.init(0);
    const State sample_state{1, 2, 3, 4, 5, 6, 7, 8};
    expect_error(ink::SceneError::Ok, stack.push(3, sample_state.data()));
    expect_error(ink::SceneError::Ok, stack.pop());
    ink::SceneSnapshot snapshot = stack.save();
    TEST_ASSERT_EQUAL(1, snapshot.depth);
    const ink::SceneEntry zero_entry{};
    for (size_t i = 1; i < ink::kSceneStackMax; i++) {
        TEST_ASSERT_EQUAL(0, std::memcmp(&snapshot.entries[i], &zero_entry, sizeof(zero_entry)));
    }

    expect_error(ink::SceneError::Ok, stack.push(3, sample_state.data()));
    stack.init(0);
    snapshot = stack.save();
    for (size_t i = 1; i < ink::kSceneStackMax; i++) {
        TEST_ASSERT_EQUAL(0, std::memcmp(&snapshot.entries[i], &zero_entry, sizeof(zero_entry)));
    }
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_snapshot_fits_rtc_slot);
    RUN_TEST(test_push_up_to_max_depth_and_full);
    RUN_TEST(test_pop_stops_at_root);
    RUN_TEST(test_replace_overwrites_top_state_and_scene);
    RUN_TEST(test_reset_drops_above_root_and_keeps_root_state);
    RUN_TEST(test_save_and_restore_round_trip);
    RUN_TEST(test_uninitialized_stack_handled_safely);
    RUN_TEST(test_push_state_copy);
    RUN_TEST(test_entry_at_beyond_depth_returns_null);
    RUN_TEST(test_restore_rejects_out_of_range_depth);
    RUN_TEST(test_restore_failure_leaves_stack_unchanged);
    RUN_TEST(test_save_zeroes_unused_entries);
    return UNITY_END();
}
