/* Design: docs/design/display/display.md */
#include "ink_display_policy_internal.hpp"

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>

using namespace ink::policy;

namespace {

/* ---- Idle cleanup stages ---- */

struct Stage {
    ink_display_cleanup_t cleanup;
    uint32_t              after_ms;
};

/* Stages not yet run that still have work, in order. */
struct PendingStages {
    std::array<Stage, 3> items{};
    size_t               count = 0;

    const Stage *begin() const {
        return items.data();
    }

    const Stage *end() const {
        return items.data() + count;
    }
};

PendingStages pending_stages(const State &state) {
    const Config &config = state.priv.config;
    const uint8_t done   = state.priv.stages_done;
    PendingStages pending;
    if (config.edge_ms > 0 && (done & STAGE_EDGE) == 0 && state.priv.flagged_count > 0) {
        const ink_display_cleanup_t cleanup =
            state.priv.edge_center_done ? INK_DISPLAY_CLEANUP_EDGE_NEIGHBOR : INK_DISPLAY_CLEANUP_EDGE_CENTER;
        pending.items[pending.count++] = {.cleanup = cleanup, .after_ms = config.edge_ms};
    }
    if (config.light_ms > 0 && (done & STAGE_LIGHT) == 0 && state.priv.max_debt >= config.debt_light) {
        pending.items[pending.count++] = {.cleanup = INK_DISPLAY_CLEANUP_LIGHT, .after_ms = config.light_ms};
    }
    if (config.strong_ms > 0 && (done & STAGE_STRONG) == 0 && has_dirt(state)) {
        pending.items[pending.count++] = {.cleanup = INK_DISPLAY_CLEANUP_STRONG, .after_ms = config.strong_ms};
    }
    return pending;
}

ink_display_policy_idle_t idle(const State &state, uint32_t now_ms) {
    ink_display_policy_idle_t result{};
    result.action  = INK_DISPLAY_ACTION_NONE;
    result.wait_ms = INK_DISPLAY_POLICY_WAIT_FOREVER;
    if (!state.priv.shown_valid || state.priv.after_wake || !state.priv.has_frame || state.priv.defer) { return result; }

    const uint32_t elapsed = elapsed_ms(state.priv.last_frame_ms, now_ms);
    for (const Stage &stage : pending_stages(state)) {
        if (elapsed >= stage.after_ms) {
            result.action  = INK_DISPLAY_ACTION_CLEANUP;
            result.cleanup = stage.cleanup;
            return result;
        }
        result.wait_ms = std::min(result.wait_ms, stage.after_ms - elapsed);
    }
    return result;
}

/* Idle cleanups come from idle(); FAST comes only from decide(). */
bool cleanup_valid(ink_display_cleanup_t cleanup) {
    return cleanup > INK_DISPLAY_CLEANUP_INVALID && cleanup < INK_DISPLAY_CLEANUP_COUNT;
}

bool in_rect(ink_display_rect_t rect, uint32_t x, uint32_t y) {
    return x >= rect.x && x < static_cast<uint32_t>(rect.x) + rect.width && y >= rect.y && y < static_cast<uint32_t>(rect.y) + rect.height;
}

/* Pixel with debt or an edge flag; cleanup fast drives these inside its window. */
bool dirty(uint8_t pixel) {
    return debt_of(pixel) > 0 || flag_of(pixel) != FLAG_NONE;
}

/* White pixels next to a dark-edge center, black pixels next to a light-edge center (US 11,568,827, col. 12). */
bool near_matching_center(const State &state, const uint8_t *shown, uint32_t x, uint32_t y) {
    const Config &config = state.priv.config;
    const uint8_t want   = is_white(config, shown, x, y) ? FLAG_DARK : FLAG_LIGHT;
    for (const Offset offset : CARDINAL) {
        const std::optional<Point> n = neighbor(config, x, y, offset);
        if (n && flag_of(state_at(state, n->x, n->y)) == want) { return true; }
    }
    return false;
}

bool selected_for(const State &state, const uint8_t *shown, ink_display_cleanup_t cleanup, uint32_t x, uint32_t y) {
    const uint8_t pixel = state_at(state, x, y);
    switch (cleanup) {
        case INK_DISPLAY_CLEANUP_EDGE_CENTER:
            return flag_of(pixel) != FLAG_NONE;
        case INK_DISPLAY_CLEANUP_EDGE_NEIGHBOR:
            return flag_of(pixel) == FLAG_NONE && near_matching_center(state, shown, x, y);
        case INK_DISPLAY_CLEANUP_LIGHT:
            return debt_of(pixel) >= state.priv.config.debt_light;
        case INK_DISPLAY_CLEANUP_FAST:
            return dirty(pixel) && in_rect(state.priv.fast_window, x, y);
        default:
            return true; /* CLEANUP_STRONG */
    }
}

ink_display_rect_t cleanup_plane(const State &state, const uint8_t *shown, ink_display_cleanup_t cleanup, uint8_t *old_plane) {
    const Config &config = state.priv.config;
    std::memcpy(old_plane, shown, row_bytes(config) * config.height);
    Bounds bounds;
    for (uint32_t y = 0; y < config.height; y++) {
        for (uint32_t x = 0; x < config.width; x++) {
            if (!selected_for(state, shown, cleanup, x, y)) { continue; }
            invert_pixel(config, old_plane, x, y);
            bounds.add(x, y);
        }
    }
    if (cleanup == INK_DISPLAY_CLEANUP_STRONG) { return whole_screen(config); }
    return bounds.empty() ? ink_display_rect_t{} : make_window(config, bounds);
}

} // namespace

