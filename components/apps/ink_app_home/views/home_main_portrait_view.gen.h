/* Generated from Figma: SU7kpiOJEQ2DaBnUmDPBff node 100:16 (version 2425542897399335493); hash: sha256:0fabb260a3c8b4d7 */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* View home_main_portrait_view: Figma frame home_main_portrait. Do not edit; edit Figma and run tools/figma2ink.py again. */
#include "ink_ui.h"
#include <stdint.h>

#define HOME_MAIN_PORTRAIT_VIEW_WIDTH  240 /**< canvas width after rotation, px */
#define HOME_MAIN_PORTRAIT_VIEW_HEIGHT 416 /**< canvas height after rotation, px */

/** Dynamic data of the screen, one field per named layer. */
typedef struct {
    bool        show_flashcard_idle;     /**< ?flashcard_idle */
    bool        show_flashcard_selected; /**< ?flashcard_selected */
    bool        show_flashcard_marker;   /**< ?flashcard_marker */
    bool        show_settings_idle;      /**< ?settings_idle */
    bool        show_settings_selected;  /**< ?settings_selected */
    bool        show_settings_marker;    /**< ?settings_marker */
    bool        show_sleep_idle;         /**< ?sleep_idle */
    bool        show_sleep_selected;     /**< ?sleep_selected */
    bool        show_sleep_marker;       /**< ?sleep_marker */
    const char *app_name;                /**< {app_name} */
    const char *status;                  /**< {status} */
    bool        show_hint;               /**< ?hint */
    const char *label_a;                 /**< {label_a} */
    const char *label_b;                 /**< {label_b} */
    bool        show_notice;             /**< ?notice */
    const char *notice;                  /**< {notice} */
    bool        show_hold;               /**< ?hold */
    const char *hold_label;              /**< {hold_label} */
} home_main_portrait_view_data_t;

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Draw the whole screen. */
void home_main_portrait_view_draw(ink_ui_canvas_t *canvas, const home_main_portrait_view_data_t *data);

/** @brief Draw part:room only (its own background included). */
void home_main_portrait_view_draw_room(ink_ui_canvas_t *canvas, const home_main_portrait_view_data_t *data);

/** @brief Draw part:info only (its own background included). */
void home_main_portrait_view_draw_info(ink_ui_canvas_t *canvas, const home_main_portrait_view_data_t *data);

/** @brief Draw part:bar only (its own background included). */
void home_main_portrait_view_draw_bar(ink_ui_canvas_t *canvas, const home_main_portrait_view_data_t *data);

#ifdef __cplusplus
}
#endif
