/* Design: docs/design/display/display.md */
#include "ink_display_policy_internal.hpp"

#include <algorithm>
#include <optional>

using namespace ink::policy;

namespace ink::policy {

/* ---- 1-bit frames ---- */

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

/* ---- Per-pixel state ---- */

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

} // namespace ink::policy

bool ink_display_policy_changed_window(const ink_display_policy_config_t *config, const uint8_t *shown, const uint8_t *next,
                                       ink_display_rect_t *out_window) {
    if (config == nullptr || shown == nullptr || next == nullptr || out_window == nullptr || config->x_align == 0) { return false; }
    const std::optional<Bounds> bounds = find_changed_bounds(*config, shown, next);
    if (!bounds) { return false; }
    *out_window = make_window(*config, *bounds);
    return true;
}
