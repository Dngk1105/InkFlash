/* Design: docs/design/app-framework.md */

/* Host test: runs on the PC with g++ (-std=c++23) and the Unity copy from ESP-IDF. */
#include "ink_settings.hpp"
#include "unity.h"

#include <algorithm>
#include <utility>

namespace {

/* Flash stand-in: keeps the bytes, can be told to fail. */
class MemoryStorage final : public ink::SettingsStorage {
  public:
    bool load_settings(std::span<uint8_t> out) noexcept override {
        if (!has_bytes) { return false; }
        std::ranges::copy(bytes, out.begin());
        return true;
    }

    bool save_settings(std::span<const uint8_t> in) noexcept override {
        if (fails) { return false; }
        std::ranges::copy(in, bytes.begin());
        has_bytes = true;
        return true;
    }

    ink::SettingsBytes bytes{};
    bool               has_bytes = false;
    bool               fails     = false;
};

ink::Settings changed_settings() {
    ink::Settings settings{};
    settings.landscape           = true;
    settings.bar_hidden          = true;
    settings.press_glyph         = false;
    settings.card_size           = ink::CardSize::Large;
    settings.sleep_minutes       = 15;
    settings.hold_short_ms       = 800;
    const ink_gesture_t double_a = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A,
                                    INK_GESTURE_TYPE_DOUBLE_PRESS};
    TEST_ASSERT_TRUE(ink::keymap_rebind(settings.bindings, INK_KEYMAP_COMMAND_BACK, double_a));
    return settings;
}

} // namespace

void setUp(void) {
}

void tearDown(void) {
}

/* Purpose: every value survives a power cycle.
 * Does: saves changed settings through one store, loads them with another, compares each value. */
static void test_save_then_load(void) {
    MemoryStorage       storage;
    ink::SettingsStore  first{storage};
    const ink::Settings wanted = changed_settings();
    TEST_ASSERT_TRUE(first.save(wanted));

    ink::SettingsStore second{storage};
    second.load();
    const ink::Settings &got = second.get();
    TEST_ASSERT_TRUE(got.landscape && got.bar_hidden && !got.press_glyph);
    TEST_ASSERT_EQUAL(std::to_underlying(ink::CardSize::Large), std::to_underlying(got.card_size));
    TEST_ASSERT_EQUAL(15, got.sleep_minutes);
    TEST_ASSERT_EQUAL(800, got.hold_short_ms);
    for (size_t i = 0; i < got.bindings.size(); i++) { TEST_ASSERT_TRUE(ink::keymap_same_gesture(wanted.bindings[i], got.bindings[i])); }
}

/* Purpose: no file, or a damaged one, must give the defaults and never garbage.
 * Does: loads from an empty storage, then flips every single stored byte in turn. */
static void test_damage_gives_defaults(void) {
    MemoryStorage      storage;
    ink::SettingsStore store{storage};
    store.load();
    TEST_ASSERT_EQUAL(ink::Settings{}.sleep_minutes, store.get().sleep_minutes);

    const ink::SettingsBytes good = ink::settings_encode(changed_settings());
    TEST_ASSERT_TRUE(ink::settings_decode(good).has_value());
    for (size_t i = 0; i < good.size(); i++) {
        ink::SettingsBytes bad = good;
        bad[i] ^= 0x10;
        TEST_ASSERT_FALSE(ink::settings_decode(bad).has_value());
    }
    TEST_ASSERT_FALSE(ink::settings_decode(std::span<const uint8_t>{good}.first(good.size() - 1)).has_value());
}

/* Purpose: a value the menu does not offer is rejected, also when the CRC is right.
 * Does: encodes settings with a bad sleep time, a bad hold time, and two commands on one gesture. */
static void test_invalid_values(void) {
    ink::Settings sleep{};
    sleep.sleep_minutes = 0;
    ink::Settings hold{};
    hold.hold_short_ms = 5000;
    ink::Settings twice{};
    twice.bindings[INK_KEYMAP_COMMAND_BACK] = twice.bindings[INK_KEYMAP_COMMAND_NEXT];
    MemoryStorage      storage;
    ink::SettingsStore store{storage};
    for (const ink::Settings &settings : {sleep, hold, twice}) {
        TEST_ASSERT_FALSE(store.save(settings));
        TEST_ASSERT_FALSE(ink::settings_decode(ink::settings_encode(settings)).has_value());
    }
    TEST_ASSERT_FALSE(storage.has_bytes);
}

/* Purpose: a full or broken flash is reported, and the choice still works until power off.
 * Does: saves while the storage fails. */
static void test_storage_failure(void) {
    MemoryStorage storage;
    storage.fails = true;
    ink::SettingsStore store{storage};
    TEST_ASSERT_FALSE(store.save(changed_settings()));
    TEST_ASSERT_TRUE(store.get().landscape);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_save_then_load);
    RUN_TEST(test_damage_gives_defaults);
    RUN_TEST(test_invalid_values);
    RUN_TEST(test_storage_failure);
    return UNITY_END();
}
