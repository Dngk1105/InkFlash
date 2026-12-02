/* Design: docs/design/app-framework.md */

/* Host test of the scene contract: SceneOf<State> turns the bytes of a stack entry into a typed state and back. */
#include "ink_scene.hpp"
#include "unity.h"

#include <cstdint>

namespace {

struct TwoFields {
    uint8_t  page;
    uint16_t count;
};

struct TooBig {
    uint8_t bytes[ink::kSceneStateBytes + 1];
};

static_assert(ink::SceneStateType<TwoFields>);
static_assert(!ink::SceneStateType<TooBig>, "a state larger than one stack entry is rejected");

/* Records what the base class handed to each typed call. */
class CounterScene final : public ink::SceneOf<TwoFields> {
  public:
    constexpr CounterScene() noexcept = default;

    bool             entered_restored = false;
    mutable uint16_t drawn_count      = 0;
    mutable uint16_t reported_count   = 0;

  private:
    void enter(TwoFields &state, bool restored) noexcept override {
        entered_restored = restored;
        if (!restored) { state.count = 100; }
    }

    bool command(TwoFields &state, ink_keymap_command_t command) noexcept override {
        if (command != INK_KEYMAP_COMMAND_NEXT) { return false; }
        state.count++;
        return true;
    }

    void draw(const TwoFields &state) const noexcept override {
        drawn_count = state.count;
    }

    void after_report(const TwoFields &state) const noexcept override {
        reported_count = state.count;
    }
};

/* A scene that keeps the default after_report(). */
class PlainScene final : public ink::SceneOf<TwoFields> {
  private:
    void enter(TwoFields &, bool) noexcept override {
    }

    bool command(TwoFields &, ink_keymap_command_t) noexcept override {
        return false;
    }

    void draw(const TwoFields &) const noexcept override {
    }
};

/* Scenes are static objects with constant initialization, like the scenes of an app. */
constinit CounterScene s_scene;

} // namespace

void setUp(void) {
}

void tearDown(void) {
}

void test_state_round_trip_keeps_fields_and_zero_tail() {
    const TwoFields       state{.page = 3, .count = 0x1234};
    const ink::SceneState bytes = ink::scene_state_of(state);
    const TwoFields       back  = ink::scene_state_as<TwoFields>(bytes);
    TEST_ASSERT_EQUAL_UINT8(3, back.page);
    TEST_ASSERT_EQUAL_UINT16(0x1234, back.count);
    for (size_t i = sizeof(TwoFields); i < ink::kSceneStateBytes; i++) { TEST_ASSERT_EQUAL_UINT8(0, bytes[i]); }
}

void test_enter_writes_state_back_into_bytes() {
    ink::Scene     &scene = s_scene;
    ink::SceneState bytes{};
    scene.on_enter(bytes, false);
    TEST_ASSERT_FALSE(s_scene.entered_restored);
    TEST_ASSERT_EQUAL_UINT16(100, ink::scene_state_as<TwoFields>(bytes).count);
}

void test_restored_enter_keeps_bytes() {
    ink::Scene     &scene = s_scene;
    ink::SceneState bytes = ink::scene_state_of(TwoFields{.page = 1, .count = 7});
    scene.on_enter(bytes, true);
    TEST_ASSERT_TRUE(s_scene.entered_restored);
    TEST_ASSERT_EQUAL_UINT16(7, ink::scene_state_as<TwoFields>(bytes).count);
}

void test_command_result_and_write_back() {
    ink::Scene     &scene = s_scene;
    ink::SceneState bytes = ink::scene_state_of(TwoFields{.page = 0, .count = 5});
    TEST_ASSERT_TRUE(scene.on_command(bytes, INK_KEYMAP_COMMAND_NEXT));
    TEST_ASSERT_EQUAL_UINT16(6, ink::scene_state_as<TwoFields>(bytes).count);
    TEST_ASSERT_FALSE(scene.on_command(bytes, INK_KEYMAP_COMMAND_BACK));
    TEST_ASSERT_EQUAL_UINT16(6, ink::scene_state_as<TwoFields>(bytes).count);
}

void test_draw_and_report_read_typed_state() {
    const ink::Scene     &scene = s_scene;
    const ink::SceneState bytes = ink::scene_state_of(TwoFields{.page = 0, .count = 42});
    scene.on_draw(bytes);
    scene.on_report(bytes);
    TEST_ASSERT_EQUAL_UINT16(42, s_scene.drawn_count);
    TEST_ASSERT_EQUAL_UINT16(42, s_scene.reported_count);
}

void test_default_after_report_and_keymap() {
    PlainScene            plain;
    const ink::Scene     &scene = plain;
    const ink::SceneState bytes{};
    scene.on_report(bytes); /* default: nothing happens */
    TEST_ASSERT_NULL(scene.keymap());
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_state_round_trip_keeps_fields_and_zero_tail);
    RUN_TEST(test_enter_writes_state_back_into_bytes);
    RUN_TEST(test_restored_enter_keeps_bytes);
    RUN_TEST(test_command_result_and_write_back);
    RUN_TEST(test_draw_and_report_read_typed_state);
    RUN_TEST(test_default_after_report_and_keymap);
    return UNITY_END();
}
