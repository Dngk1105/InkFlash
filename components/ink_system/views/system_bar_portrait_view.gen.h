/* Generated from Figma: SU7kpiOJEQ2DaBnUmDPBff node 145:54 (version 2425542832974650606); hash: sha256:b8218e48fba5b7af */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* View system_bar_portrait_view: Figma frame system_bar_portrait. Do not edit; edit Figma and run tools/figma2ink.py again. */
#include "ink_ui.h"
#include <stdint.h>

#define SYSTEM_BAR_PORTRAIT_VIEW_WIDTH  240 /**< canvas width after rotation, px */
#define SYSTEM_BAR_PORTRAIT_VIEW_HEIGHT 416 /**< canvas height after rotation, px */

/** Dynamic data of the screen, one field per named layer. */
typedef struct {
    bool        show_a_idle;           /**< ?a_idle */
    bool        show_a_press;          /**< ?a_press */
    bool        show_a_double_press;   /**< ?a_double_press */
    bool        show_a_hold_short;     /**< ?a_hold_short */
    bool        show_a_hold;           /**< ?a_hold */
    bool        show_a_hold_long;      /**< ?a_hold_long */
    bool        show_a_reach;          /**< ?a_reach */
    bool        show_a_modifier;       /**< ?a_modifier */
    bool        show_b_idle;           /**< ?b_idle */
    bool        show_b_press;          /**< ?b_press */
    bool        show_b_double_press;   /**< ?b_double_press */
    bool        show_b_hold_short;     /**< ?b_hold_short */
    bool        show_b_hold;           /**< ?b_hold */
    bool        show_b_hold_long;      /**< ?b_hold_long */
    bool        show_b_reach;          /**< ?b_reach */
    bool        show_b_modifier;       /**< ?b_modifier */
    bool        show_battery_level_1;  /**< ?battery_level_1 */
    bool        show_battery_level_2;  /**< ?battery_level_2 */
    bool        show_battery_level_3;  /**< ?battery_level_3 */
    bool        show_battery_level_4;  /**< ?battery_level_4 */
    bool        show_battery_level_5;  /**< ?battery_level_5 */
    bool        show_battery_charging; /**< ?battery_charging */
    bool        show_battery_unknown;  /**< ?battery_unknown */
    bool        show_hint;             /**< ?hint */
    const char *label_a;               /**< {label_a} */
    const char *label_b;               /**< {label_b} */
    bool        show_notice;           /**< ?notice */
    const char *notice;                /**< {notice} */
    bool        show_hold;             /**< ?hold */
    const char *hold_label;            /**< {hold_label} */
    bool        show_arm_a;            /**< ?arm_a */
    bool        show_arm_b;            /**< ?arm_b */
    bool        show_hug;              /**< ?hug */
} system_bar_portrait_view_data_t;

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Draw the whole screen. */
void system_bar_portrait_view_draw(ink_ui_canvas_t *canvas, const system_bar_portrait_view_data_t *data);

/** @brief Draw part:bar only (its own background included). */
void system_bar_portrait_view_draw_bar(ink_ui_canvas_t *canvas, const system_bar_portrait_view_data_t *data);

#ifdef __cplusplus
}
#endif
