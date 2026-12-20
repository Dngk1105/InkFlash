/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_bar.hpp"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_platform.h"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"
#include "views/system_bar_portrait_view.gen.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>

/* ---- Bar ---- */
/* Bar of the open app: ink::Bar decides the look, this part turns it into pixels. The app draws the bar in its own
 * frames; system draws it alone only when no frame of the app will show the change. Main task only. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

const char *gesture_command_label(const BarLabels &labels, const ink_gesture_t &gesture) noexcept {
    if (labels.app == nullptr || labels.app_table == nullptr) { return ""; }
    const std::optional<ink_keymap_command_t> command = ink::keymap_lookup(labels.scene_table, *labels.app_table, gesture);
    if (!command) { return ""; }
    return labels.app->command_label(*command);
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

/* Field by field: padding bytes of the structs have no defined value. */
bool content_equal(const BarContent &a, const BarContent &b) noexcept {
    return a.look.buttons == b.look.buttons
        && a.look.hug == b.look.hug
        && a.label_a == b.label_a
        && a.label_b == b.label_b
        && a.notice == b.notice
        && a.battery_percent == b.battery_percent
        && a.vbus_present == b.vbus_present
        && std::strcmp(a.hold_label.data(), b.hold_label.data()) == 0;
}

bool has_arm(ink::BarButton button) noexcept {
    return button == ink::BarButton::Reach || button == ink::BarButton::Modifier;
}

/* TODO(system): landscape bar once system knows the orientation. */
void draw_content(ink_ui_canvas_t &canvas, const BarContent &content) noexcept {
    const ink::BarButton a      = content.look.buttons[0];
    const ink::BarButton b      = content.look.buttons[1];
    const bool           hug    = content.look.hug;
    const bool           arm_a  = !hug && has_arm(a);
    const bool           arm_b  = !hug && has_arm(b);
    const bool           middle = !hug && !arm_a && !arm_b; /* arms and hug cover the middle */
    const bool           hold   = middle && content.hold_label[0] != '\0';
    const bool           notice = middle && !hold && content.notice != nullptr;

    system_bar_portrait_view_data_t data{};
    data.show_a_idle         = !hug && a == ink::BarButton::Idle;
    data.show_a_press        = !hug && a == ink::BarButton::Press;
    data.show_a_double_press = !hug && a == ink::BarButton::DoublePress;
    data.show_a_hold_short   = !hug && a == ink::BarButton::HoldShort;
    data.show_a_hold         = !hug && a == ink::BarButton::Hold;
    data.show_a_hold_long    = !hug && a == ink::BarButton::HoldLong;
    data.show_a_reach        = !hug && a == ink::BarButton::Reach;
    data.show_a_modifier     = !hug && a == ink::BarButton::Modifier;
    data.show_b_idle         = !hug && b == ink::BarButton::Idle;
    data.show_b_press        = !hug && b == ink::BarButton::Press;
    data.show_b_double_press = !hug && b == ink::BarButton::DoublePress;
    data.show_b_hold_short   = !hug && b == ink::BarButton::HoldShort;
    data.show_b_hold         = !hug && b == ink::BarButton::Hold;
    data.show_b_hold_long    = !hug && b == ink::BarButton::HoldLong;
    data.show_b_reach        = !hug && b == ink::BarButton::Reach;
    data.show_b_modifier     = !hug && b == ink::BarButton::Modifier;
    if (content.vbus_present) {
        data.show_battery_charging = true;
    } else if (content.battery_percent > 100) {
        data.show_battery_unknown = true;
    } else if (content.battery_percent <= 20) {
        data.show_battery_level_1 = true;
    } else if (content.battery_percent <= 40) {
        data.show_battery_level_2 = true;
    } else if (content.battery_percent <= 60) {
        data.show_battery_level_3 = true;
    } else if (content.battery_percent <= 80) {
        data.show_battery_level_4 = true;
    } else {
        data.show_battery_level_5 = true;
    }
    data.show_hint   = middle && !hold && !notice;
    data.label_a     = content.label_a;
    data.label_b     = content.label_b;
    data.show_notice = notice;
    data.notice      = content.notice != nullptr ? content.notice : "";
    data.show_hold   = hold;
    data.hold_label  = content.hold_label.data();
    data.show_arm_a  = arm_a;
    data.show_arm_b  = arm_b;
    data.show_hug    = hug;
    system_bar_portrait_view_draw_bar(&canvas, &data);
}

} // namespace

