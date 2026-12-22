/* Design: docs/design/display/display.md */
#include "ink_display_policy_internal.hpp"

#include <algorithm>
#include <optional>

using namespace ink::policy;

namespace {

/* ---- Decide ---- */

bool request_valid(ink_display_policy_request_t request) {
    return request.intent < INK_DISPLAY_INTENT_COUNT;
}

/* New frame: restart the cleanup stages; a frame in the active period raises the ceiling. Returns true when active. */
bool start_idle_period(State &state, ink_display_policy_request_t request, uint32_t now_ms) {
    const Config &config = state.priv.config;
    const bool    active = state.priv.has_frame && config.active_ms > 0 && elapsed_ms(state.priv.last_frame_ms, now_ms) < config.active_ms;
    if (!active) {
        state.priv.ceiling = config.debt_ceiling;
    } else if (state.priv.ceiling < config.debt_ceiling_max) {
        state.priv.ceiling++;
    }
    state.priv.last_frame_ms    = now_ms;
    state.priv.has_frame        = true;
    state.priv.stages_done      = 0;
    state.priv.edge_center_done = false;
    state.priv.defer            = (request.flags & INK_DISPLAY_POLICY_FLAG_DEFER_CLEANUP) != 0;
    return active;
}

ink_display_intent_t resolve_intent(const Config &config, ink_display_intent_t intent, ink_display_rect_t window) {
    if (intent != INK_DISPLAY_INTENT_AUTO) { return intent; }
    const uint64_t area   = static_cast<uint64_t>(window.width) * window.height;
    const uint64_t screen = static_cast<uint64_t>(config.width) * config.height;
    return area * 100 < screen * config.auto_ui_percent ? INK_DISPLAY_INTENT_UI : INK_DISPLAY_INTENT_TEXT;
}

/* UI toggles the same few pixels (cursor, glyph on the bar) with one balanced waveform: they stay marked dirty for the
 * idle and before-sleep cleanup, but must not make the panel flash while the user is pressing buttons. */
Charge charge_of(const Config &config, ink_display_intent_t intent) {
    return {.weight = config.debt_weights[intent], .max = intent == INK_DISPLAY_INTENT_UI ? config.debt_ui_max : uint32_t{0}};
}

/* ---- Decisions: built only here, so the action and its field always match ---- */

/* No designated initializers: -Wextra warns about the C struct's omitted fields, and the struct cannot get defaults. */
ink_display_policy_decision_t decision_none() {
    ink_display_policy_decision_t d{};
    d.action = INK_DISPLAY_ACTION_NONE;
    return d;
}

ink_display_policy_decision_t decision_draw(ink_display_intent_t intent, ink_display_rect_t window) {
    ink_display_policy_decision_t d{};
    d.action    = INK_DISPLAY_ACTION_DRAW;
    d.intent    = intent;
    d.window    = window;
    d.old_plane = INK_DISPLAY_POLICY_OLD_SHOWN;
    return d;
}

ink_display_policy_decision_t decision_cleanup(ink_display_cleanup_t cleanup, ink_display_rect_t window,
                                               ink_display_policy_old_plane_t old_plane) {
    ink_display_policy_decision_t d{};
    d.action    = INK_DISPLAY_ACTION_CLEANUP;
    d.cleanup   = cleanup;
    d.window    = window;
    d.old_plane = old_plane;
    return d;
}

/* Whole-panel cleanup strong with an inverted old plane; all debt and edge flags back to 0. */
ink_display_policy_decision_t decide_clean(State &state, ink_display_cleanup_t cleanup) {
    clear_pixels(state);
    state.priv.shown_valid = true;
    state.priv.after_wake  = false;
    return decision_cleanup(cleanup, whole_screen(state.priv.config), INK_DISPLAY_POLICY_OLD_INVERTED);
}

/* Cleanup fast, or cleanup strong once fast_limit cleanup fast ran since the last cleanup strong: cleanup fast zeroes
 * debt without fully cleaning, so only cleanup strong may reset the count. */
ink_display_policy_decision_t decide_fast(State &state, ink_display_rect_t window) {
    const uint8_t limit = state.priv.config.fast_limit;
    if (limit != 0 && state.priv.fast_count >= limit) { return decide_clean(state, INK_DISPLAY_CLEANUP_STRONG); }
    state.priv.fast_count++;
    state.priv.fast_window = window;
    /* Only dirty pixels inside `window` are driven; cleanup_plane() builds the old plane, cleanup_done() clears them.
     * Dirty pixels outside (text drawn earlier with debt 1) are left for the idle stages. */
    return decision_cleanup(INK_DISPLAY_CLEANUP_FAST, window, INK_DISPLAY_POLICY_OLD_SELECTED);
}

ink_display_policy_decision_t decide(State &state, const uint8_t *shown, const uint8_t *next, ink_display_policy_request_t request,
                                     uint32_t now_ms) {
    const Config &config = state.priv.config;

    const bool before_sleep = (request.flags & INK_DISPLAY_POLICY_FLAG_BEFORE_SLEEP) != 0;
    if (!state.priv.shown_valid || (before_sleep && has_dirt(state))) {
        start_idle_period(state, request, now_ms);
        return decide_clean(state, INK_DISPLAY_CLEANUP_STRONG);
    }
    const std::optional<Bounds> found = find_changed_bounds(config, shown, next);
    if (!found) {
        state.priv.defer = (request.flags & INK_DISPLAY_POLICY_FLAG_DEFER_CLEANUP) != 0;
        return decision_none();
    }
    const Bounds &changed = *found;
    const bool    active  = start_idle_period(state, request, now_ms);

    const bool                 after_wake = state.priv.after_wake;
    const ink_display_rect_t   window     = after_wake ? whole_screen(config) : make_window(config, changed);
    const ink_display_intent_t intent     = resolve_intent(config, request.intent, window);
    const Charge               charge     = charge_of(config, intent);
    state.priv.after_wake                 = false;

    if (intent == INK_DISPLAY_INTENT_PAGE && state.priv.max_debt >= config.debt_page) {
        /* PAGE debt reached debt_page: clean the whole panel before it accumulates further. */
        return decide_clean(state, INK_DISPLAY_CLEANUP_STRONG);
    }
    if (!after_wake && ((request.flags & INK_DISPLAY_POLICY_FLAG_REDRAW_WINDOW) != 0 || intent == INK_DISPLAY_INTENT_PAGE)) {
        /* The app opened or closed a layer, or switched page: drive the whole window, not only the pixels that changed
         * colour. A PAGE draw with the old plane = shown frame leaves unchanged black pixels undriven and faint next to
         * driven ones, so the other page shows through. decide_fast() turns this into cleanup strong at fast_limit. */
        mark_window_dirty(state, shown, next, window, std::max<uint32_t>(charge.weight, 1));
        return decide_fast(state, window);
    }
    if (!after_wake && would_exceed(state, shown, next, changed, charge, state.priv.ceiling)) {
        if (!active) { return decide_clean(state, INK_DISPLAY_CLEANUP_STRONG); }
        /* Changed pixels get debt (at least 1), so cleanup_plane() selects them with the other dirty pixels; clean
         * pixels around them (text) are not driven. */
        /* REVIEW(display_policy): local cleanup fast with clean_full50 is not benched yet; rerun the cell flip test
         * on BB0 (whole-panel clean_full100 greyed the text, 2026-11-09). */
        add_debt(state, shown, next, changed, {.weight = std::max<uint32_t>(charge.weight, 1), .max = charge.max});
        return decide_fast(state, window);
    }
    add_debt(state, shown, next, changed, charge);
    if (config.marks_edges[intent]) { mark_edges(state, shown, next, changed); }

    return decision_draw(intent, window);
}

} // namespace

namespace ink::policy {

uint32_t elapsed_ms(uint32_t from_ms, uint32_t to_ms) {
    return to_ms - from_ms;
}

bool has_dirt(const State &state) {
    return state.priv.max_debt > 0 || state.priv.flagged_count > 0;
}

} // namespace ink::policy

ink_display_policy_error_t ink_display_policy_decide(ink_display_policy_state_t *state, const uint8_t *shown, const uint8_t *next,
                                                     ink_display_policy_request_t request, uint32_t now_ms,
                                                     ink_display_policy_decision_t *out_decision) {
    if (state == nullptr || next == nullptr || out_decision == nullptr || !request_valid(request)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    if (state->priv.shown_valid && shown == nullptr) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    *out_decision = decide(*state, shown, next, request, now_ms);
    return INK_DISPLAY_POLICY_OK;
}
