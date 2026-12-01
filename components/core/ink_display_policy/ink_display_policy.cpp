/* Design: docs/design/display/display.md */
#include "ink_display_policy.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <optional>

namespace {

using Config = ink_display_policy_config_t;
using State  = ink_display_policy_state_t;

/* pixel_state byte of one pixel. */
constexpr uint8_t FLAG_MASK  = 0x03;
constexpr uint8_t FLAG_NONE  = 0x00;
constexpr uint8_t FLAG_DARK  = 0x01; /* dark edge: unchanged white pixel next to a pixel that just left black */
constexpr uint8_t FLAG_LIGHT = 0x02; /* light edge: unchanged black pixel next to a pixel that just turned black */
constexpr int     DEBT_SHIFT = 2;
constexpr uint8_t DEBT_MASK  = 0x0F << DEBT_SHIFT;

/* Bits of stages_done. */
constexpr uint8_t STAGE_EDGE   = 1 << 0;
constexpr uint8_t STAGE_LIGHT  = 1 << 1;
constexpr uint8_t STAGE_STRONG = 1 << 2;

bool config_valid(const Config &config) {
    return config.width != 0
        && config.height != 0
        && config.x_align != 0
        && config.auto_ui_percent <= 100
        && config.debt_light != 0
        && config.debt_ceiling != 0
        && config.debt_ceiling <= config.debt_ceiling_max
        && config.debt_ceiling_max <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_TEXT] <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_UI] <= INK_DISPLAY_POLICY_MAX_DEBT
        && config.debt_weights[INK_DISPLAY_INTENT_PAGE] <= INK_DISPLAY_POLICY_MAX_DEBT;
}

size_t pixel_count(const Config &config) {
    return static_cast<size_t>(config.width) * config.height;
}

/* Every pixel: debt 0, no edge flag; restart the cleanup stages and the cleanup fast count. */
void clear_pixels(State &state) {
    std::memset(state.priv.pixel_state, 0, pixel_count(state.priv.config));
    state.priv.fast_count    = 0;
    state.priv.flagged_count = 0;
    state.priv.max_debt      = 0;
}

} // namespace

