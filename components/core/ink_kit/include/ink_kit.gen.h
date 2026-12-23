/* Generated from Figma: design/figma/snapshot.json; hash: sha256:bdc32e7f6da29107 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* Components of the Figma page Kit. Do not edit: edit Figma, then run tools/figma2ink.py sync. */
#include "ink_ui.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Icons ---- */

extern const ink_ui_bitmap_t ink_kit_icon_bluetooth_15;
extern const ink_ui_bitmap_t ink_kit_icon_bluetooth_20;
extern const ink_ui_bitmap_t ink_kit_icon_charging_15;
extern const ink_ui_bitmap_t ink_kit_icon_charging_20;
extern const ink_ui_bitmap_t ink_kit_icon_flashcard_15;
extern const ink_ui_bitmap_t ink_kit_icon_flashcard_20;
extern const ink_ui_bitmap_t ink_kit_icon_mic_15;
extern const ink_ui_bitmap_t ink_kit_icon_mic_20;
extern const ink_ui_bitmap_t ink_kit_icon_music_15;
extern const ink_ui_bitmap_t ink_kit_icon_music_20;
extern const ink_ui_bitmap_t ink_kit_icon_offline_15;
extern const ink_ui_bitmap_t ink_kit_icon_offline_20;
extern const ink_ui_bitmap_t ink_kit_icon_settings_15;
extern const ink_ui_bitmap_t ink_kit_icon_settings_20;
extern const ink_ui_bitmap_t ink_kit_icon_sleep_15;
extern const ink_ui_bitmap_t ink_kit_icon_sleep_20;
extern const ink_ui_bitmap_t ink_kit_icon_wifi_15;
extern const ink_ui_bitmap_t ink_kit_icon_wifi_20;

/* ---- Gestures ---- */

/** Set of gestures: one bit each, drawn on top of each other. */
typedef uint32_t ink_kit_gesture_t;

enum : uint16_t {
    INK_KIT_GESTURE_NONE          = 0,
    INK_KIT_GESTURE_IDLE          = 1U << 0,
    INK_KIT_GESTURE_PRESS_A       = 1U << 1,
    INK_KIT_GESTURE_PRESS_B       = 1U << 2,
    INK_KIT_GESTURE_DOUBLE_A      = 1U << 3,
    INK_KIT_GESTURE_DOUBLE_B      = 1U << 4,
    INK_KIT_GESTURE_HOLD_SHORT_A  = 1U << 5,
    INK_KIT_GESTURE_HOLD_SHORT_B  = 1U << 6,
    INK_KIT_GESTURE_HOLD_A        = 1U << 7,
    INK_KIT_GESTURE_HOLD_B        = 1U << 8,
    INK_KIT_GESTURE_HOLD_LONG_A   = 1U << 9,
    INK_KIT_GESTURE_HOLD_LONG_B   = 1U << 10,
    INK_KIT_GESTURE_MOD_A_PRESS_B = 1U << 11,
    INK_KIT_GESTURE_MOD_B_PRESS_A = 1U << 12,
    INK_KIT_GESTURE_PRESS_AB      = 1U << 13,
    INK_KIT_GESTURE_HOLD_AB_SHORT = 1U << 14,
    INK_KIT_GESTURE_HOLD_AB_LONG  = 1U << 15,
};

#define INK_KIT_GESTURE_COUNT 16

/** Glyph by bit number, then by orientation (1 = landscape), then by size (0 = 15 px, 1 = 20 px). */
extern const ink_ui_bitmap_t ink_kit_gesture_bitmaps[INK_KIT_GESTURE_COUNT][2][2];

/* ---- Components ---- */
/* Every function draws into `rect`, does not clear the background unless the component has a fill, and returns the
 * width of `rect` and the height of the drawn variant. Main task only. */

typedef struct {
    uint8_t level;
} ink_kit_signal_t;

ink_ui_size_t ink_kit_signal(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_signal_t *props);

typedef struct {
    uint8_t level;
} ink_kit_battery_t;

ink_ui_size_t ink_kit_battery(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_battery_t *props);

