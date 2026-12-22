/* Design: docs/design/display/display.md */
#pragma once

/*
 * Decision side of the display: compare the new frame with the shown frame, find the changed window, keep debt
 * and edge flags per pixel, pick the decision, schedule cleanup stages while idle, build the old plane for a
 * cleanup. C API of a C++23 module, for its C caller (display). Frame layout follows the display HAL: 1 bit per
 * pixel (1 = white), row by row, leftmost pixel in the most significant bit; each row is (width + 7) / 8 bytes. The
 * caller provides pixel_state memory: width × height bytes.
 */
#include "ink_display_types.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define INK_DISPLAY_POLICY_MAX_DEBT     15
#define INK_DISPLAY_POLICY_WAIT_FOREVER UINT32_MAX /**< no cleanup stage left to wait for */

/* ---- Errors ---- */

typedef enum : uint8_t {
    INK_DISPLAY_POLICY_OK = 0,
    INK_DISPLAY_POLICY_ERROR_ARGUMENT,
} ink_display_policy_error_t;

/* ---- Types ---- */

/** Flags submitted with a frame. */
enum : uint8_t {
    INK_DISPLAY_POLICY_FLAG_DEFER_CLEANUP = 1 << 0, /**< no cleanup stage until a frame without this flag */
    INK_DISPLAY_POLICY_FLAG_BEFORE_SLEEP  = 1 << 1, /**< background frame before sleep: any debt left -> cleanup strong */
    INK_DISPLAY_POLICY_FLAG_REDRAW_WINDOW = 1 << 2, /**< layer opened or closed: cleanup fast drives every pixel of the changed window */
};

/** Old plane of a draw. */
typedef enum : uint8_t {
    INK_DISPLAY_POLICY_OLD_SHOWN,    /**< shown frame */
    INK_DISPLAY_POLICY_OLD_INVERTED, /**< new frame inverted: every pixel is driven */
    INK_DISPLAY_POLICY_OLD_SELECTED, /**< ink_display_policy_cleanup_plane() on the new frame, then cleanup_done() */
} ink_display_policy_old_plane_t;

typedef struct {
    uint16_t width; /**< native panel width, px, from driver capabilities */
    uint16_t height;
    uint8_t  x_align;                                /**< window x edges are multiples of this */
    uint8_t  debt_weights[INK_DISPLAY_INTENT_COUNT]; /**< debt added per changed pixel; index AUTO unused */
    bool     marks_edges[INK_DISPLAY_INTENT_COUNT];  /**< frames with this intent set edge flags; index AUTO unused */
    uint8_t  auto_ui_percent;                        /**< AUTO: window smaller than this % of the panel area -> UI */
    uint8_t  debt_light;                             /**< cleanup light covers pixels with debt >= this */
    uint8_t  debt_page;                              /**< PAGE with max debt >= this -> cleanup strong */
    uint8_t  debt_ui_max;                            /**< UI stops adding debt to a pixel at this value; 0 = no limit */
    uint8_t  debt_ceiling;                           /**< debt ceiling after idle */
    uint8_t  debt_ceiling_max;                       /**< highest debt ceiling during an active period */
    uint32_t active_ms;  /**< frame arriving within this time after the previous one = active period: ceiling +1; 0 = off */
    uint32_t edge_ms;    /**< cleanup stage 1 delay; 0 = skip */
    uint32_t light_ms;   /**< cleanup stage 2 delay; 0 = skip */
    uint32_t strong_ms;  /**< cleanup stage 3 delay; 0 = skip */
    uint8_t  fast_limit; /**< cleanup fast decisions allowed between two cleanup strong; the next one is strong; 0 = no limit */
} ink_display_policy_config_t;

typedef struct {
    ink_display_intent_t intent;
    uint8_t              flags; /**< INK_DISPLAY_POLICY_FLAG_* */
} ink_display_policy_request_t;