ink_display_policy_error_t ink_display_policy_init(ink_display_policy_state_t *state, const ink_display_policy_config_t *config,
                                                   uint8_t *pixel_state) {
    if (state == nullptr || config == nullptr || pixel_state == nullptr || !config_valid(*config)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    *state                  = {};
    state->priv.config      = *config;
    state->priv.pixel_state = pixel_state;
    state->priv.ceiling     = config->debt_ceiling;
    clear_pixels(*state);
    return INK_DISPLAY_POLICY_OK;
}

ink_display_policy_error_t ink_display_policy_set_config(ink_display_policy_state_t *state, const ink_display_policy_config_t *config) {
    if (state == nullptr || config == nullptr || !config_valid(*config)) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    const Config &old = state->priv.config;
    if (config->width != old.width || config->height != old.height || config->x_align != old.x_align) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    state->priv.config  = *config;
    state->priv.ceiling = std::clamp(state->priv.ceiling, config->debt_ceiling, config->debt_ceiling_max);
    return INK_DISPLAY_POLICY_OK;
}

void ink_display_policy_invalidate(ink_display_policy_state_t *state) {
    if (state == nullptr) { return; }
    state->priv.shown_valid = false;
    state->priv.after_wake  = false;
}

void ink_display_policy_assume_shown(ink_display_policy_state_t *state) {
    if (state == nullptr) { return; }
    state->priv.shown_valid = true;
    state->priv.after_wake  = true;
}

uint8_t ink_display_policy_max_debt(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.max_debt;
}

uint32_t ink_display_policy_flagged_count(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.flagged_count;
}

uint8_t ink_display_policy_ceiling(const ink_display_policy_state_t *state) {
    return state == nullptr ? 0 : state->priv.ceiling;
}

/* ---- 1-bit frames ---- */

namespace {

size_t row_bytes(const Config &config) {
    return (static_cast<size_t>(config.width) + 7) / 8;
}

/* Bit of pixel `pixel` (0..7) in its byte; leftmost pixel in the most significant bit. */
uint8_t pixel_bit(uint32_t pixel) {
    return static_cast<uint8_t>(0x80U >> pixel);
}

bool is_white(const Config &config, const uint8_t *frame, uint32_t x, uint32_t y) {
    return (frame[y * row_bytes(config) + x / 8] & pixel_bit(x % 8)) != 0;
}

void invert_pixel(const Config &config, uint8_t *frame, uint32_t x, uint32_t y) {
    frame[y * row_bytes(config) + x / 8] ^= pixel_bit(x % 8);
}

/* Differing bits of a byte between two frames; padding bits at row end masked out. */
uint8_t diff_byte(const Config &config, const uint8_t *shown, const uint8_t *next, uint32_t y, size_t i) {
    const size_t offset = y * row_bytes(config) + i;
    uint8_t      diff   = shown[offset] ^ next[offset];
    if (i == row_bytes(config) - 1 && config.width % 8 != 0) { diff &= static_cast<uint8_t>(0xFF << (8 - config.width % 8)); }
    return diff;
}

/* All edges inclusive; a default Bounds is empty (no pixel added yet). */
struct Bounds {
    uint32_t left   = UINT32_MAX;
    uint32_t right  = 0;
    uint32_t top    = UINT32_MAX;
    uint32_t bottom = 0;

    void add(uint32_t x, uint32_t y) {
        left   = std::min(left, x);
        right  = std::max(right, x);
        top    = std::min(top, y);
        bottom = std::max(bottom, y);
    }

    bool empty() const {
        return top == UINT32_MAX;
    }
};

/* Bounds of the differing pixels; nullopt if the frames are identical. */
std::optional<Bounds> find_changed_bounds(const Config &config, const uint8_t *shown, const uint8_t *next) {
    Bounds bounds;
    for (uint32_t y = 0; y < config.height; y++) {
        for (size_t i = 0; i < row_bytes(config); i++) {
            const uint8_t diff = diff_byte(config, shown, next, y, i);
            if (diff == 0) { continue; }
            for (uint32_t pixel = 0; pixel < 8; pixel++) {
                if ((diff & pixel_bit(pixel)) != 0) { bounds.add(static_cast<uint32_t>(i) * 8 + pixel, y); }
            }
        }
    }
    if (bounds.empty()) { return std::nullopt; }
    return bounds;
}

/* Bounds -> window, x edges aligned to x_align. */
ink_display_rect_t make_window(const Config &config, const Bounds &bounds) {
    const uint32_t align        = config.x_align;
    const uint32_t aligned_left = bounds.left / align * align;
    const uint32_t right        = std::min<uint32_t>((bounds.right + 1 + align - 1) / align * align, config.width); /* exclusive */
    return {
        .x      = static_cast<uint16_t>(aligned_left),
        .y      = static_cast<uint16_t>(bounds.top),
        .width  = static_cast<uint16_t>(right - aligned_left),
        .height = static_cast<uint16_t>(bounds.bottom + 1 - bounds.top),
    };
}

ink_display_rect_t whole_screen(const Config &config) {
    return {.x = 0, .y = 0, .width = config.width, .height = config.height};
}

} // namespace

bool ink_display_policy_changed_window(const ink_display_policy_config_t *config, const uint8_t *shown, const uint8_t *next,
                                       ink_display_rect_t *out_window) {
    if (config == nullptr || shown == nullptr || next == nullptr || out_window == nullptr || config->x_align == 0) { return false; }
    const std::optional<Bounds> bounds = find_changed_bounds(*config, shown, next);
    if (!bounds) { return false; }
    *out_window = make_window(*config, *bounds);
    return true;
}

/* ---- Per-pixel state ---- */

namespace {

uint8_t &state_at(const State &state, uint32_t x, uint32_t y) {
    return state.priv.pixel_state[static_cast<size_t>(y) * state.priv.config.width + x];
}

uint8_t debt_of(uint8_t pixel) {
    return static_cast<uint8_t>((pixel & DEBT_MASK) >> DEBT_SHIFT);
}

uint8_t flag_of(uint8_t pixel) {
    return pixel & FLAG_MASK;
}

void set_debt(uint8_t &pixel, uint32_t debt) {
    debt  = std::min<uint32_t>(debt, INK_DISPLAY_POLICY_MAX_DEBT);
    pixel = static_cast<uint8_t>((pixel & ~DEBT_MASK) | (debt << DEBT_SHIFT));
}

void set_flag(State &state, uint8_t &pixel, uint8_t flag) {
    if (flag_of(pixel) != FLAG_NONE) { state.priv.flagged_count--; }
    if (flag != FLAG_NONE) { state.priv.flagged_count++; }
    pixel = static_cast<uint8_t>((pixel & ~FLAG_MASK) | flag);
}

void recompute_max_debt(State &state) {
    uint8_t      max_debt = 0;
    const size_t count    = pixel_count(state.priv.config);
    for (size_t i = 0; i < count; i++) { max_debt = std::max(max_debt, debt_of(state.priv.pixel_state[i])); }
    state.priv.max_debt = max_debt;
}

/* Changed pixels are walked per byte: an unchanged byte skips all 8 pixels (PSRAM is slow; their state is not read). */

/* Some changed pixel in window would exceed `ceiling` after adding `weight`. */
bool would_exceed(const State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, uint32_t weight, uint32_t ceiling) {
    const Config &config = state.priv.config;
    for (uint32_t y = bounds.top; y <= bounds.bottom; y++) {
        for (size_t i = bounds.left / 8; i <= bounds.right / 8; i++) {
            const uint8_t diff = diff_byte(config, shown, next, y, i);
            if (diff == 0) { continue; }
            for (uint32_t pixel = 0; pixel < 8; pixel++) {
                const bool changed = (diff & pixel_bit(pixel)) != 0;
                if (changed && debt_of(state_at(state, static_cast<uint32_t>(i) * 8 + pixel, y)) + weight > ceiling) { return true; }
            }
        }
    }
    return false;
}

/* Changed pixel: add debt, clear its old edge flag (the waveform just drove it again). */
void add_debt(State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, uint32_t weight) {
    const Config &config = state.priv.config;
    for (uint32_t y = bounds.top; y <= bounds.bottom; y++) {
        for (size_t i = bounds.left / 8; i <= bounds.right / 8; i++) {
            const uint8_t diff = diff_byte(config, shown, next, y, i);
            for (uint32_t pixel = 0; pixel < 8 && diff != 0; pixel++) {
                if ((diff & pixel_bit(pixel)) == 0) { continue; }
                uint8_t &state_pixel = state_at(state, static_cast<uint32_t>(i) * 8 + pixel, y);
                set_flag(state, state_pixel, FLAG_NONE);
                set_debt(state_pixel, debt_of(state_pixel) + weight);
                state.priv.max_debt = std::max(state.priv.max_debt, debt_of(state_pixel));
            }
        }
    }
}

/*
 * REDRAW_WINDOW: every pixel of `window` gets debt `weight`, changed or not, and cleanup_plane() then selects all of them.
 * An unchanged black pixel runs the hold LUT (0 V on lut10f50), so only this shake pulls old ink out of a layer's black.
 * Changed pixels lose their old edge flag (the waveform just drove them); unchanged ones keep it.
 */
void mark_window_dirty(State &state, const uint8_t *shown, const uint8_t *next, ink_display_rect_t window, uint32_t weight) {
    const Config &config = state.priv.config;
    for (uint32_t y = window.y; y < static_cast<uint32_t>(window.y) + window.height; y++) {
        for (uint32_t x = window.x; x < static_cast<uint32_t>(window.x) + window.width; x++) {
            uint8_t &state_pixel = state_at(state, x, y);
            if (is_white(config, shown, x, y) != is_white(config, next, x, y)) { set_flag(state, state_pixel, FLAG_NONE); }
            set_debt(state_pixel, debt_of(state_pixel) + weight);
            state.priv.max_debt = std::max(state.priv.max_debt, debt_of(state_pixel));
        }
    }
}

/* ---- Edge flags (US 11,568,827, col. 11) ---- */

struct Offset {
    int32_t dx;
    int32_t dy;
};

constexpr std::array<Offset, 4> CARDINAL = {
    {{0, -1}, {-1, 0}, {1, 0}, {0, 1}}
};

struct Point {
    uint32_t x;
    uint32_t y;
};

/* Pixel (x + dx, y + dy) if it is on the panel. */
std::optional<Point> neighbor(const Config &config, uint32_t x, uint32_t y, Offset offset) {
    const int64_t nx = static_cast<int64_t>(x) + offset.dx;
    const int64_t ny = static_cast<int64_t>(y) + offset.dy;
    if (nx < 0 || ny < 0 || nx >= config.width || ny >= config.height) { return std::nullopt; }
    return Point{.x = static_cast<uint32_t>(nx), .y = static_cast<uint32_t>(ny)};
}

/* The 8 neighbours, clipped to the panel; reads 3 rows of priv.pixel_state directly. */
bool any_flag_around(const State &state, uint32_t x, uint32_t y) {
    const Config  &config = state.priv.config;
    const uint32_t left   = x > 0 ? x - 1 : 0;
    const uint32_t right  = x + 1 < config.width ? x + 1 : x;
    const uint32_t top    = y > 0 ? y - 1 : 0;
    const uint32_t bottom = y + 1 < config.height ? y + 1 : y;
    for (uint32_t row = top; row <= bottom; row++) {
        const uint8_t *row_state = &state.priv.pixel_state[static_cast<size_t>(row) * config.width];
        for (uint32_t column = left; column <= right; column++) {
            if ((row != y || column != x) && flag_of(row_state[column]) != FLAG_NONE) { return true; }
        }
    }
    return false;
}

/* Edge flag for the unchanged pixel (x, y), or FLAG_NONE. */
uint8_t edge_flag(const State &state, const uint8_t *shown, const uint8_t *next, uint32_t x, uint32_t y) {
    const Config &config              = state.priv.config;
    const bool    white               = is_white(config, next, x, y);
    bool          all_next_white      = true;
    bool          any_shown_not_white = false;
    bool          any_turned_black    = false;
    for (const Offset offset : CARDINAL) {
        const std::optional<Point> n = neighbor(config, x, y, offset);
        if (!n) { continue; }
        const bool next_white  = is_white(config, next, n->x, n->y);
        const bool shown_white = is_white(config, shown, n->x, n->y);
        all_next_white         = all_next_white && next_white;
        any_shown_not_white    = any_shown_not_white || !shown_white;
        any_turned_black       = any_turned_black || (shown_white && !next_white);
    }
    if (white && all_next_white && any_shown_not_white) { return FLAG_DARK; }
    if (!white && any_turned_black) { return FLAG_LIGHT; }
    return FLAG_NONE;
}

/* Differing bits of row y, byte i; 0 outside the panel. */
uint8_t diff_at(const Config &config, const uint8_t *shown, const uint8_t *next, int64_t y, int64_t i) {
    if (y < 0 || y >= config.height || i < 0 || i >= static_cast<int64_t>(row_bytes(config))) { return 0; }
    return diff_byte(config, shown, next, static_cast<uint32_t>(y), static_cast<size_t>(i));
}

/* Pixels of the byte with at least one changed 4-neighbour: row above, row below, left, right. */
uint8_t near_change(const Config &config, const uint8_t *shown, const uint8_t *next, uint32_t y, size_t i) {
    const uint8_t here  = diff_at(config, shown, next, y, static_cast<int64_t>(i));
    const uint8_t left  = diff_at(config, shown, next, y, static_cast<int64_t>(i) - 1);
    const uint8_t right = diff_at(config, shown, next, y, static_cast<int64_t>(i) + 1);
    /* pixel x + 1 shifted to x, and pixel x - 1 shifted to x */
    const uint8_t sideways = static_cast<uint8_t>((here << 1) | (right >> 7)) | static_cast<uint8_t>((here >> 1) | (left << 7));
    return static_cast<uint8_t>(diff_at(config, shown, next, static_cast<int64_t>(y) - 1, static_cast<int64_t>(i))
                                | diff_at(config, shown, next, static_cast<int64_t>(y) + 1, static_cast<int64_t>(i))
                                | sideways);
}

/*
 * Mark row by row inside the changed window grown by 1 px; only unchanged pixels with no flag and no flagged
 * neighbour. Both flag rules need a changed 4-neighbour, so only unchanged pixels next to a changed one are checked.
 */
void mark_edges(State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds) {
    const Config  &config = state.priv.config;
    const uint32_t top    = bounds.top > 0 ? bounds.top - 1 : 0;
    const uint32_t left   = bounds.left > 0 ? bounds.left - 1 : 0;
    const uint32_t bottom = std::min<uint32_t>(bounds.bottom + 1, config.height - 1U);
    const uint32_t right  = std::min<uint32_t>(bounds.right + 1, config.width - 1U);
    for (uint32_t y = top; y <= bottom; y++) {
        for (size_t i = left / 8; i <= right / 8; i++) {
            const uint8_t candidates =
                static_cast<uint8_t>(near_change(config, shown, next, y, i) & ~diff_at(config, shown, next, y, static_cast<int64_t>(i)));
            for (uint32_t pixel = 0; pixel < 8 && candidates != 0; pixel++) {
                const uint32_t x = static_cast<uint32_t>(i) * 8 + pixel;
                if ((candidates & pixel_bit(pixel)) == 0 || x < left || x > right) { continue; }
                uint8_t &state_pixel = state_at(state, x, y);
                if (flag_of(state_pixel) != FLAG_NONE || any_flag_around(state, x, y)) { continue; }
                const uint8_t flag = edge_flag(state, shown, next, x, y);
                if (flag != FLAG_NONE) { set_flag(state, state_pixel, flag); }
            }
        }
    }
}

/* ---- Decide ---- */

uint32_t elapsed_ms(uint32_t from_ms, uint32_t to_ms) {
    return to_ms - from_ms;
}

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

bool has_dirt(const State &state) {
    return state.priv.max_debt > 0 || state.priv.flagged_count > 0;
}

} // namespace

ink_display_policy_error_t ink_display_policy_decide(ink_display_policy_state_t *state, const uint8_t *shown, const uint8_t *next,
                                                     ink_display_policy_request_t request, uint32_t now_ms,
                                                     ink_display_policy_decision_t *out_decision) {
    if (state == nullptr || next == nullptr || out_decision == nullptr || !request_valid(request)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    if (state->priv.shown_valid && shown == nullptr) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    const Config &config = state->priv.config;

    const bool before_sleep = (request.flags & INK_DISPLAY_POLICY_FLAG_BEFORE_SLEEP) != 0;
    if (!state->priv.shown_valid || (before_sleep && has_dirt(*state))) {
        start_idle_period(*state, request, now_ms);
        *out_decision = decide_clean(*state, INK_DISPLAY_CLEANUP_STRONG);
        return INK_DISPLAY_POLICY_OK;
    }
    const std::optional<Bounds> found = find_changed_bounds(config, shown, next);
    if (!found) {
        state->priv.defer = (request.flags & INK_DISPLAY_POLICY_FLAG_DEFER_CLEANUP) != 0;
        *out_decision     = decision_none();
        return INK_DISPLAY_POLICY_OK;
    }
    const Bounds &changed = *found;
    const bool    active  = start_idle_period(*state, request, now_ms);

    const bool                 after_wake = state->priv.after_wake;
    const ink_display_rect_t   window     = after_wake ? whole_screen(config) : make_window(config, changed);
    const ink_display_intent_t intent     = resolve_intent(config, request.intent, window);
    const uint32_t             weight     = config.debt_weights[intent];
    state->priv.after_wake                = false;

    if (intent == INK_DISPLAY_INTENT_PAGE && state->priv.max_debt >= config.debt_page) {
        /* PAGE debt reached debt_page: clean the whole panel before it accumulates further. */
        *out_decision = decide_clean(*state, INK_DISPLAY_CLEANUP_STRONG);
        return INK_DISPLAY_POLICY_OK;
    }
    if (!after_wake && ((request.flags & INK_DISPLAY_POLICY_FLAG_REDRAW_WINDOW) != 0 || intent == INK_DISPLAY_INTENT_PAGE)) {
        /* The app opened or closed a layer, or switched page: drive the whole window, not only the pixels that changed
         * colour. A PAGE draw with the old plane = shown frame leaves unchanged black pixels undriven and faint next to
         * driven ones, so the other page shows through. decide_fast() turns this into cleanup strong at fast_limit. */
        mark_window_dirty(*state, shown, next, window, std::max<uint32_t>(weight, 1));
        *out_decision = decide_fast(*state, window);
        return INK_DISPLAY_POLICY_OK;
    }
    if (!after_wake && would_exceed(*state, shown, next, changed, weight, state->priv.ceiling)) {
        if (!active) {
            *out_decision = decide_clean(*state, INK_DISPLAY_CLEANUP_STRONG);
            return INK_DISPLAY_POLICY_OK;
        }
        /* Changed pixels get debt (at least 1), so cleanup_plane() selects them with the other dirty pixels; clean
         * pixels around them (text) are not driven. */
        /* REVIEW(display_policy): local cleanup fast with clean_full50 is not benched yet; rerun the cell flip test
         * on BB0 (whole-panel clean_full100 greyed the text, 2026-11-09). */
        add_debt(*state, shown, next, changed, std::max<uint32_t>(weight, 1));
        *out_decision = decide_fast(*state, window);
        return INK_DISPLAY_POLICY_OK;
    }
    add_debt(*state, shown, next, changed, weight);
    if (config.marks_edges[intent]) { mark_edges(*state, shown, next, changed); }

    *out_decision = decision_draw(intent, window);
    return INK_DISPLAY_POLICY_OK;
}

/* ---- Idle cleanup stages ---- */

namespace {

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

} // namespace

ink_display_policy_error_t ink_display_policy_idle(const ink_display_policy_state_t *state, uint32_t now_ms,
                                                   ink_display_policy_idle_t *out_idle) {
    if (state == nullptr || out_idle == nullptr) { return INK_DISPLAY_POLICY_ERROR_ARGUMENT; }
    *out_idle         = {};
    out_idle->action  = INK_DISPLAY_ACTION_NONE;
    out_idle->wait_ms = INK_DISPLAY_POLICY_WAIT_FOREVER;
    if (!state->priv.shown_valid || state->priv.after_wake || !state->priv.has_frame || state->priv.defer) { return INK_DISPLAY_POLICY_OK; }

    const uint32_t elapsed = elapsed_ms(state->priv.last_frame_ms, now_ms);
    for (const Stage &stage : pending_stages(*state)) {
        if (elapsed >= stage.after_ms) {
            out_idle->action  = INK_DISPLAY_ACTION_CLEANUP;
            out_idle->cleanup = stage.cleanup;
            return INK_DISPLAY_POLICY_OK;
        }
        out_idle->wait_ms = std::min(out_idle->wait_ms, stage.after_ms - elapsed);
    }
    return INK_DISPLAY_POLICY_OK;
}

namespace {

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

} // namespace

ink_display_policy_error_t ink_display_policy_cleanup_plane(const ink_display_policy_state_t *state, const uint8_t *shown,
                                                            ink_display_cleanup_t cleanup, uint8_t *out_old,
                                                            ink_display_rect_t *out_window) {
    if (state == nullptr || shown == nullptr || out_old == nullptr || out_window == nullptr || !cleanup_valid(cleanup)) {
        return INK_DISPLAY_POLICY_ERROR_ARGUMENT;
    }
    const Config &config = state->priv.config;
    std::memcpy(out_old, shown, row_bytes(config) * config.height);
    Bounds bounds;
    for (uint32_t y = 0; y < config.height; y++) {
        for (uint32_t x = 0; x < config.width; x++) {
            if (!selected_for(*state, shown, cleanup, x, y)) { continue; }
            invert_pixel(config, out_old, x, y);
            bounds.add(x, y);
        }
    }
    *out_window = bounds.empty() ? ink_display_rect_t{} : make_window(config, bounds);
    if (cleanup == INK_DISPLAY_CLEANUP_STRONG) { *out_window = whole_screen(config); }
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

uint32_t ink_display_policy_power_off_wait_ms(bool power_on, uint32_t power_off_ms, uint32_t last_drive_ms, uint32_t now_ms) {
    if (!power_on || power_off_ms == 0) { return INK_DISPLAY_POLICY_WAIT_FOREVER; }
    const uint32_t idle_ms = now_ms - last_drive_ms;
    return idle_ms >= power_off_ms ? 0 : power_off_ms - idle_ms;
}