typedef struct {
    const ink_ui_bitmap_t *icon;
    ink_kit_signal_t       signal;
    ink_kit_battery_t      battery;
} ink_kit_status_icon_t;

ink_ui_size_t ink_kit_status_icon(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_status_icon_t *props);

typedef struct {
    uint8_t steps;
    uint8_t value;
} ink_kit_segment_edit_t;

ink_ui_size_t ink_kit_segment_edit(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_segment_edit_t *props);

typedef struct {
    uint8_t pages;
    uint8_t current;
} ink_kit_segment_page_t;

ink_ui_size_t ink_kit_segment_page(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_segment_page_t *props);

typedef struct {
    const char       *label;
    ink_kit_gesture_t gesture;
} ink_kit_hint_t;

ink_ui_size_t ink_kit_hint(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_hint_t *props);

typedef enum : uint8_t {
    INK_KIT_HEADER_TONE_PLAIN,
    INK_KIT_HEADER_TONE_STRONG,
} ink_kit_header_tone_t;

typedef struct {
    const char           *title;
    const char           *side;
    ink_kit_header_tone_t tone;
} ink_kit_header_t;

ink_ui_size_t ink_kit_header(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_header_t *props);

typedef enum : uint8_t {
    INK_KIT_LIST_ROW_STATE_IDLE,
    INK_KIT_LIST_ROW_STATE_FOCUS,
    INK_KIT_LIST_ROW_STATE_EDIT_SHORT,
    INK_KIT_LIST_ROW_STATE_EDIT_LONG,
} ink_kit_list_row_state_t;

typedef struct {
    const char              *label;
    const char              *value;
    ink_kit_list_row_state_t state;
    ink_kit_segment_edit_t   steps;
} ink_kit_list_row_t;

ink_ui_size_t ink_kit_list_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_list_row_t *props);

typedef enum : uint8_t {
    INK_KIT_MENU_ROW_STATE_IDLE,
    INK_KIT_MENU_ROW_STATE_FOCUS,
} ink_kit_menu_row_state_t;

typedef struct {
    const char              *label;
    const ink_ui_bitmap_t   *icon;
    ink_kit_menu_row_state_t state;
} ink_kit_menu_row_t;

ink_ui_size_t ink_kit_menu_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_menu_row_t *props);

typedef enum : uint8_t {
    INK_KIT_GESTURE_ROW_STATE_IDLE,
    INK_KIT_GESTURE_ROW_STATE_FOCUS,
    INK_KIT_GESTURE_ROW_STATE_CAPTURE,
} ink_kit_gesture_row_state_t;

typedef struct {
    const char                 *label;
    ink_kit_gesture_t           gesture;
    ink_kit_gesture_row_state_t state;
} ink_kit_gesture_row_t;

ink_ui_size_t ink_kit_gesture_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_gesture_row_t *props);

typedef struct {
    const char *label;
    const char *value;
} ink_kit_info_row_t;

ink_ui_size_t ink_kit_info_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_info_row_t *props);

typedef struct {
    const char       *label;
    const char       *side;
    ink_kit_gesture_t gesture;
} ink_kit_help_row_t;

ink_ui_size_t ink_kit_help_row(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_help_row_t *props);

typedef struct {
    const char *value;
    const char *label;
} ink_kit_stat_t;

ink_ui_size_t ink_kit_stat(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_stat_t *props);

typedef struct {
    const char *value;
    const char *label;
} ink_kit_stat_hero_t;

ink_ui_size_t ink_kit_stat_hero(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_stat_hero_t *props);

typedef enum : uint8_t {
    INK_KIT_SYSTEM_BAR_LEFT_NONE,
    INK_KIT_SYSTEM_BAR_LEFT_HINT,
    INK_KIT_SYSTEM_BAR_LEFT_NOTICE,
} ink_kit_system_bar_left_t;

typedef struct {
    const char               *text;
    ink_kit_gesture_t         gesture;
    ink_kit_gesture_t         hint_gesture;
    ink_kit_system_bar_left_t left;
    ink_kit_status_icon_t     status;
} ink_kit_system_bar_t;