ink_display_policy_error_t ink_display_policy_idle(const ink_display_policy_state_t *state, uint32_t now_ms,
                                                   ink_display_policy_idle_t *out_idle) {
    if (state == nullptr || out_idle == nullptr) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    *out_idle = idle(*state, now_ms);
    return INK_DISPLAY_POLICY_OK;
}

ink_display_policy_error_t ink_display_policy_cleanup_plane(const ink_display_policy_state_t *state, const uint8_t *shown,
                                                            ink_display_cleanup_t cleanup, uint8_t *out_old,
                                                            ink_display_rect_t *out_window) {
    if (state == nullptr || shown == nullptr || out_old == nullptr || out_window == nullptr || !cleanup_valid(cleanup)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    *out_window = cleanup_plane(*state, shown, cleanup, out_old);
    return INK_DISPLAY_POLICY_OK;
}

ink_display_policy_error_t ink_display_policy_cleanup_done(ink_display_policy_state_t *state, ink_display_cleanup_t cleanup) {
    if (state == nullptr || !cleanup_valid(cleanup)) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    const size_t count = pixel_count(state->priv.config);
    switch (cleanup) {
        case INK_DISPLAY_CLEANUP_EDGE_CENTER:
            state->priv.edge_center_done = true;
            break;
        case INK_DISPLAY_CLEANUP_EDGE_NEIGHBOR:
            for (size_t i = 0; i < count; i++) { state->priv.pixel_state[i] &= static_cast<uint8_t>(~FLAG_MASK); }
            state->priv.flagged_count = 0;
            state->priv.stages_done |= STAGE_EDGE;
            break;
        case INK_DISPLAY_CLEANUP_LIGHT:
            for (size_t i = 0; i < count; i++) {
                if (debt_of(state->priv.pixel_state[i]) >= state->priv.config.debt_light) { set_debt(state->priv.pixel_state[i], 0); }
            }
            recompute_max_debt(*state);
            state->priv.stages_done |= STAGE_LIGHT;
            break;
        case INK_DISPLAY_CLEANUP_FAST: {
            const ink_display_rect_t window = state->priv.fast_window;
            for (uint32_t y = window.y; y < static_cast<uint32_t>(window.y) + window.height; y++) {
                for (uint32_t x = window.x; x < static_cast<uint32_t>(window.x) + window.width; x++) {
                    uint8_t &pixel = state_at(*state, x, y);
                    if (!dirty(pixel)) { continue; }
                    set_flag(*state, pixel, FLAG_NONE);
                    set_debt(pixel, 0);
                }
            }
            recompute_max_debt(*state);
            break;
        }
        default: /* CLEANUP_STRONG */
            clear_pixels(*state);
            state->priv.stages_done |= STAGE_EDGE | STAGE_LIGHT | STAGE_STRONG;
            break;
    }
    return INK_DISPLAY_POLICY_OK;
}
