/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "ink_kit.h"
#include "ink_settings.hpp"
#include "ink_system_frame.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <optional>
#include <span>

/* ---- Help sheet ---- */
/* Lists what every gesture does now, from the tables in use, so it cannot differ from what the buttons do. It covers
 * the scene without touching the scene stack: closing it only redraws the scene. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

/* Rows of the scene: the second group also holds the three rows of system. */
constexpr size_t kSystemRows = 3;
constexpr size_t kSceneRows  = SYSTEM_HELP_VIEW_FIRST_MAX + SYSTEM_HELP_VIEW_SECOND_MAX - kSystemRows;

/* Texts of ink::kHoldShortOptionsMs, same order. */
constexpr std::array<const char *, ink::kHoldShortOptionsMs.size()> kHoldShortTexts{"giữ 0,4 s", "giữ 0,6 s", "giữ 0,8 s"};

const char *hold_short_text(uint16_t hold_short_ms) noexcept {
    const auto *const at = std::ranges::find(ink::kHoldShortOptionsMs, hold_short_ms);
    return at == ink::kHoldShortOptionsMs.end() ? "giữ" : kHoldShortTexts[static_cast<size_t>(at - ink::kHoldShortOptionsMs.begin())];
}

/* How to make the gesture. The hold times are the defaults of ink_input.c; only the short one is a setting. */
const char *how_text(const ink_gesture_t &gesture, uint16_t hold_short_ms) noexcept {
    if (gesture.modifier != INK_GESTURE_MODIFIER_NONE) { return "giữ rồi bấm"; }
    switch (gesture.type) {
        case INK_GESTURE_TYPE_PRESS:
            return "bấm";
        case INK_GESTURE_TYPE_DOUBLE_PRESS:
            return "bấm đúp";
        case INK_GESTURE_TYPE_HOLD_SHORT:
            return hold_short_text(hold_short_ms);
        case INK_GESTURE_TYPE_HOLD:
        case INK_GESTURE_TYPE_HOLD_AB_SHORT:
            return "giữ 2 s";
        case INK_GESTURE_TYPE_HOLD_LONG:
            return "giữ 8 s";
        case INK_GESTURE_TYPE_HOLD_AB_LONG:
            return "giữ 30 s";
    }
    return "";
}

const char *shared_label(ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            return "Tới";
        case INK_KEYMAP_COMMAND_PREV:
            return "Lùi";
        case INK_KEYMAP_COMMAND_SELECT:
            return "Chọn";
        case INK_KEYMAP_COMMAND_BACK:
            return "Quay lại";
        default:
            return "";
    }
}

ink_kit_help_row_t row_of(const ink_gesture_t &gesture, const char *label, uint16_t hold_short_ms) noexcept {
    return {.label = label, .side = how_text(gesture, hold_short_ms), .gesture = ink_kit_gesture_of(gesture)};
}

ink_gesture_t ab_gesture(ink_gesture_type_t type) noexcept {
    return {.modifier = INK_GESTURE_MODIFIER_NONE, .source = INK_GESTURE_SOURCE_BUTTON, .button = INK_GESTURE_BUTTON_AB, .type = type};
}

} // namespace

/* Commands of the scene, its own table first; an entry of the app table the scene overrides is not reachable. */
size_t AppHost::list_commands(const TopScene &top, std::span<ink_kit_help_row_t> rows) const noexcept {
    size_t count = 0;
    for (const ink_keymap_table_t *table : {&scene_table_, &app_table_}) {
        for (const ink_keymap_entry_t &entry : std::span{table->entries}.first(table->count)) {
            const std::optional<ink_keymap_command_t> reached = ink::keymap_lookup(&scene_table_, app_table_, entry.gesture);
            if (!reached
                || *reached != entry.command
                || (table == &app_table_ && ink::keymap_lookup(nullptr, scene_table_, entry.gesture))) {
                continue;
            }
            const char *label = top.scene.label_of(top.state, entry.command);
            if (label == nullptr) { label = shared_label(entry.command); }
            if (label[0] == '\0' || count == rows.size()) { continue; }
            rows[count++] = row_of(entry.gesture, label, hold_short_ms_);
        }
    }
    return count;
}

void AppHost::draw_help(const TopScene &top) noexcept {
    std::array<ink_kit_help_row_t, kSceneRows + kSystemRows> rows{};
    size_t                                                   count = list_commands(top, std::span{rows}.first(kSceneRows));
    rows[count++]                                                  = row_of(bindings_[INK_KEYMAP_COMMAND_HELP], "Đóng", hold_short_ms_);
    rows[count++] = row_of(ab_gesture(INK_GESTURE_TYPE_HOLD_AB_SHORT), "Về Home", hold_short_ms_);
    rows[count++] = row_of(ab_gesture(INK_GESTURE_TYPE_HOLD_AB_LONG), "Tắt nguồn", hold_short_ms_);

    /* Landscape shows the two groups side by side, so the rows of system start the second one when the first has room. */
    const size_t first     = std::min<size_t>(count - kSystemRows, SYSTEM_HELP_VIEW_FIRST_MAX);
    help_data_             = {};
    help_data_.header      = {.title = "Trợ giúp", .side = "", .tone = INK_KIT_HEADER_TONE_STRONG};
    help_data_.first_count = static_cast<uint8_t>(first);
    std::ranges::copy(std::span{rows}.first(first), help_data_.first);
    help_data_.second_count = static_cast<uint8_t>(count - first);
    std::ranges::copy(std::span{rows}.subspan(first, count - first), help_data_.second);

    ink::draw_frame(screen_.canvas(), TAG, INK_DISPLAY_INTENT_UI, INK_DISPLAY_FLAG_REDRAW_WINDOW, [&] {
        system_help_view_draw(&screen_.canvas(), screen_.content_rect(), &help_data_);
        bar_.draw();
    });
}

void AppHost::open_help() noexcept {
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    wait_report_  = false; /* no second phase of a scene may draw over the sheet */
    is_help_open_ = true;
    draw_help(*top);
}

void AppHost::close_help() noexcept {
    is_help_open_                     = false;
    const std::optional<TopScene> top = top_scene();
    if (!top) { return; }
    closes_layer_ = true;
    top->scene.on_draw(top->state);
    closes_layer_ = false;
}

/* A layer that closes uncovers old content: every pixel of the window is driven, so no ghost of the sheet is left. */
FrameOptions AppHost::frame_options(ink_display_intent_t intent) const noexcept {
    if (closes_layer_) { return {.intent = INK_DISPLAY_INTENT_UI, .flags = INK_DISPLAY_FLAG_REDRAW_WINDOW}; }
    return {.intent = intent, .flags = 0};
}

} // namespace ink::system

/* ---- API for scenes ---- */

namespace ink::system {

FrameOptions frame_options(ink_display_intent_t intent) noexcept {
    return s_system.apps().frame_options(intent);
}

} // namespace ink::system
