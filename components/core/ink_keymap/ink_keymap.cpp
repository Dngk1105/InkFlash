/* Design: docs/design/input/input.md */
#include "ink_keymap.h"
#include "ink_gesture.hpp"

#include <cstring>
#include <span>

namespace {

/* Entries of a table, clamped to INK_KEYMAP_ENTRY_MAX; empty for a null table. */
std::span<const ink_keymap_entry_t> entries_of(const ink_keymap_table_t *table) {
    if (table == nullptr) { return {}; }
    return {table->entries, std::min<size_t>(table->count, INK_KEYMAP_ENTRY_MAX)};
}

/* ---- Compare gestures ---- */

bool gesture_equal(const ink_gesture_t &a, const ink_gesture_t &b) {
    return a.modifier == b.modifier && a.source == b.source && a.button == b.button && a.type == b.type;
}

bool gesture_is_reserved(const ink_gesture_t &g) {
    return g.source == INK_GESTURE_SOURCE_BUTTON && (g.type == INK_GESTURE_TYPE_HOLD_AB_SHORT || g.type == INK_GESTURE_TYPE_HOLD_AB_LONG);
}

/* ---- Lookup ---- */

bool table_find(const ink_keymap_table_t *table, const ink_gesture_t &gesture, ink_keymap_command_t &out_command) {
    for (const ink_keymap_entry_t &entry : entries_of(table)) {
        if (gesture_equal(entry.gesture, gesture)) {
            out_command = entry.command;
            return true;
        }
    }
    return false;
}

/* ---- Validate ---- */

ink_keymap_error_t validate_table(const ink_keymap_table_t &table) {
    if (table.count > INK_KEYMAP_ENTRY_MAX) { return INK_KEYMAP_ERROR_COUNT; }
    const auto entries = entries_of(&table);
    for (size_t i = 0; i < entries.size(); i++) {
        if (gesture_is_reserved(entries[i].gesture)) { return INK_KEYMAP_ERROR_RESERVED; }
        for (const ink_keymap_entry_t &earlier : entries.first(i)) {
            if (gesture_equal(entries[i].gesture, earlier.gesture)) { return INK_KEYMAP_ERROR_DUPLICATE; }
        }
    }
    return INK_KEYMAP_OK;
}

/* ---- Wait mask ---- */

uint8_t table_wait_mask(const ink_keymap_table_t *table, ink_gesture_button_t button) {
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

bool ink_keymap_lookup(const ink_keymap_table_t *scene, const ink_keymap_table_t *app, const ink_gesture_t *gesture,
                       ink_keymap_command_t *out_command) {
    if (gesture == nullptr || out_command == nullptr) { return false; }
    return table_find(scene, *gesture, *out_command) || table_find(app, *gesture, *out_command);
}

ink_keymap_error_t ink_keymap_validate(const ink_keymap_table_t *scene, const ink_keymap_table_t *app) {
    if (app == nullptr) { return INK_KEYMAP_ERROR_ARGUMENT; }
    ink_keymap_error_t error = validate_table(*app);
    if (error != INK_KEYMAP_OK) { return error; }
    if (scene != nullptr) {
        error = validate_table(*scene);
        if (error != INK_KEYMAP_OK) { return error; }
    }

    /* BACK must be reachable: a BACK entry of the scene table, or a BACK entry of the app table the scene does
     * not override. */
    for (const ink_keymap_entry_t &entry : entries_of(app)) {
        ink_keymap_command_t effective;
        if (ink_keymap_lookup(scene, app, &entry.gesture, &effective) && effective == INK_KEYMAP_COMMAND_BACK) { return INK_KEYMAP_OK; }
    }
    for (const ink_keymap_entry_t &entry : entries_of(scene)) {
        if (entry.command == INK_KEYMAP_COMMAND_BACK) { return INK_KEYMAP_OK; }
    }
    return INK_KEYMAP_ERROR_NO_BACK;
}

ink_keymap_error_t ink_keymap_reset(ink_keymap_table_t *table, const ink_keymap_table_t *defaults) {
    if (table == nullptr || defaults == nullptr) { return INK_KEYMAP_ERROR_ARGUMENT; }
    std::memcpy(table, defaults, sizeof(*table));
    return INK_KEYMAP_OK;
}

ink_gesture_wait_mask_t ink_keymap_wait_mask(const ink_keymap_table_t *scene, const ink_keymap_table_t *app, ink_gesture_button_t button) {
    if (!ink::gesture_index_of_button(button)) { return INK_GESTURE_WAIT_NONE; }
    return static_cast<ink_gesture_wait_mask_t>(table_wait_mask(scene, button) | table_wait_mask(app, button));
}
