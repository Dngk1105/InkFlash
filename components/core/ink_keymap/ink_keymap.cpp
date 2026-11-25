/* Design: docs/design/input/input.md */
#include "ink_keymap.h"

extern "C" {
#include "ink_gesture.h"
}

#include <cstring>

/* ---- Compare gestures ---- */

static bool gesture_equal(const ink_gesture_t *a, const ink_gesture_t *b) {
    return a->modifier == b->modifier && a->source == b->source && a->button == b->button && a->type == b->type;
}

static bool gesture_is_reserved(const ink_gesture_t *g) {
    return g->source == INK_GESTURE_SOURCE_BUTTON
        && (g->type == INK_GESTURE_TYPE_HOLD_AB_SHORT || g->type == INK_GESTURE_TYPE_HOLD_AB_LONG);
}

/* ---- Lookup ---- */

static bool table_find(const ink_keymap_table_t *table, const ink_gesture_t *gesture, ink_keymap_command_t *out_command) {
    if (table == nullptr) { return false; }
    for (uint8_t i = 0; i < table->count && i < INK_KEYMAP_ENTRY_MAX; i++) {
        if (gesture_equal(&table->entries[i].gesture, gesture)) {
            *out_command = table->entries[i].command;
            return true;
        }
    }
    return false;
}

bool ink_keymap_lookup(const ink_keymap_table_t *scene, const ink_keymap_table_t *app, const ink_gesture_t *gesture,
                       ink_keymap_command_t *out_command) {
    if (gesture == nullptr || out_command == nullptr) { return false; }
    return table_find(scene, gesture, out_command) || table_find(app, gesture, out_command);
}

/* ---- Validate ---- */

static ink_keymap_error_t validate_table(const ink_keymap_table_t *table) {
    if (table->count > INK_KEYMAP_ENTRY_MAX) { return INK_KEYMAP_ERROR_COUNT; }
    for (uint8_t i = 0; i < table->count; i++) {
        if (gesture_is_reserved(&table->entries[i].gesture)) { return INK_KEYMAP_ERROR_RESERVED; }
        for (uint8_t j = 0; j < i; j++) {
            if (gesture_equal(&table->entries[i].gesture, &table->entries[j].gesture)) { return INK_KEYMAP_ERROR_DUPLICATE; }
        }
    }
    return INK_KEYMAP_OK;
}

ink_keymap_error_t ink_keymap_validate(const ink_keymap_table_t *scene, const ink_keymap_table_t *app) {
    if (app == nullptr) { return INK_KEYMAP_ERROR_ARGUMENT; }
    ink_keymap_error_t error = validate_table(app);
    if (error != INK_KEYMAP_OK) { return error; }
    if (scene != nullptr) {
        error = validate_table(scene);
        if (error != INK_KEYMAP_OK) { return error; }
    }

    /* BACK must be reachable: a BACK entry of the scene table, or a BACK entry of the app table the scene does
     * not override. */
    for (uint8_t i = 0; i < app->count; i++) {
        ink_keymap_command_t effective;
        if (ink_keymap_lookup(scene, app, &app->entries[i].gesture, &effective) && effective == INK_KEYMAP_COMMAND_BACK) {
            return INK_KEYMAP_OK;
        }
    }
    if (scene != nullptr) {
        for (uint8_t i = 0; i < scene->count; i++) {
            if (scene->entries[i].command == INK_KEYMAP_COMMAND_BACK) { return INK_KEYMAP_OK; }
        }
    }
    return INK_KEYMAP_ERROR_NO_BACK;
}

ink_keymap_error_t ink_keymap_reset(ink_keymap_table_t *table, const ink_keymap_table_t *defaults) {
    if (table == nullptr || defaults == nullptr) { return INK_KEYMAP_ERROR_ARGUMENT; }
    std::memcpy(table, defaults, sizeof(*table));
    return INK_KEYMAP_OK;
}

/* ---- Wait mask ---- */

static ink_gesture_wait_mask_t table_wait_mask(const ink_keymap_table_t *table, ink_gesture_button_t button) {
    uint8_t mask = INK_GESTURE_WAIT_NONE;
    if (table == nullptr) { return static_cast<ink_gesture_wait_mask_t>(mask); }
    for (uint8_t i = 0; i < table->count && i < INK_KEYMAP_ENTRY_MAX; i++) {
        const ink_gesture_t *g = &table->entries[i].gesture;
        if (g->source != INK_GESTURE_SOURCE_BUTTON) { continue; }
        if (g->type == INK_GESTURE_TYPE_DOUBLE_PRESS && g->button == button) { mask |= INK_GESTURE_WAIT_DOUBLE; }
        if ((static_cast<uint8_t>(g->modifier) & static_cast<uint8_t>(button)) != 0) { mask |= INK_GESTURE_WAIT_MODIFIER; }
    }
    return static_cast<ink_gesture_wait_mask_t>(mask);
}

ink_gesture_wait_mask_t ink_keymap_wait_mask(const ink_keymap_table_t *scene, const ink_keymap_table_t *app, ink_gesture_button_t button) {
    if (ink_gesture_index_of_button(button) < 0) { return INK_GESTURE_WAIT_NONE; }
    return static_cast<ink_gesture_wait_mask_t>(table_wait_mask(scene, button) | table_wait_mask(app, button));
}
