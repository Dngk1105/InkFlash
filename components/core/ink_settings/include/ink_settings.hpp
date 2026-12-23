/* Design: docs/design/app-framework.md */
#pragma once

/*
 * What the user chose in Settings: one struct, its defaults, its stored form (version and CRC) and the store that keeps
 * the current one. Storage is injected, so host tests run without flash. Pure C++23, no heap.
 */
#include "ink_keymap.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace ink {

/* ---- Values ---- */

/** Text size of the answer side of a card. NOTE: stored in flash; append only. */
enum class CardSize : uint8_t {
    Small = 0,
    Medium,
    Large,
};

inline constexpr std::array<uint8_t, 6>  kSleepMinuteOptions{1, 2, 5, 10, 15, 30}; /**< idle time before sleep, minutes */
inline constexpr std::array<uint16_t, 3> kHoldShortOptionsMs{400, 600, 800};       /**< short hold threshold, ms */

struct Settings {
    bool           landscape     = false; /**< screen turned 90°, button B on top */
    bool           bar_hidden    = false; /**< the bar takes no space and shows nothing */
    bool           press_glyph   = true;  /**< a press shows its glyph too, not only holds */
    CardSize       card_size     = CardSize::Medium;
    uint8_t        sleep_minutes = kSleepMinuteOptions[0]; /**< one of kSleepMinuteOptions */
    uint16_t       hold_short_ms = kHoldShortOptionsMs[1]; /**< one of kHoldShortOptionsMs */
    KeymapBindings bindings      = kDefaultBindings;       /**< gestures of the shared commands, indexed by command */
};

/**
 * @brief Check every value.
 * @return True when every value is one the menu offers and the bindings are usable.
 */
[[nodiscard]] bool settings_are_valid(const Settings &settings) noexcept;

/* ---- Stored form ---- */

inline constexpr size_t kSettingsBytes = 40; /**< size of the stored form, header and CRC included */

/** Stored bytes, little endian: magic, version, length, values, CRC32 of everything before it. */
using SettingsBytes = std::array<uint8_t, kSettingsBytes>;

/** @brief Encode for flash. */
[[nodiscard]] SettingsBytes settings_encode(const Settings &settings) noexcept;

/**
 * @brief Decode bytes read from flash.
 * @return Decoded settings; std::nullopt when the bytes are damaged, of another version, or not valid.
 */
[[nodiscard]] std::optional<Settings> settings_decode(std::span<const uint8_t> bytes) noexcept;

/* ---- Store ---- */

/** Where the bytes are kept; implemented by ink_storage and by host tests. */
class SettingsStorage {
  public:
    virtual ~SettingsStorage() = default;

    /** @brief Read the stored bytes. @return False when there are none. @par Called from SettingsStore::load(). */
    [[nodiscard]] virtual bool load_settings(std::span<uint8_t> out) noexcept = 0;

    /** @brief Write the bytes so that a power cut leaves the old or the new ones. @par Called from SettingsStore::save(). */
    [[nodiscard]] virtual bool save_settings(std::span<const uint8_t> bytes) noexcept = 0;
};

/** The current settings. One object for the whole program, handed out in ink::Services; main task only. */
class SettingsStore {
  public:
    /** @param storage Must outlive the store. */
    explicit constexpr SettingsStore(SettingsStorage &storage) noexcept : storage_(storage) {
    }

    /** @brief Read from storage; missing or damaged bytes give the defaults. @par Called from app_main, before system starts. */
    void load() noexcept;

    /** @brief Current settings. */
    [[nodiscard]] const Settings &get() const noexcept {
        return settings_;
    }

    /**
     * @brief Replace the current settings and store them.
     * @par Called from
     * Main task (Settings app), which then calls ink::system::apply_settings().
     * @return False when `next` is not valid (nothing changes) or could not be stored (it is used until power off).
     */
    [[nodiscard]] bool save(const Settings &next) noexcept;

  private:
    SettingsStorage &storage_;
    Settings         settings_{};
};

} // namespace ink
