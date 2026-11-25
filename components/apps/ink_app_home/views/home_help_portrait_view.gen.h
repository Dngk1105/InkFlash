/* Generated from Figma: SU7kpiOJEQ2DaBnUmDPBff node 109:202 (version 2425542897399335493); hash: sha256:6785a956141a883c */
/* Design: docs/design/figma-to-code.md */
#pragma once

/* View home_help_portrait_view: Figma frame home_help_portrait. Do not edit; edit Figma and run tools/figma2ink.py again. */
#include "ink_ui.h"
#include <stdint.h>

#define HOME_HELP_PORTRAIT_VIEW_WIDTH        240 /**< canvas width after rotation, px */
#define HOME_HELP_PORTRAIT_VIEW_HEIGHT       416 /**< canvas height after rotation, px */
#define HOME_HELP_PORTRAIT_VIEW_COMMANDS_MAX 6   /**< rows drawn in Figma for *commands */

/** One row of *commands. */
typedef struct {
    const char *gesture; /**< {gesture} */
    const char *command; /**< {command} */
} home_help_portrait_view_commands_row_t;

/** Dynamic data of the screen, one field per named layer. */
typedef struct {
    bool                                   show_flashcard_idle;                            /**< ?flashcard_idle */
    bool                                   show_flashcard_selected;                        /**< ?flashcard_selected */
    bool                                   show_flashcard_marker;                          /**< ?flashcard_marker */
    bool                                   show_settings_idle;                             /**< ?settings_idle */
    bool                                   show_settings_selected;                         /**< ?settings_selected */
    bool                                   show_settings_marker;                           /**< ?settings_marker */
    bool                                   show_sleep_idle;                                /**< ?sleep_idle */
    bool                                   show_sleep_selected;                            /**< ?sleep_selected */
    bool                                   show_sleep_marker;                              /**< ?sleep_marker */
    const char                            *app_name;                                       /**< {app_name} */
    const char                            *status;                                         /**< {status} */
    bool                                   show_hint;                                      /**< ?hint */
    const char                            *label_a;                                        /**< {label_a} */
    const char                            *label_b;                                        /**< {label_b} */
    bool                                   show_notice;                                    /**< ?notice */
    const char                            *notice;                                         /**< {notice} */
    bool                                   show_hold;                                      /**< ?hold */
    const char                            *hold_label;                                     /**< {hold_label} */
    const char                            *title;                                          /**< {title} */
    home_help_portrait_view_commands_row_t commands[HOME_HELP_PORTRAIT_VIEW_COMMANDS_MAX]; /**< *commands */
    uint8_t                                commands_count;                                 /**< rows used in `commands` */
} home_help_portrait_view_data_t;

#ifdef __cplusplus
extern "C" {
#endif

/** @brief Draw the whole screen. */
void home_help_portrait_view_draw(ink_ui_canvas_t *canvas, const home_help_portrait_view_data_t *data);

/** @brief Draw part:room only (its own background included). */
void home_help_portrait_view_draw_room(ink_ui_canvas_t *canvas, const home_help_portrait_view_data_t *data);

/** @brief Draw part:info only (its own background included). */
void home_help_portrait_view_draw_info(ink_ui_canvas_t *canvas, const home_help_portrait_view_data_t *data);

/** @brief Draw part:bar only (its own background included). */
void home_help_portrait_view_draw_bar(ink_ui_canvas_t *canvas, const home_help_portrait_view_data_t *data);

/** @brief Draw part:help only (its own background included). */
void home_help_portrait_view_draw_help(ink_ui_canvas_t *canvas, const home_help_portrait_view_data_t *data);

#ifdef __cplusplus
}
#endif
