/* Design: docs/design/display/display.md */
#include "ink_display_policy_internal.hpp"

#include <algorithm>
#include <optional>

using namespace ink::policy;

namespace {

/* ---- Edge flags (US 11,568,827, col. 11) ---- */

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

/* Debt of a changed pixel after the draw. */
uint32_t debt_after(uint32_t debt, Charge charge) {
    const uint32_t sum = debt + charge.weight;
    return charge.max == 0 ? sum : std::max(debt, std::min(sum, charge.max));
}

/* would_exceed() for the 8 pixels from (x, y) rightwards; `diff` has a bit for each changed one. */
bool byte_would_exceed(const State &state, uint8_t diff, uint32_t x, uint32_t y, Charge charge, uint32_t ceiling) {
    for (uint32_t pixel = 0; pixel < 8; pixel++) {
        if ((diff & pixel_bit(pixel)) == 0) { continue; }
        const uint32_t debt  = debt_of(state_at(state, x + pixel, y));
        const uint32_t after = debt_after(debt, charge);
        if (after > ceiling && (charge.max == 0 || after > debt)) { return true; }
    }
    return false;
}

} // namespace

namespace ink::policy {

/* Changed pixels are walked per byte: an unchanged byte skips all 8 pixels (PSRAM is slow; their state is not read). */

/* Some changed pixel in window would exceed `ceiling` after adding `charge`. A pixel already above charge.max does not count. */
bool would_exceed(const State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, Charge charge, uint32_t ceiling) {
    const Config &config = state.priv.config;
    for (uint32_t y = bounds.top; y <= bounds.bottom; y++) {
        for (size_t i = bounds.left / 8; i <= bounds.right / 8; i++) {
            const uint8_t diff = diff_byte(config, shown, next, y, i);
            if (diff != 0 && byte_would_exceed(state, diff, static_cast<uint32_t>(i) * 8, y, charge, ceiling)) { return true; }
        }
    }
    return false;
}

/* Changed pixel: add debt, clear its old edge flag (the waveform just drove it again). */
void add_debt(State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, Charge charge) {
    const Config &config = state.priv.config;
    for (uint32_t y = bounds.top; y <= bounds.bottom; y++) {
        for (size_t i = bounds.left / 8; i <= bounds.right / 8; i++) {
            const uint8_t diff = diff_byte(config, shown, next, y, i);
            for (uint32_t pixel = 0; pixel < 8 && diff != 0; pixel++) {
                if ((diff & pixel_bit(pixel)) == 0) { continue; }
                uint8_t &state_pixel = state_at(state, static_cast<uint32_t>(i) * 8 + pixel, y);
                set_flag(state, state_pixel, FLAG_NONE);
                set_debt(state_pixel, debt_after(debt_of(state_pixel), charge));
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

/* Pixel (x + dx, y + dy) if it is on the panel. */
std::optional<Point> neighbor(const Config &config, uint32_t x, uint32_t y, Offset offset) {
    const int64_t nx = static_cast<int64_t>(x) + offset.dx;
    const int64_t ny = static_cast<int64_t>(y) + offset.dy;
    if (nx < 0 || ny < 0 || nx >= config.width || ny >= config.height) { return std::nullopt; }
    return Point{.x = static_cast<uint32_t>(nx), .y = static_cast<uint32_t>(ny)};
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

} // namespace ink::policy
