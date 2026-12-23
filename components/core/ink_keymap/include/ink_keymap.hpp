/* Design: docs/design/input/input.md */
#pragma once

/*
 * Gesture -> command through the scene table and the app table. Stateless: system owns the tables.
 * Pure C++23, zero ESP-IDF include, zero heap allocation.
 */
#include "ink_keymap_types.h"
#include <array>
#include <cstddef>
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

/* ---- Gestures of the shared commands ---- */
/* An app table gives every shared command its default gesture; before use, system replaces it with the one the user
 * picked, so apps never see the setting. A scene table is used as it is: its gestures are printed on the screen (turn the
 * card) or stand for a place (the four ratings), so they do not follow the setting. */

inline constexpr size_t kBindingCount = INK_KEYMAP_BINDING_COUNT;

/** Gesture of each shared command, indexed by ink_keymap_command_t. */
using KeymapBindings = std::array<ink_gesture_t, kBindingCount>;

/** A press = previous, B press = next, A short hold = back, B short hold = select, A+B press = help. */
inline constexpr KeymapBindings kDefaultBindings{
    {
     {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS},
     {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS},
     {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD_SHORT},
     {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT},
     {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_PRESS},
     }
};

/** @brief Compare two gestures. @return True when both describe the same one. */
[[nodiscard]] bool keymap_same_gesture(const ink_gesture_t &a, const ink_gesture_t &b) noexcept;

/** @brief Check a set of bindings. @return True when every gesture is one the buttons can make, none is reserved, and no two commands share
 * one. */
[[nodiscard]] bool keymap_bindings_valid(const KeymapBindings &bindings) noexcept;

/**
 * @brief Give `command` another gesture. A command that already has it takes the old gesture of `command` (swap), so
 *        every command keeps one.
 * @par Called from
 * Main task (Settings app).
 * @return False, with nothing changed, when `command` is not shared or `gesture` is reserved or not usable.
 */
[[nodiscard]] bool keymap_rebind(KeymapBindings &bindings, ink_keymap_command_t command, const ink_gesture_t &gesture) noexcept;

/**
 * @brief Copy of `table` with the gestures of `bindings` for its shared commands.
 * @par Called from
 * Main task (system), when the scene or the settings change.
 */
[[nodiscard]] ink_keymap_table_t keymap_bind(const ink_keymap_table_t &table, const KeymapBindings &bindings) noexcept;

} // namespace ink