ink_ui_size_t ink_kit_system_bar(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_system_bar_t *props);

typedef struct {
    const char       *label;
    const char       *interval;
    ink_kit_gesture_t gesture;
} ink_kit_rating_cell_t;

ink_ui_size_t ink_kit_rating_cell(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_rating_cell_t *props);

typedef struct {
    ink_kit_rating_cell_t again;
    ink_kit_rating_cell_t good;
    ink_kit_rating_cell_t hard;
    ink_kit_rating_cell_t easy;
} ink_kit_rating_grid_t;

ink_ui_size_t ink_kit_rating_grid(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_rating_grid_t *props);

typedef struct {
    const char    *title;
    const char    *body;
    ink_kit_hint_t hint;
} ink_kit_message_t;

ink_ui_size_t ink_kit_message(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_message_t *props);

typedef enum : uint8_t {
    INK_KIT_HOME_SLOT_COUNT_NUMBERS_NARROW,
    INK_KIT_HOME_SLOT_COUNT_NUMBERS_WIDE,
} ink_kit_home_slot_count_numbers_t;

typedef struct {
    const char                       *title;
    const char                       *name_1;
    const char                       *num_1;
    const char                       *name_2;
    const char                       *num_2;
    const char                       *last;
    ink_kit_home_slot_count_numbers_t numbers;
    ink_kit_stat_hero_t               count;
} ink_kit_home_slot_count_t;

ink_ui_size_t ink_kit_home_slot_count(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_count_t *props);

typedef struct {
    const char *title;
    const char *body;
} ink_kit_home_slot_message_t;

ink_ui_size_t ink_kit_home_slot_message(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_message_t *props);

typedef struct {
    const char *title;
    const char *word;
    const char *ipa;
    const char *meaning;
    const char *tomorrow;
    const char *last;
} ink_kit_home_slot_word_t;

ink_ui_size_t ink_kit_home_slot_word(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_home_slot_word_t *props);

typedef enum : uint8_t {
    INK_KIT_WORD_TITLE_FIT_LARGE,
    INK_KIT_WORD_TITLE_FIT_SMALL,
    INK_KIT_WORD_TITLE_FIT_TWO_LINES,
} ink_kit_word_title_fit_t;

typedef struct {
    const char              *word;
    ink_kit_word_title_fit_t fit;
} ink_kit_word_title_t;

ink_ui_size_t ink_kit_word_title(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_word_title_t *props);

typedef enum : uint8_t {
    INK_KIT_WORD_HEAD_FIT_LARGE,
    INK_KIT_WORD_HEAD_FIT_SMALL,
    INK_KIT_WORD_HEAD_FIT_TWO_LINES,
} ink_kit_word_head_fit_t;

typedef struct {
    const char             *word;
    const char             *ipa;
    ink_kit_word_head_fit_t fit;
} ink_kit_word_head_t;

ink_ui_size_t ink_kit_word_head(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_word_head_t *props);

typedef enum : uint8_t {
    INK_KIT_CARD_ANSWER_SIZE_SMALL,
    INK_KIT_CARD_ANSWER_SIZE_MEDIUM,
    INK_KIT_CARD_ANSWER_SIZE_LARGE,
} ink_kit_card_answer_size_t;

typedef struct {
    const char                *meaning;
    const char                *example;
    const char                *note;
    ink_kit_card_answer_size_t size;
} ink_kit_card_answer_t;

ink_ui_size_t ink_kit_card_answer(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_card_answer_t *props);

typedef enum : uint8_t {
    INK_KIT_CARD_TEXT_SIZE_SMALL,
    INK_KIT_CARD_TEXT_SIZE_MEDIUM,
    INK_KIT_CARD_TEXT_SIZE_LARGE,
} ink_kit_card_text_size_t;

typedef struct {
    const char              *text;
    ink_kit_card_text_size_t size;
} ink_kit_card_text_t;

ink_ui_size_t ink_kit_card_text(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const ink_kit_card_text_t *props);

#ifdef __cplusplus
}
#endif
