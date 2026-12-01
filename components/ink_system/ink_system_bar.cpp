/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_bar.hpp"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_platform.h"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "views/system_bar_portrait_view.gen.h"

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>

/* ---- Bar ---- */
/* Bar of the open app: ink::Bar decides the look, this part turns it into pixels. The app draws the bar in its own
 * frames; system draws it alone only when no frame of the app will show the change. Main task only. */

namespace ink::system {
namespace {

constexpr const char *TAG             = "ink_system";
constexpr size_t      kHoldLabelBytes = 32;

/* Everything that decides the pixels of the bar. */
struct Content {
    ink::BarLook                      look{};
    const char                       *label_a = nullptr;
    const char                       *label_b = nullptr;
    const char                       *notice  = nullptr;
    std::array<char, kHoldLabelBytes> hold_label{};
};

ink::Bar             s_bar;
ink_ui_canvas_t      s_canvas{}; /* WARN: must not move after ink_ui_canvas_init() */
const char          *s_notice = nullptr;
Content              s_drawn{}; /* content drawn last */
ink_platform_timer_t s_bar_timer;

const char *gesture_command_label(const BarLabels &labels, const ink_gesture_t &gesture) noexcept {
    if (labels.command_label == nullptr || labels.app_table == nullptr) { return ""; }
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(labels.scene_table, *labels.app_table, gesture);
    if (!command) { return ""; }
    return labels.command_label(*command);
}

const char *press_label(const BarLabels &labels, ink_gesture_button_t button) noexcept {
    const ink_gesture_t gesture = {
        .modifier = INK_GESTURE_MODIFIER_NONE,
        .source   = INK_GESTURE_SOURCE_BUTTON,
        .button   = button,
        .type     = INK_GESTURE_TYPE_PRESS,
    };
    return gesture_command_label(labels, gesture);
}

Content build_content(const BarLabels &labels) noexcept {
    Content content{};
    content.look    = s_bar.look();
    content.label_a = press_label(labels, INK_GESTURE_BUTTON_A);
    content.label_b = press_label(labels, INK_GESTURE_BUTTON_B);
    content.notice  = s_notice;
    if (!content.look.is_held) { return content; }
    const char *label = gesture_command_label(labels, content.look.held);
    if (label[0] != '\0') { std::snprintf(content.hold_label.data(), content.hold_label.size(), "Thả: %s", label); }
    return content;
}

/* Field by field: padding bytes of the structs have no defined value. */
bool content_equal(const Content &a, const Content &b) noexcept {
    return a.look.buttons == b.look.buttons
        && a.look.hug == b.look.hug
        && a.label_a == b.label_a
        && a.label_b == b.label_b
        && a.notice == b.notice
        && std::strcmp(a.hold_label.data(), b.hold_label.data()) == 0;
}

bool has_arm(ink::BarButton button) noexcept {
    return button == ink::BarButton::Reach || button == ink::BarButton::Modifier;
}

/* TODO(system): battery level and charging once the board can measure them; landscape bar once system knows the
 * orientation. */
void draw_content(ink_ui_canvas_t &canvas, const Content &content) noexcept {
    const ink::BarButton a      = content.look.buttons[0];
    const ink::BarButton b      = content.look.buttons[1];
    const bool           hug    = content.look.hug;
    const bool           arm_a  = !hug && has_arm(a);
    const bool           arm_b  = !hug && has_arm(b);
    const bool           middle = !hug && !arm_a && !arm_b; /* arms and hug cover the middle */
    const bool           hold   = middle && content.hold_label[0] != '\0';
    const bool           notice = middle && !hold && content.notice != nullptr;

    system_bar_portrait_view_data_t data{};
    data.show_a_idle          = !hug && a == ink::BarButton::Idle;
    data.show_a_press         = !hug && a == ink::BarButton::Press;
    data.show_a_double_press  = !hug && a == ink::BarButton::DoublePress;
    data.show_a_hold_short    = !hug && a == ink::BarButton::HoldShort;
    data.show_a_hold          = !hug && a == ink::BarButton::Hold;
    data.show_a_hold_long     = !hug && a == ink::BarButton::HoldLong;
    data.show_a_reach         = !hug && a == ink::BarButton::Reach;
    data.show_a_modifier      = !hug && a == ink::BarButton::Modifier;
    data.show_b_idle          = !hug && b == ink::BarButton::Idle;
    data.show_b_press         = !hug && b == ink::BarButton::Press;
    data.show_b_double_press  = !hug && b == ink::BarButton::DoublePress;
    data.show_b_hold_short    = !hug && b == ink::BarButton::HoldShort;
    data.show_b_hold          = !hug && b == ink::BarButton::Hold;
    data.show_b_hold_long     = !hug && b == ink::BarButton::HoldLong;
    data.show_b_reach         = !hug && b == ink::BarButton::Reach;
    data.show_b_modifier      = !hug && b == ink::BarButton::Modifier;
    data.show_battery_unknown = true;
    data.show_hint            = middle && !hold && !notice;
    data.label_a              = content.label_a;
    data.label_b              = content.label_b;
    data.show_notice          = notice;
    data.notice               = content.notice != nullptr ? content.notice : "";
    data.show_hold            = hold;
    data.hold_label           = content.hold_label.data();
    data.show_arm_a           = arm_a;
    data.show_arm_b           = arm_b;
    data.show_hug             = hug;
    system_bar_portrait_view_draw_bar(&canvas, &data);
}

/* Draw only the bar into a frame and submit it, if the bar differs from what was drawn last.
 * PERF(system): the debt of the bar counts for the whole panel, so a bar change can end in a whole-panel cleanup.
 * REVIEW(system): intent UI adds debt 2 per change; not measured on BB0. */
void refresh_bar(const BarLabels &labels) {
    const Content content = build_content(labels);
    if (content_equal(content, s_drawn)) { return; }
    ink::draw_frame(s_canvas, TAG, INK_DISPLAY_INTENT_UI, 0, [&] {
        draw_content(s_canvas, content);
        s_drawn = content;
    });
}

} // namespace

/* ---- Boot ---- */

bool bar_init(const ink_display_frame_info_t &info) {
    s_bar.reset();
    return ink_ui_canvas_init(&s_canvas, &info, INK_UI_ROTATION_0) == INK_UI_OK;
}

esp_err_t bar_create_timer(ink_platform_timer_callback_t callback) {
    return ink_platform_timer_create(callback, nullptr, "ink_bar", &s_bar_timer);
}

/* ---- Main task ---- */

void bar_gesture(const ink_gesture_t &gesture, uint32_t now_ms) {
    s_notice = nullptr;
    s_bar.on_gesture(gesture, now_ms);
}

void bar_tick(uint32_t now_ms) {
    s_bar.tick(now_ms);
}

/* Feed the held gesture to the bar, set its timer, and draw the bar alone if it changed. A frame still pending, or a
 * scene in the middle of a two-phase draw, goes first: the next display report calls this again. */
void bar_update() {
    ink_gesture_progress_t progress;
    s_bar.on_progress(ink_input_progress(&progress) ? &progress : nullptr);

    if (const std::optional<uint32_t> deadline_ms = s_bar.next_deadline()) {
        const int32_t remaining_ms = static_cast<int32_t>(*deadline_ms - ink_platform_now_ms());
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_start(s_bar_timer, remaining_ms > 0 ? static_cast<uint32_t>(remaining_ms) : 1));
    }
    if (!bar_refresh_allowed()) { return; }
    if (!session_active() || ink_display_has_pending()) { return; }
    if (const std::optional<BarLabels> labels = bar_labels()) { refresh_bar(*labels); }
}

} // namespace ink::system

/* ---- API for apps ---- */

void ink_system_draw_bar(ink_ui_canvas_t *canvas) {
    if (canvas == nullptr) { return; }
    if (const std::optional<ink::system::BarLabels> labels = ink::system::bar_labels()) {
        ink::system::s_drawn = ink::system::build_content(*labels);
        ink::system::draw_content(*canvas, ink::system::s_drawn);
    }
}

void ink_system_notice(const char *text) {
    ink::system::s_notice = text;
}