/* ---- Boot ---- */

bool BarView::init(const ink_display_frame_info_t &info) noexcept {
    bar_.reset();
    return ink::Canvas(canvas_).init(info, INK_UI_ROTATION_0) == INK_UI_OK;
}

void BarView::set_power(const ink_hal_power_device_t *power) noexcept {
    power_ = power;
}

esp_err_t BarView::create_timer(ink_platform_timer_callback_t callback) noexcept {
    return ink_platform_timer_create(callback, nullptr, "ink_bar", &timer_);
}

/* ---- Main task ---- */

void BarView::on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept {
    notice_ = nullptr;
    bar_.on_gesture(gesture, now_ms);
}

void BarView::tick(uint32_t now_ms) noexcept {
    bar_.tick(now_ms);
}

/* Feed the held gesture to the bar, set its timer, and draw the bar alone if it changed. A frame still pending, or a
 * scene in the middle of a two-phase draw, goes first: the next display report calls this again. */
void BarView::update() noexcept {
    ink_gesture_progress_t progress;
    bar_.on_progress(ink_input_progress(&progress) ? &progress : nullptr);

    if (const std::optional<uint32_t> deadline_ms = bar_.next_deadline()) {
        const int32_t remaining_ms = static_cast<int32_t>(*deadline_ms - ink_platform_now_ms());
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_start(timer_, remaining_ms > 0 ? static_cast<uint32_t>(remaining_ms) : 1));
    }
    if (!apps_.bar_refresh_allowed()) { return; }
    if (!sleep_.session_active() || ink_display_has_pending()) { return; }
    if (const std::optional<BarLabels> labels = apps_.bar_labels()) { refresh(*labels); }
}

void BarView::draw_into(ink_ui_canvas_t &canvas) noexcept {
    if (const std::optional<BarLabels> labels = apps_.bar_labels()) {
        drawn_ = build_content(*labels);
        draw_content(canvas, drawn_);
    }
}

void BarView::set_notice(const char *text) noexcept {
    notice_ = text;
}

BarContent BarView::build_content(const BarLabels &labels) const noexcept {
    BarContent content{};
    content.look    = bar_.look();
    content.label_a = press_label(labels, INK_GESTURE_BUTTON_A);
    content.label_b = press_label(labels, INK_GESTURE_BUTTON_B);
    content.notice  = notice_;
    if (power_ != nullptr && power_->operations != nullptr) {
        if (power_->capabilities.has_battery_adc && power_->operations->read_battery_percent != nullptr) {
            uint8_t percent = INK_HAL_POWER_BATTERY_UNKNOWN;
            if (power_->operations->read_battery_percent(power_->context, &percent) == ESP_OK) { content.battery_percent = percent; }
        }
        if (power_->capabilities.has_vbus_detect && power_->operations->is_vbus_present != nullptr) {
            bool present = false;
            if (power_->operations->is_vbus_present(power_->context, &present) == ESP_OK) { content.vbus_present = present; }
        }
    }
    if (!content.look.is_held) { return content; }
    const char *label = gesture_command_label(labels, content.look.held);
    if (label[0] != '\0') { std::snprintf(content.hold_label.data(), content.hold_label.size(), "Thả: %s", label); }
    return content;
}

/* Draw only the bar into a frame and submit it, if the bar differs from what was drawn last.
 * PERF(system): the debt of the bar counts for the whole panel, so a bar change can end in a whole-panel cleanup.
 * REVIEW(system): intent UI adds debt 2 per change; not measured on BB0. */
void BarView::refresh(const BarLabels &labels) noexcept {
    const BarContent content = build_content(labels);
    if (content_equal(content, drawn_)) { return; }
    ink::draw_frame(canvas_, TAG, INK_DISPLAY_INTENT_UI, 0, [&] {
        draw_content(canvas_, content);
        drawn_ = content;
    });
}

} // namespace ink::system

/* ---- API for scenes ---- */

namespace ink::system {

void draw_bar(ink_ui_canvas_t &canvas) noexcept {
    s_system.bar().draw_into(canvas);
}

void notice(const char *text) noexcept {
    s_system.bar().set_notice(text);
}

} // namespace ink::system
