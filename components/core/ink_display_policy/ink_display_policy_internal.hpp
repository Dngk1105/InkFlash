/* Design: docs/design/display/display.md */
#pragma once

/*
 * Internals shared by the .cpp files of ink_display_policy; other components cannot include this header.
 *   ink_display_policy.cpp          config, lifecycle, state queries, power-off wait, pixel clear
 *   ink_display_policy_frame.cpp    1-bit frame comparisons, changed window, per-pixel state updates
 *   ink_display_policy_debt.cpp     ghosting debt accumulation and edge flags
 *   ink_display_policy_decide.cpp   per-frame refresh decision
 *   ink_display_policy_cleanup.cpp  idle cleanup stages, cleanup plane, cleanup done
 */
#include "ink_display_policy.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>

namespace ink::policy {

using Config = ink_display_policy_config_t;
using State  = ink_display_policy_state_t;

/* pixel_state byte of one pixel. */
inline constexpr uint8_t FLAG_MASK  = 0x03;
inline constexpr uint8_t FLAG_NONE  = 0x00;
inline constexpr uint8_t FLAG_DARK  = 0x01; /* dark edge: unchanged white pixel next to a pixel that just left black */
inline constexpr uint8_t FLAG_LIGHT = 0x02; /* light edge: unchanged black pixel next to a pixel that just turned black */
inline constexpr int     DEBT_SHIFT = 2;
inline constexpr uint8_t DEBT_MASK  = 0x0F << DEBT_SHIFT;

/* Bits of stages_done. */
inline constexpr uint8_t STAGE_EDGE   = 1 << 0;
inline constexpr uint8_t STAGE_LIGHT  = 1 << 1;
inline constexpr uint8_t STAGE_STRONG = 1 << 2;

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

struct Offset {
    int32_t dx;
    int32_t dy;
};

inline constexpr std::array<Offset, 4> CARDINAL = {
    {{0, -1}, {-1, 0}, {1, 0}, {0, 1}}
};

struct Point {
    uint32_t x;
    uint32_t y;
};

/* What one draw adds to the debt of a changed pixel. */
struct Charge {
    uint32_t weight;
    uint32_t max; /* the draw never raises debt above this; 0 = no limit */
};

/* ---- Inline per-pixel and frame indexing ---- */

inline size_t row_bytes(const Config &config) {
    return (static_cast<size_t>(config.width) + 7) / 8;
}

/* Bit of pixel `pixel` (0..7) in its byte; leftmost pixel in the most significant bit. */
inline uint8_t pixel_bit(uint32_t pixel) {
    return static_cast<uint8_t>(0x80U >> pixel);
}

inline uint8_t &state_at(const State &state, uint32_t x, uint32_t y) {
    return state.priv.pixel_state[static_cast<size_t>(y) * state.priv.config.width + x];
}

inline uint8_t debt_of(uint8_t pixel) {
    return static_cast<uint8_t>((pixel & DEBT_MASK) >> DEBT_SHIFT);
}

inline uint8_t flag_of(uint8_t pixel) {
    return pixel & FLAG_MASK;
}

/* ---- ink_display_policy.cpp ---- */

size_t pixel_count(const Config &config);

/* Every pixel: debt 0, no edge flag; restart the cleanup stages and the cleanup fast count. */
void clear_pixels(State &state);

/* ---- ink_display_policy_frame.cpp ---- */

bool is_white(const Config &config, const uint8_t *frame, uint32_t x, uint32_t y);
void invert_pixel(const Config &config, uint8_t *frame, uint32_t x, uint32_t y);

/* Differing bits of a byte between two frames; padding bits at row end masked out. */
uint8_t diff_byte(const Config &config, const uint8_t *shown, const uint8_t *next, uint32_t y, size_t i);

/* Bounds of the differing pixels; nullopt if the frames are identical. */
std::optional<Bounds> find_changed_bounds(const Config &config, const uint8_t *shown, const uint8_t *next);

/* Bounds -> window, x edges aligned to x_align. */
ink_display_rect_t make_window(const Config &config, const Bounds &bounds);
ink_display_rect_t whole_screen(const Config &config);

void set_debt(uint8_t &pixel, uint32_t debt);
void set_flag(State &state, uint8_t &pixel, uint8_t flag);
void recompute_max_debt(State &state);

/* ---- ink_display_policy_debt.cpp ---- */

/* Some changed pixel in window would exceed `ceiling` after adding `charge`. A pixel already above charge.max does not count. */
bool would_exceed(const State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, Charge charge, uint32_t ceiling);

/* Changed pixel: add debt, clear its old edge flag (the waveform just drove it again). */
void add_debt(State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds, Charge charge);

/*
 * REDRAW_WINDOW: every pixel of `window` gets debt `weight`, changed or not, and cleanup_plane() then selects all of them.
 * An unchanged black pixel runs the hold LUT (0 V on lut10f50), so only this shake pulls old ink out of a layer's black.
 * Changed pixels lose their old edge flag (the waveform just drove them); unchanged ones keep it.
 */
void mark_window_dirty(State &state, const uint8_t *shown, const uint8_t *next, ink_display_rect_t window, uint32_t weight);

/* Pixel (x + dx, y + dy) if it is on the panel. */
std::optional<Point> neighbor(const Config &config, uint32_t x, uint32_t y, Offset offset);

/*
 * Mark row by row inside the changed window grown by 1 px; only unchanged pixels with no flag and no flagged
 * neighbour. Both flag rules need a changed 4-neighbour, so only unchanged pixels next to a changed one are checked.
 */
void mark_edges(State &state, const uint8_t *shown, const uint8_t *next, const Bounds &bounds);

/* ---- ink_display_policy_decide.cpp ---- */

uint32_t elapsed_ms(uint32_t from_ms, uint32_t to_ms);
bool     has_dirt(const State &state);

} // namespace ink::policy
