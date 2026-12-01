/* Design: docs/design/display/display.md */
#pragma once

/*
 * Types shared by display_policy, display and the display HAL. Types only, no logic, no ESP-IDF include:
 * every layer depends on this header instead of copying enums between layers.
 */
#include <stdint.h>

/** Intent of a frame.
 * WARN: append only; the app and the bench firmware send these values as numbers. */
typedef enum : uint8_t {
    INK_DISPLAY_INTENT_AUTO, /**< policy picks UI or TEXT from the changed window area */
    INK_DISPLAY_INTENT_TEXT, /**< text page the user will read */
    INK_DISPLAY_INTENT_UI,   /**< cursor, buttons: fast, accepts light ghosting */
    INK_DISPLAY_INTENT_PAGE, /**< whole-panel change */
    INK_DISPLAY_INTENT_COUNT,
} ink_display_intent_t;

/** Kind of cleanup. 0 is invalid, so a zero-initialized struct is rejected.
 * WARN: append only; options and the bench firmware index by these values. */
typedef enum : uint8_t {
    INK_DISPLAY_CLEANUP_INVALID = 0,
    INK_DISPLAY_CLEANUP_STRONG,        /**< whole panel, inverted old plane */
    INK_DISPLAY_CLEANUP_FAST,          /**< pixels with debt or an edge flag; debt ceiling exceeded during an active period */
    INK_DISPLAY_CLEANUP_EDGE_CENTER,   /**< cleanup stage 1: pixels with an edge flag */
    INK_DISPLAY_CLEANUP_EDGE_NEIGHBOR, /**< cleanup stage 1, after edge center: neighbors of flagged pixels */
    INK_DISPLAY_CLEANUP_LIGHT,         /**< cleanup stage 2: pixels with debt >= debt_light */
    INK_DISPLAY_CLEANUP_COUNT,
} ink_display_cleanup_t;

/** What the display does with the panel. 0 is invalid. Policy returns NONE, DRAW or CLEANUP; only the display
 * report uses POWER_OFF.
 * WARN: append only; the bench firmware sends these values as numbers. */
typedef enum : uint8_t {
    INK_DISPLAY_ACTION_INVALID = 0,
    INK_DISPLAY_ACTION_NONE,      /**< nothing to draw */
    INK_DISPLAY_ACTION_DRAW,      /**< draw a frame with the draw preset of `intent` */
    INK_DISPLAY_ACTION_CLEANUP,   /**< cleanup with the cleanup preset of `cleanup` */
    INK_DISPLAY_ACTION_POWER_OFF, /**< analog power off (display report only) */
} ink_display_action_t;

/** Layout of the pixels in a frame. 0 is invalid, so a zero-initialized struct is rejected.
 * WARN: append only; drivers, display and ui compare these values. */
typedef enum : uint8_t {
    INK_DISPLAY_PIXEL_FORMAT_INVALID = 0, /**< 0 is invalid; zero-initialized struct is rejected */
    INK_DISPLAY_PIXEL_FORMAT_K1,          /**< 1 bit per pixel (1 = white), row by row, leftmost pixel in the most significant bit */
    /* EXTEND(display): gray levels and color panels add their formats here. */
} ink_display_pixel_format_t;

/** What the app needs to know about a frame; the same for every frame of one panel. */
typedef struct {
    uint16_t                   width;  /**< native panel orientation, px */
    uint16_t                   height; /**< native panel orientation, px */
    ink_display_pixel_format_t format; /**< pixel format of the frame */
} ink_display_frame_info_t;

/** Coordinates in native panel orientation, px. */
typedef struct {
    uint16_t x;
    uint16_t y;
    uint16_t width;
    uint16_t height;
} ink_display_rect_t;

/* ---- Profiles and bands (display, display_profile, the display HAL and drivers) ---- */

#define INK_DISPLAY_PROFILE_SOURCE_CUSTOM 0xFF /**< custom profile; 0-8 = bands TR0-TR8 copied from OTP */
#define INK_DISPLAY_MAX_BANDS             9

/** One waveform profile the driver offers. */
typedef struct {
    uint16_t    id; /**< stable across builds; options store the id */
    const char *name;
    uint8_t     source;  /**< 0–8 = TR0–TR8, INK_DISPLAY_PROFILE_SOURCE_CUSTOM */
    uint32_t    draw_ms; /**< one draw (all scans), computed by tools/profile_gen.py */
} ink_display_profile_info_t;

/** One band: temperature <= max_celsius -> use profile_id. */
typedef struct {
    int8_t   max_celsius;
    uint16_t profile_id;
} ink_display_band_t;
