/* Design: docs/design/input/input.md */
#pragma once

/*
 * Types shared by keymap, system, and C/C++ apps. Types only, no logic, no ESP-IDF include.
 */
#include "ink_gesture_types.h"

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Command ---- */
/*
 * WARN: keymap tables store these as numbers. Shared commands take only the free codes 4..15; app commands start at
 * INK_KEYMAP_COMMAND_APP_BASE, e.g. (ink_keymap_command_t)(INK_KEYMAP_COMMAND_APP_BASE + 1).
 */

typedef enum : uint8_t {
    INK_KEYMAP_COMMAND_NEXT     = 0,
    INK_KEYMAP_COMMAND_PREV     = 1,
    INK_KEYMAP_COMMAND_SELECT   = 2,
    INK_KEYMAP_COMMAND_BACK     = 3,
    INK_KEYMAP_COMMAND_APP_BASE = 16,
} ink_keymap_command_t;

/* ---- Keymap table ---- */

#define INK_KEYMAP_ENTRY_MAX 32

typedef struct {
    ink_gesture_t        gesture;
    ink_keymap_command_t command;
} ink_keymap_entry_t;

/** App table, or scene table (only the entries that differ from the app table). The caller owns and edits it. */
typedef struct {
    uint8_t            count;
    ink_keymap_entry_t entries[INK_KEYMAP_ENTRY_MAX];
} ink_keymap_table_t;

#ifdef __cplusplus
}
#endif