/** Decision for one frame; built only by the policy. */
typedef struct {
    ink_display_action_t           action;  /**< NONE, DRAW or CLEANUP */
    ink_display_intent_t           intent;  /**< DRAW: resolved intent (TEXT, UI, PAGE); AUTO otherwise */
    ink_display_cleanup_t          cleanup; /**< CLEANUP: STRONG or FAST; INVALID otherwise */
    ink_display_rect_t             window;  /**< STRONG: whole panel; FAST: changed window, cleanup_plane() widens it; NONE: 0 */
    ink_display_policy_old_plane_t old_plane;
} ink_display_policy_decision_t;

/** Next idle step. */
typedef struct {
    ink_display_action_t  action;  /**< NONE: wait wait_ms, then ask again; CLEANUP: run `cleanup` now */
    ink_display_cleanup_t cleanup; /**< CLEANUP: EDGE_CENTER, EDGE_NEIGHBOR, LIGHT or STRONG */
    uint32_t              wait_ms; /**< INK_DISPLAY_POLICY_WAIT_FOREVER when no stage is left */
} ink_display_policy_idle_t;

/* EXTEND(display_policy): per-pixel charge deviation for compensation push (US 10,672,350 "impulse bank"): signed
 * int8 next to pixel_state, 2 ms units of VSH/VSL, 0 = fully driven and balanced; each draw adds the impulse of the LUT
 * the pixel ran, a push profile pays back -deviation for selected pixels only. Bits 6-7 of pixel_state are too small;
 * could replace debt. Not agreed yet; see the review list at the end of display.md. */
typedef struct {
    struct {
        ink_display_policy_config_t config;
        uint8_t                    *pixel_state; /**< per pixel: bits 0-1 edge flags, bits 2-5 debt */
        uint32_t                    flagged_count;
        uint32_t                    last_frame_ms;
        uint8_t                     max_debt;
        uint8_t                     ceiling;
        uint8_t                     fast_count;  /**< cleanup fast decisions since the last cleanup strong */
        uint8_t                     stages_done; /**< one bit per cleanup stage done in this idle period */
        bool                        edge_center_done;
        bool                        defer;
        bool                        has_frame;   /**< last_frame_ms is valid */
        bool                        shown_valid; /**< the panel shows exactly the caller's `shown` frame */
        bool                        after_wake;  /**< `shown` is the background frame drawn before sleep */
        ink_display_rect_t          fast_window; /**< window of the last cleanup fast decision; FAST cleans only inside it */
    } priv;
} ink_display_policy_state_t;

/* ---- API ---- */

/**
 * @brief Reset: every pixel has debt 0 and no edge flag; the first decide is cleanup strong.
 * @par Called from
 * Display, at boot.
 * @param pixel_state width × height bytes; must live as long as state.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL or config is invalid.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_init(ink_display_policy_state_t        *state,
                                                                 const ink_display_policy_config_t *config, uint8_t *pixel_state);

/**
 * @brief Change config for later calls; keep debt and edge flags. Panel size and x_align must not change.
 * @par Called from
 * Display task.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL, config is invalid or changes the panel size;
 *         the old config stays.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_set_config(ink_display_policy_state_t        *state,
                                                                       const ink_display_policy_config_t *config);

/**
 * @brief Pick the decision for `next` and assume the panel shows `next` afterwards; update debt and edge flags,
 *        restart the cleanup stages.
 * @par Called from
 * Display task, once per frame.
 * @param shown Shown frame; NULL when there is none (first frame, or after invalidate).
 * @param now_ms Caller's ms clock; may wrap.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL, intent is out of range, or shown is NULL while
 *         the panel has a shown frame.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_decide(ink_display_policy_state_t *state, const uint8_t *shown,
                                                                   const uint8_t *next, ink_display_policy_request_t request,
                                                                   uint32_t now_ms, ink_display_policy_decision_t *out_decision);

/**
 * @brief Next cleanup stage while no new frame arrives.
 * @par Called from
 * Display task, after each frame and after each cleanup.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_idle(const ink_display_policy_state_t *state, uint32_t now_ms,
                                                                 ink_display_policy_idle_t *out_idle);

/**
 * @brief Ms until the analog power should go off: `power_off_ms` after the last drive.
 * @par Called from
 * Display task, while idle.
 * @param power_on Drawn since the last analog power off.
 * @param power_off_ms Idle time before power off; 0 = never.
 * @param last_drive_ms Time of the latest drive.
 * @return INK_DISPLAY_POLICY_WAIT_FOREVER when power is off or power_off_ms is 0; 0 when due. Wrap-safe for now_ms - last_drive_ms.
 */
