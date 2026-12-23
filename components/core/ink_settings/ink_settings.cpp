/* Design: docs/design/app-framework.md */
#include "ink_settings.hpp"

#include "ink_record.hpp"

#include <algorithm>
#include <utility>

namespace ink {
namespace {

constexpr uint32_t kMagic   = 0x434B4E49u; /* "INKC" in little-endian bytes */
constexpr uint16_t kVersion = 1;

/* Stored layout, byte offsets. WARN: a change needs a new kVersion and a decoder for the old one. */
constexpr size_t kMagicAt     = 0;
constexpr size_t kVersionAt   = 4;
constexpr size_t kLengthAt    = 6;
constexpr size_t kLandscapeAt = 8;
constexpr size_t kBarHiddenAt = 9;
constexpr size_t kPressAt     = 10;
constexpr size_t kCardSizeAt  = 11;
constexpr size_t kSleepAt     = 12;
constexpr size_t kReservedAt  = 13;
constexpr size_t kHoldAt      = 14;
constexpr size_t kBindingsAt  = 16;
constexpr size_t kGestureSize = 4;
constexpr size_t kCrcAt       = kSettingsBytes - 4;

static_assert(kBindingsAt + kBindingCount * kGestureSize == kCrcAt);

void write_le(std::span<uint8_t> out, size_t at, uint32_t value, size_t bytes) noexcept {
    for (size_t i = 0; i < bytes; i++) { out[at + i] = static_cast<uint8_t>(value >> (8 * i)); }
}

uint32_t read_le(std::span<const uint8_t> in, size_t at, size_t bytes) noexcept {
    uint32_t value = 0;
    for (size_t i = 0; i < bytes; i++) { value |= static_cast<uint32_t>(in[at + i]) << (8 * i); }
    return value;
}

/* A stored bool must be 0 or 1. */
bool is_flag(uint8_t value) noexcept {
    return value <= 1;
}

template <class Options, class Value> bool offers(const Options &options, Value value) noexcept {
    return std::ranges::find(options, value) != options.end();
}

} // namespace

bool settings_are_valid(const Settings &settings) noexcept {
    return offers(kSleepMinuteOptions, settings.sleep_minutes)
        && offers(kHoldShortOptionsMs, settings.hold_short_ms)
        && settings.card_size <= CardSize::Large
        && keymap_bindings_valid(settings.bindings);
}

SettingsBytes settings_encode(const Settings &settings) noexcept {
    SettingsBytes out{};
    write_le(out, kMagicAt, kMagic, 4);
    write_le(out, kVersionAt, kVersion, 2);
    write_le(out, kLengthAt, kSettingsBytes, 2);
    out[kLandscapeAt] = settings.landscape ? 1 : 0;
    out[kBarHiddenAt] = settings.bar_hidden ? 1 : 0;
    out[kPressAt]     = settings.press_glyph ? 1 : 0;
    out[kCardSizeAt]  = std::to_underlying(settings.card_size);
    out[kSleepAt]     = settings.sleep_minutes;
    out[kReservedAt]  = 0;
    write_le(out, kHoldAt, settings.hold_short_ms, 2);
    for (size_t i = 0; i < settings.bindings.size(); i++) {
        const ink_gesture_t &gesture = settings.bindings[i];
        const size_t         at      = kBindingsAt + i * kGestureSize;
        out[at]                      = std::to_underlying(gesture.modifier);
        out[at + 1]                  = std::to_underlying(gesture.source);
        out[at + 2]                  = std::to_underlying(gesture.button);
        out[at + 3]                  = std::to_underlying(gesture.type);
    }
    write_le(out, kCrcAt, record_crc32(std::span<const uint8_t>{out}.first(kCrcAt)), 4);
    return out;
}

std::optional<Settings> settings_decode(std::span<const uint8_t> bytes) noexcept {
    if (bytes.size() < kSettingsBytes) { return std::nullopt; }
    if (read_le(bytes, kMagicAt, 4) != kMagic || read_le(bytes, kVersionAt, 2) != kVersion) { return std::nullopt; }
    if (read_le(bytes, kLengthAt, 2) != kSettingsBytes) { return std::nullopt; }
    if (read_le(bytes, kCrcAt, 4) != record_crc32(bytes.first(kCrcAt))) { return std::nullopt; }
    if (!is_flag(bytes[kLandscapeAt]) || !is_flag(bytes[kBarHiddenAt]) || !is_flag(bytes[kPressAt])) { return std::nullopt; }

    Settings settings{};
    settings.landscape     = bytes[kLandscapeAt] != 0;
    settings.bar_hidden    = bytes[kBarHiddenAt] != 0;
    settings.press_glyph   = bytes[kPressAt] != 0;
    settings.card_size     = static_cast<CardSize>(bytes[kCardSizeAt]);
    settings.sleep_minutes = bytes[kSleepAt];
    settings.hold_short_ms = static_cast<uint16_t>(read_le(bytes, kHoldAt, 2));
    for (size_t i = 0; i < settings.bindings.size(); i++) {
        const size_t at      = kBindingsAt + i * kGestureSize;
        settings.bindings[i] = {
            .modifier = static_cast<ink_gesture_modifier_t>(bytes[at]),
            .source   = static_cast<ink_gesture_source_t>(bytes[at + 1]),
            .button   = static_cast<ink_gesture_button_t>(bytes[at + 2]),
            .type     = static_cast<ink_gesture_type_t>(bytes[at + 3]),
        };
    }
    if (!settings_are_valid(settings)) { return std::nullopt; }
    return settings;
}

void SettingsStore::load() noexcept {
    SettingsBytes bytes{};
    settings_ = Settings{};
    if (!storage_.load_settings(bytes)) { return; }
    if (const std::optional<Settings> stored = settings_decode(bytes)) { settings_ = *stored; }
}

bool SettingsStore::save(const Settings &next) noexcept {
    if (!settings_are_valid(next)) { return false; }
    settings_ = next;
    return storage_.save_settings(settings_encode(next));
}

} // namespace ink
