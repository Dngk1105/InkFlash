/* Design: docs/design/input/input.md */
#pragma once

/*
 * Gesture -> command through the scene table and the app table. Stateless: system owns the tables.
 * Pure C++23, zero ESP-IDF include, zero heap allocation.
 */
#include "ink_keymap_types.h"
#include <cstdint>
#include <expected>
#include <optional>

namespace ink {

/** Why a keymap table is rejected. */
enum class KeymapError : uint8_t {
    Count,     /**< count exceeds INK_KEYMAP_ENTRY_MAX */
    Reserved,  /**< an entry maps HOLD_AB_SHORT or HOLD_AB_LONG (reserved for system) */
    Duplicate, /**< one gesture in two entries of the same table */
    NoBack,    /**< no gesture looks up to BACK */
};

/** Result of keymap_validate(). */
using KeymapStatus = std::expected<void, KeymapError>;

/* scene may be nullptr (no scene table); app is always present. */

/**
 * @brief Look up the command of a gesture: scene table first, then app table.
 * @par Called from
 * Main task (system), for every gesture except HOLD_AB_SHORT and HOLD_AB_LONG.
 * @param scene May be nullptr.
 * @return Command, or std::nullopt if neither table maps the gesture (the gesture is dropped).
 */
[[nodiscard]] std::optional<ink_keymap_command_t> keymap_lookup(const ink_keymap_table_t *scene, const ink_keymap_table_t &app,
                                                                const ink_gesture_t &gesture) noexcept;

/**
 * @brief Validate the effective table (scene table over app table).
 * @par Called from
 * Main task (system), before accepting a table the user edited, and when an app declares a scene table.
 * @param scene May be nullptr.
 * @retval KeymapError::Count a table has count > INK_KEYMAP_ENTRY_MAX.
 * @retval KeymapError::Reserved a table maps HOLD_AB_SHORT or HOLD_AB_LONG.
 * @retval KeymapError::Duplicate a table has the same gesture twice.
 * @retval KeymapError::NoBack no gesture looks up to BACK.
 */
[[nodiscard]] KeymapStatus keymap_validate(const ink_keymap_table_t *scene, const ink_keymap_table_t &app) noexcept;

/**
 * @brief Compute the wait mask of one button from the tables in use.
 *
 * Counts app entries the scene overrides too, so the mask may enable more than needed, never less.
 * @par Called from
 * Main task (system), to pass to ink_input_set_wait_mask() when an app opens or the scene changes.
 * @param scene May be nullptr.
 * @return INK_GESTURE_WAIT_* bits; INK_GESTURE_WAIT_NONE if button is not A or B.
 */
[[nodiscard]] ink_gesture_wait_mask_t keymap_wait_mask(const ink_keymap_table_t *scene, const ink_keymap_table_t &app,
                                                       ink_gesture_button_t button) noexcept;

} // namespace ink