uint32_t ink_display_policy_power_off_wait_ms(bool power_on, uint32_t power_off_ms, uint32_t last_drive_ms, uint32_t now_ms);

/**
 * @brief Build the old plane for an idle cleanup (EDGE_CENTER, EDGE_NEIGHBOR, LIGHT, STRONG) or for cleanup fast:
 *        copy `shown`, then invert the pixels being cleaned (cleanup strong: every pixel; cleanup fast: every pixel
 *        with debt or an edge flag inside the window of the decision, which includes the pixels the frame changes). The new
 *        plane is `shown`.
 * @par Called from
 * Display task, after idle, or after a decide with old plane INK_DISPLAY_POLICY_OLD_SELECTED.
 * @param shown Frame the panel shows after the cleanup: the shown frame, or the new frame for cleanup fast.
 * @param out_window Bounds of the cleaned pixels, x edges aligned; size 0 if there are none.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL or cleanup is INVALID.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_cleanup_plane(const ink_display_policy_state_t *state, const uint8_t *shown,
                                                                          ink_display_cleanup_t cleanup, uint8_t *out_old,
                                                                          ink_display_rect_t *out_window);

/**
 * @brief Cleanup `cleanup` finished (or had no pixels): clear the cleaned edge flags and debt; an idle cleanup also
 *        marks its stage done.
 * @par Called from
 * Display task.
 * @retval INK_DISPLAY_POLICY_ERROR_ARGUMENT a pointer is NULL or cleanup is INVALID.
 */
[[nodiscard]] ink_display_policy_error_t ink_display_policy_cleanup_done(ink_display_policy_state_t *state, ink_display_cleanup_t cleanup);

/**
 * @brief Panel content is unknown (driver draw failed): the next decide is cleanup strong. Ignores NULL state.
 * @par Called from
 * Display task.
 */
void ink_display_policy_invalidate(ink_display_policy_state_t *state);

/**
 * @brief After wake, the caller's `shown` is the background frame drawn before sleep: the next decide draws the
 *        whole panel with the preset of the intent. Ignores NULL state.
 * @par Called from
 * Display, at boot.
 */
void ink_display_policy_assume_shown(ink_display_policy_state_t *state);

/**
 * @brief Highest debt over all pixels.
 * @par Called from
 * Display task.
 * @return Max debt; 0 if state is NULL.
 */
uint8_t ink_display_policy_max_debt(const ink_display_policy_state_t *state);

/**
 * @brief Number of pixels with an edge flag.
 * @par Called from
 * Display task.
 * @return Pixel count; 0 if state is NULL.
 */
uint32_t ink_display_policy_flagged_count(const ink_display_policy_state_t *state);

/**
 * @brief Debt ceiling in effect.
 * @par Called from
 * Display task.
 * @return Ceiling; 0 if state is NULL.
 */
uint8_t ink_display_policy_ceiling(const ink_display_policy_state_t *state);

/**
 * @brief Rect bounding the pixels that differ between two frames; x edges aligned to config->x_align.
 * @par Called from
 * Any task.
 * @retval false a pointer is NULL or the frames are identical.
 */
bool ink_display_policy_changed_window(const ink_display_policy_config_t *config, const uint8_t *shown, const uint8_t *next,
                                       ink_display_rect_t *out_window);

#ifdef __cplusplus
}
#endif
