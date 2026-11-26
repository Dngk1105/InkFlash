/* Design: docs/design/ui.md */
#include "ink_ui_internal.hpp"

#include <algorithm>
#include <span>

using namespace ink::ui;

/* ---- Leaf functions ---- */

namespace {

/* Length of `rect` along `axis`: width for ROW, height for COLUMN; never below 0. */
int16_t axis_length(ink_ui_rect_t rect, ink_ui_axis_t axis) {
    return std::max<int16_t>(axis == INK_UI_AXIS_ROW ? rect.width : rect.height, 0);
}

/* Space left for flex slots: total - gap × (count - 1) - sum of fixed parts; never below 0. */
int16_t free_length(int16_t total, int16_t gap, std::span<const ink_ui_length_t> lengths) {
    if (total <= 0) { return 0; }
    int32_t fixed_sum = 0;
    for (const ink_ui_length_t &length : lengths) { fixed_sum += length.fixed; }
    const int32_t gaps = lengths.size() > 1 ? static_cast<int32_t>(gap) * static_cast<int32_t>(lengths.size() - 1) : 0;
    return to_i16(std::max<int32_t>(static_cast<int32_t>(total) - gaps - fixed_sum, 0));
}

/* Sum of the flex weights. */
uint16_t flex_sum(std::span<const ink_ui_length_t> lengths) {
    uint16_t sum = 0;
    for (const ink_ui_length_t &length : lengths) { sum += length.flex; }
    return sum;
}

/* Index of the last slot with flex > 0; the slot count when there is none. */
size_t last_flex_slot(std::span<const ink_ui_length_t> lengths) {
    for (size_t i = lengths.size(); i > 0; i--) {
        if (lengths[i - 1].flex > 0) { return i - 1; }
    }
    return lengths.size();
}

/* One slot of `rect`: starts `offset` px from the start of the axis, `length` px long, cut so that it stays inside
 * `rect` (length 0 when offset is past the end); spans the whole rect across the axis. */
ink_ui_rect_t slot_rect(ink_ui_rect_t rect, ink_ui_axis_t axis, int16_t offset, int16_t length) {
    const int16_t total          = axis_length(rect, axis);
    int16_t       clamped_length = 0;
    if (offset < 0) {
        clamped_length = std::clamp<int16_t>(to_i16(offset + length), 0, total);
        offset         = 0;
    } else if (offset >= total) {
        offset = total;
    } else {
        clamped_length = std::max<int16_t>(to_i16(std::min<int32_t>(length, total - offset)), 0);
    }
    if (axis == INK_UI_AXIS_ROW) {
        return {.x = to_i16(rect.x + offset), .y = rect.y, .width = clamped_length, .height = std::max<int16_t>(rect.height, 0)};
    }
    return {.x = rect.x, .y = to_i16(rect.y + offset), .width = std::max<int16_t>(rect.width, 0), .height = clamped_length};
}

/* Offset of a box of `size` px inside `outer` px for one alignment: 0, (outer - size) / 2, or outer - size. */
int16_t aligned_offset(int16_t outer, int16_t size, ink_ui_align_t align) {
    switch (align) {
        case INK_UI_ALIGN_START:
            return 0;
        case INK_UI_ALIGN_CENTER:
            return to_i16((outer - size) / 2);
        case INK_UI_ALIGN_END:
            return to_i16(outer - size);
        default:
            return 0;
    }
}

} // namespace

/* ---- API ---- */

ink_ui_rect_t ink_ui_rect_inset(ink_ui_rect_t rect, int16_t horizontal, int16_t vertical) {
    const int16_t width  = to_i16(rect.width - 2 * horizontal);
    const int16_t height = to_i16(rect.height - 2 * vertical);
    return {
        .x      = to_i16(width > 0 ? rect.x + horizontal : rect.x + rect.width / 2),
        .y      = to_i16(height > 0 ? rect.y + vertical : rect.y + rect.height / 2),
        .width  = std::max<int16_t>(width, 0),
        .height = std::max<int16_t>(height, 0),
    };
}

void ink_ui_rect_split(ink_ui_rect_t rect, ink_ui_axis_t axis, int16_t gap, const ink_ui_length_t *lengths, size_t count,
                       ink_ui_rect_t *out_rects) {
    if (lengths == nullptr || out_rects == nullptr || count == 0) { return; }
    const std::span<const ink_ui_length_t> slots{lengths, count};
    const int16_t                          free_px   = free_length(axis_length(rect, axis), gap, slots);
    const uint16_t                         weights   = flex_sum(slots);
    const size_t                           last_flex = last_flex_slot(slots);
    int16_t                                offset    = 0;
    int16_t                                shared    = 0; /* free space already handed out */
    for (size_t i = 0; i < count; i++) {
        int16_t share = weights > 0 ? to_i16(static_cast<int32_t>(free_px) * slots[i].flex / weights) : 0;
        if (i == last_flex) { share = to_i16(free_px - shared); }
        shared += share;
        const int16_t length = to_i16(slots[i].fixed + share);
        out_rects[i]         = slot_rect(rect, axis, offset, length);
        offset += length + gap;
    }
}

ink_ui_rect_t ink_ui_rect_align(ink_ui_rect_t outer, ink_ui_size_t size, ink_ui_align_t horizontal, ink_ui_align_t vertical) {
    return {
        .x      = to_i16(outer.x + aligned_offset(outer.width, size.width, horizontal)),
        .y      = to_i16(outer.y + aligned_offset(outer.height, size.height, vertical)),
        .width  = size.width,
        .height = size.height,
    };
}
