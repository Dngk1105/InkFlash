/* Design: docs/design/input/input.md */
#include "ink_keymap.hpp"
#include "ink_gesture.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#include <span>

namespace ink {
namespace {

/* Entries of a table, clamped to INK_KEYMAP_ENTRY_MAX; empty for a null table. */
std::span<const ink_keymap_entry_t> entries_of(const ink_keymap_table_t *table) noexcept {
    if (table == nullptr) { return {}; }
    return {table->entries, std::min<std::size_t>(table->count, INK_KEYMAP_ENTRY_MAX)};
}

/* ---- Compare gestures ---- */

bool gesture_is_reserved(const ink_gesture_t &g) noexcept {
    return g.source == INK_GESTURE_SOURCE_BUTTON && (g.type == INK_GESTURE_TYPE_HOLD_AB_SHORT || g.type == INK_GESTURE_TYPE_HOLD_AB_LONG);
}

/* ---- Lookup ---- */

std::optional<ink_keymap_command_t> table_find(const ink_keymap_table_t *table, const ink_gesture_t &gesture) noexcept {
    for (const ink_keymap_entry_t &entry : entries_of(table)) {
        if (keymap_same_gesture(entry.gesture, gesture)) { return entry.command; }
    }
    return std::nullopt;
}

/* ---- Validate ---- */

KeymapStatus validate_table(const ink_keymap_table_t &table) noexcept {
    if (table.count > INK_KEYMAP_ENTRY_MAX) { return std::unexpected(KeymapError::Count); }
    const std::span<const ink_keymap_entry_t> entries = entries_of(&table);
    for (std::size_t i = 0; i < entries.size(); i++) {
        if (gesture_is_reserved(entries[i].gesture)) { return std::unexpected(KeymapError::Reserved); }
        for (const ink_keymap_entry_t &earlier : entries.first(i)) {
            if (keymap_same_gesture(entries[i].gesture, earlier.gesture)) { return std::unexpected(KeymapError::Duplicate); }
        }
    }
    return {};
}

/* ---- Wait mask ---- */

uint8_t table_wait_mask(const ink_keymap_table_t *table, ink_gesture_button_t button) noexcept {
    uint8_t mask = INK_GESTURE_WAIT_NONE;
    for (const ink_keymap_entry_t &entry : entries_of(table)) {
        const ink_gesture_t &g = entry.gesture;
        if (g.source != INK_GESTURE_SOURCE_BUTTON) { continue; }
        if (g.type == INK_GESTURE_TYPE_DOUBLE_PRESS && g.button == button) { mask |= INK_GESTURE_WAIT_DOUBLE; }
        if ((static_cast<uint8_t>(g.modifier) & static_cast<uint8_t>(button)) != 0) { mask |= INK_GESTURE_WAIT_MODIFIER; }
    }
    return mask;
}

} // namespace

std::optional<ink_keymap_command_t> keymap_lookup(const ink_keymap_table_t *scene, const ink_keymap_table_t &app,
                                                  const ink_gesture_t &gesture) noexcept {
    if (const std::optional<ink_keymap_command_t> command = table_find(scene, gesture)) { return command; }
    return table_find(&app, gesture);
}

KeymapStatus keymap_validate(const ink_keymap_table_t *scene, const ink_keymap_table_t &app) noexcept {
    if (const KeymapStatus status = validate_table(app); !status) { return status; }
    if (scene != nullptr) {
        if (const KeymapStatus status = validate_table(*scene); !status) { return status; }
    }

    /* BACK must be reachable: a BACK entry of the scene table, or a BACK entry of the app table the scene does
     * not override. */
    for (const ink_keymap_entry_t &entry : entries_of(&app)) {
        const std::optional<ink_keymap_command_t> effective = keymap_lookup(scene, app, entry.gesture);
        if (effective && *effective == INK_KEYMAP_COMMAND_BACK) { return {}; }
    }
    for (const ink_keymap_entry_t &entry : entries_of(scene)) {
        if (entry.command == INK_KEYMAP_COMMAND_BACK) { return {}; }
    }
    return std::unexpected(KeymapError::NoBack);
}

ink_gesture_wait_mask_t keymap_wait_mask(const ink_keymap_table_t *scene, const ink_keymap_table_t &app,
                                         ink_gesture_button_t button) noexcept {
    if (!gesture_index_of_button(button)) { return INK_GESTURE_WAIT_NONE; }
    return static_cast<ink_gesture_wait_mask_t>(table_wait_mask(scene, button) | table_wait_mask(&app, button));
}

/* ---- Gestures of the shared commands ---- */

bool keymap_same_gesture(const ink_gesture_t &a, const ink_gesture_t &b) noexcept {
    return a.modifier == b.modifier && a.source == b.source && a.button == b.button && a.type == b.type;
}

namespace {

/* A gesture the user may pick: A+B only as a press; with a modifier, the other button only as a press. */
bool gesture_is_bindable(const ink_gesture_t &g) noexcept {
    if (g.source != INK_GESTURE_SOURCE_BUTTON || gesture_is_reserved(g) || g.type > INK_GESTURE_TYPE_HOLD_LONG) { return false; }
    if (g.button == INK_GESTURE_BUTTON_AB) { return g.modifier == INK_GESTURE_MODIFIER_NONE && g.type == INK_GESTURE_TYPE_PRESS; }
    if (g.button != INK_GESTURE_BUTTON_A && g.button != INK_GESTURE_BUTTON_B) { return false; }
    if (g.modifier == INK_GESTURE_MODIFIER_NONE) { return true; }
    const uint8_t other = INK_GESTURE_BUTTON_AB ^ static_cast<uint8_t>(g.button);
    return static_cast<uint8_t>(g.modifier) == other && g.type == INK_GESTURE_TYPE_PRESS;
}

} // namespace

bool keymap_bindings_valid(const KeymapBindings &bindings) noexcept {
    for (size_t i = 0; i < bindings.size(); i++) {
        if (!gesture_is_bindable(bindings[i])) { return false; }
        for (size_t j = 0; j < i; j++) {
            if (keymap_same_gesture(bindings[i], bindings[j])) { return false; }
        }
    }
    return true;
}

bool keymap_rebind(KeymapBindings &bindings, ink_keymap_command_t command, const ink_gesture_t &gesture) noexcept {
    if (command >= bindings.size() || !gesture_is_bindable(gesture)) { return false; }
    for (ink_gesture_t &other : bindings) {
        if (keymap_same_gesture(other, gesture)) { other = bindings[command]; }
    }
    bindings[command] = gesture;
    return true;
}

ink_keymap_table_t keymap_bind(const ink_keymap_table_t &table, const KeymapBindings &bindings) noexcept {
    ink_keymap_table_t bound = table;
    for (ink_keymap_entry_t &entry : std::span{bound.entries}.first(entries_of(&table).size())) {
        if (entry.command < bindings.size()) { entry.gesture = bindings[entry.command]; }
    }
    return bound;
}

} // namespace ink
