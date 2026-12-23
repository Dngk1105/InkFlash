/* Design: docs/design/app-framework.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_bar.hpp"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_kit.h"
#include "ink_platform.h"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"

#include <cstdint>
#include <optional>

/* ---- Screen and bar ---- */
/* The app draws the bar in its own frames; system draws it alone only when no frame of the app will show the change.
 * Main task only. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

constexpr int16_t kBarSize       = 33; /* height of the bar, or its width in landscape: 1 px line and 32 px content */
constexpr uint8_t kBatteryLevels = 5;  /* marks of the battery component */

/* 1 to 5 marks, 0 when the level is not known. */
uint8_t battery_level(uint8_t percent) noexcept {
    if (percent > 100) { return 0; }
    constexpr uint8_t kStep = 100 / kBatteryLevels;
    return percent == 0 ? 1 : static_cast<uint8_t>((percent + kStep - 1) / kStep);
}

} // namespace

/* ---- Screen ---- */

bool Screen::init(const ink_display_frame_info_t &info, bool landscape, bool bar_hidden) noexcept {
    bar_hidden_ = bar_hidden;
    return ink::Canvas(canvas_).init(info, landscape ? INK_UI_ROTATION_90 : INK_UI_ROTATION_0) == INK_UI_OK;
}

ink_ui_rect_t Screen::content_rect() const noexcept {
    ink_ui_rect_t rect = ink_ui_canvas_bounds(&canvas_);
    if (bar_hidden_) { return rect; }
    if (rect.width > rect.height) {
        rect.width = static_cast<int16_t>(rect.width - kBarSize);
    } else {
        rect.height = static_cast<int16_t>(rect.height - kBarSize);
    }
    return rect;
}

ink_ui_rect_t Screen::bar_rect() const noexcept {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(&canvas_);
    if (bounds.width > bounds.height) { return {static_cast<int16_t>(bounds.width - kBarSize), 0, kBarSize, bounds.height}; }
    return {0, static_cast<int16_t>(bounds.height - kBarSize), bounds.width, kBarSize};
}

/* ---- BarView ---- */

bool BarContent::operator==(const BarContent &other) const noexcept {
    return glyphs == other.glyphs
        && hint.text == other.hint.text
        && hint.glyph == other.hint.glyph
        && notice == other.notice
        && battery_level == other.battery_level
        && is_charging == other.is_charging;
}

void BarView::set_power(const ink_hal_power_device_t *power) noexcept {
    power_ = power;
}

esp_err_t BarView::create_timer(ink_platform_timer_callback_t callback) noexcept {
    return ink_platform_timer_create(callback, nullptr, "ink_bar", &timer_);
}

void BarView::set_show_press(bool show) noexcept {
    bar_.set_show_press(show);
}

void BarView::on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept {
    notice_ = nullptr;
    bar_.on_gesture(gesture, now_ms);
}

void BarView::tick(uint32_t now_ms) noexcept {
    bar_.tick(now_ms);
}

/* A frame still pending, or a scene in the middle of a two-phase draw, goes first: the next display report calls this
 * again.
 * PERF(system): the debt of the bar counts for the whole panel, so a bar change can end in a whole-panel cleanup;
 * debt_ui_max of the policy limits it. Not measured on BB0. */
void BarView::update() noexcept {
    const uint32_t         now_ms = ink_platform_now_ms();
    ink_gesture_progress_t progress;
    bar_.on_progress(ink_input_progress(&progress) ? &progress : nullptr, now_ms);

    if (const std::optional<uint32_t> deadline_ms = bar_.next_deadline()) {
        const int32_t remaining_ms = static_cast<int32_t>(*deadline_ms - now_ms);
        ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_start(timer_, remaining_ms > 0 ? static_cast<uint32_t>(remaining_ms) : 1));
    }
    if (screen_.bar_hidden() || !apps_.bar_refresh_allowed()) { return; }
    if (!sleep_.session_active() || ink_display_has_pending()) { return; }
    const BarContent content = build_content();
    if (content == drawn_) { return; }
    ink::draw_frame(screen_.canvas(), TAG, INK_DISPLAY_INTENT_UI, 0, [&] { draw_content(content); });
}

void BarView::draw() noexcept {
    if (!screen_.bar_hidden()) { draw_content(build_content()); }
}

void BarView::set_notice(const char *text) noexcept {
    notice_ = text;
}

BarContent BarView::build_content() const noexcept {
    BarContent content = {.glyphs = bar_.glyphs(), .hint = apps_.bar_hint(), .notice = notice_};
    if (power_ == nullptr || power_->operations == nullptr) { return content; }
    if (power_->capabilities.has_battery_adc && power_->operations->read_battery_percent != nullptr) {
        uint8_t percent = INK_HAL_POWER_BATTERY_UNKNOWN;
        if (power_->operations->read_battery_percent(power_->context, &percent) == ESP_OK) {
            content.battery_level = battery_level(percent);
        }
    }
    if (power_->capabilities.has_vbus_detect && power_->operations->is_vbus_present != nullptr) {
        bool present = false;
        if (power_->operations->is_vbus_present(power_->context, &present) == ESP_OK) { content.is_charging = present; }
    }
    return content;
}

/* EXTEND(system): signal level and the Wi-Fi, Bluetooth and offline icons once there is a radio. */
void BarView::draw_content(const BarContent &content) noexcept {
    ink_kit_system_bar_t bar{};
    bar.gesture              = content.glyphs;
    bar.status.icon          = content.is_charging ? &ink_kit_icon_charging_20 : nullptr;
    bar.status.battery.level = content.battery_level;
    if (content.notice != nullptr) {
        bar.left = INK_KIT_SYSTEM_BAR_LEFT_NOTICE;
        bar.text = content.notice;
    } else if (content.hint.text != nullptr) {
        bar.left         = INK_KIT_SYSTEM_BAR_LEFT_HINT;
        bar.text         = content.hint.text;
        bar.hint_gesture = content.hint.glyph;
    }
    ink_kit_system_bar(&screen_.canvas(), screen_.bar_rect(), &bar);
    drawn_ = content;
}

} // namespace ink::system

/* ---- API for scenes ---- */

namespace ink::system {

ink_ui_canvas_t &canvas() noexcept {
    return s_system.screen().canvas();
}

ink_ui_rect_t content_rect() noexcept {
    return s_system.screen().content_rect();
}

void draw_bar() noexcept {
    s_system.bar().draw();
}

void notice(const char *text) noexcept {
    s_system.bar().set_notice(text);
}

} // namespace ink::system
