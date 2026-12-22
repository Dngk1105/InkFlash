/* Design: docs/design/wake-session.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_display.h"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <expected>
#include <optional>
#include <span>

/* ---- Wake session ---- */
/* Design: docs/design/wake-session.md. ink::Session decides; this part reads the clock, runs the idle timer, writes the
 * RTC slots, draws the background frame and calls deep sleep. All of it runs on the main task, except boot. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

constexpr uint16_t kSystemSlotVersion = 1; /* layout of SleepMetadata */
constexpr uint16_t kAppSlotVersion    = 1; /* layout of the app slot: ink::SceneSnapshot, then app-level state */
/* Worst-case BEFORE_SLEEP cleanup strong (tr0 <= 5 °C: 6840 ms DRF) + push pass + POF + in-flight draw. */
constexpr uint32_t kPowerOffTimeoutMs = 15000;

uint32_t crc32(const uint8_t *data, size_t length) {
    return ink_platform_crc32(data, length);
}

/* The RTC slot, or std::nullopt if the platform has none. */
std::optional<std::span<uint8_t>> rtc_slot(ink_platform_rtc_slot_t which) {
    uint8_t *bytes = nullptr;
    size_t   size  = 0;
    if (ink_platform_rtc_slot(which, &bytes, &size) != ESP_OK) { return std::nullopt; }
    return std::span<uint8_t>{bytes, size};
}

void save_system_slot(const SleepMetadata &metadata) {
    const std::optional<std::span<uint8_t>> slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM);
    if (!slot) { return; }
    const std::span<uint8_t> payload = ink::slot_payload(*slot);
    if (payload.size() < sizeof(metadata)) { return; }
    std::memcpy(payload.data(), &metadata, sizeof(metadata));
    if (ink::slot_seal(*slot, kSystemSlotVersion, sizeof(metadata), crc32) != ink::SessionError::Ok) { ESP_LOGE(TAG, "seal system slot"); }
}

/* Read the system RTC slot after a deep sleep wake; std::nullopt = slot invalid, boot as cold boot. */
std::optional<SleepMetadata> read_system_slot(uint8_t app_count) {
    const std::optional<std::span<uint8_t>> slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM);
    if (!slot) { return std::nullopt; }
    const std::span<const uint8_t> bytes{*slot};
    const std::optional<size_t>    length = ink::slot_check(bytes, kSystemSlotVersion, crc32);
    if (!length || *length != sizeof(SleepMetadata)) { return std::nullopt; }
    SleepMetadata metadata;
    std::memcpy(&metadata, ink::slot_payload(bytes).data(), sizeof(metadata));
    if (metadata.app_index >= app_count) { return std::nullopt; }
    return metadata;
}

/* Forget the system RTC slot: the next wake is handled as a cold boot. */
void invalidate_system_slot() {
    if (const std::optional<std::span<uint8_t>> slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM)) { std::ranges::fill(*slot, 0); }
}

} // namespace

/* ---- Boot ---- */

esp_err_t SleepControl::init(uint32_t idle_ms, uint64_t wake_pin_mask, int vbus_wake_pin) noexcept {
    wake_pin_mask_ = wake_pin_mask;
    vbus_wake_pin_ = vbus_wake_pin;
    if (session_.init(idle_ms) != ink::SessionError::Ok) { return ESP_ERR_INVALID_ARG; }
    return ESP_OK;
}

void SleepControl::set_power(const ink_hal_power_device_t *power) noexcept {
    power_ = power;
}

void SleepControl::set_due_count(uint16_t (*due_count)() noexcept) noexcept {
    due_count_ = due_count;
}

bool SleepControl::init_background(const ink_display_frame_info_t &info) noexcept {
    return ink::Canvas(background_canvas_).init(info, INK_UI_ROTATION_0) == INK_UI_OK;
}

esp_err_t SleepControl::create_idle_timer(ink_platform_timer_callback_t callback) noexcept {
    return ink_platform_timer_create(callback, nullptr, "ink_idle", &idle_timer_);
}

void SleepControl::boot_session() noexcept {
    /* Reset reason decides whether the RTC slots are read; only a deep sleep wake trusts them. */
    const ink::SessionEvent boot = {
        .type    = ink::SessionEventType::Boot,
        .time_ms = ink_platform_now_ms(),
        .value   = ink_platform_woke_from_deep_sleep() ? 1u : 0u,
    };
    const std::expected<ink::SessionOutput, ink::SessionError> output = session_.handle(boot);
    if (output && output->action == ink::SessionAction::Restore) {
        restored_ = read_system_slot(apps_.count());
        if (!restored_) { ESP_LOGW(TAG, "system RTC slot invalid: cold boot"); }
    }
}

bool SleepControl::restoring() const noexcept {
    return restored_.has_value();
}

void SleepControl::draw_restored_background(uint8_t *frame) noexcept {
    draw_background(frame, *restored_);
}

/* Open the app of the snapshot after wake (app slot invalid -> fresh open of that app), or Home on cold boot; then
 * start the idle timer. */
void SleepControl::handle_boot_message() noexcept {
    if (!restored_) {
        apps_.open_home();
    } else {
        const std::optional<std::span<uint8_t>> slot   = rtc_slot(INK_PLATFORM_RTC_SLOT_APP);
        const std::optional<size_t>             length = slot ? ink::slot_check(*slot, kAppSlotVersion, crc32) : std::nullopt;
        if (length && *length >= sizeof(ink::SceneSnapshot)) {
            const std::span<const uint8_t> payload = ink::slot_payload(std::span<const uint8_t>{*slot}).first(*length);
            ink::SceneSnapshot             scenes;
            std::memcpy(&scenes, payload.data(), sizeof(scenes));
            ESP_ERROR_CHECK_WITHOUT_ABORT(apps_.open(restored_->app_index, scenes, payload.subspan(sizeof(scenes))));
        } else {
            ESP_LOGW(TAG, "app RTC slot invalid: fresh open");
            ESP_ERROR_CHECK_WITHOUT_ABORT(apps_.open(restored_->app_index, std::nullopt, {}));
        }
    }
    run_session(ink::SessionEventType::Restored, 0);
}

/* ---- Session ---- */

void SleepControl::run_session(ink::SessionEventType type, uint32_t value) noexcept {
    const uint32_t now_ms = ink_platform_now_ms();
    if (type == ink::SessionEventType::Timer && session_.phase() == ink::SessionPhase::Save) {
        if (now_ms - save_started_ms_ < kPowerOffTimeoutMs) { return; } /* stale idle timer queued before Save */
        ESP_LOGE(TAG, "power_off report timed out after %lu ms: sleep without it, next wake is a cold boot",
                 static_cast<unsigned long>(kPowerOffTimeoutMs));
        invalidate_system_slot();
        enter_deep_sleep();
    }
    const ink::SessionEvent                                    event  = {.type = type, .time_ms = now_ms, .value = value};
    const std::expected<ink::SessionOutput, ink::SessionError> output = session_.handle(event);
    if (!output) { return; }
    switch (output->action) {
        case ink::SessionAction::ArmTimer:
            ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_start(idle_timer_, output->delay_ms));
            break;
        case ink::SessionAction::Save:
            ESP_LOGI(TAG, "save and sleep");
            save_and_draw_background();
            break;
        case ink::SessionAction::DeepSleep:
            ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_stop(idle_timer_));
            ESP_LOGI(TAG, "deep sleep");
            enter_deep_sleep();
            break;
        case ink::SessionAction::None:
        case ink::SessionAction::Restore: /* BOOT is handled in boot_session() */
        case ink::SessionAction::ColdBoot:
            break;
    }
}

bool SleepControl::session_active() const noexcept {
    return session_.phase() == ink::SessionPhase::Active;
}

/* Draw the background content into an already-bound canvas.
 * TODO(system): temporary screen drawn with ui; replace with the Figma view. The new one must name every wake button: on
 * BB1 a button stuck at sleep entry does not wake the machine, so a text that names only A can be wrong there. */
void SleepControl::draw_background_bound(const SleepMetadata &metadata) noexcept {
    ink::Canvas         canvas{background_canvas_};
    const ink_ui_rect_t bounds = canvas.bounds();
    canvas.fill(bounds, 0, INK_UI_PAINT_WHITE);
    const ink_ui_text_style_t style = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_CENTER, .max_lines = 0, .line_gap = 0};
    char                      text[96];
    if (metadata.battery_percent <= 100) {
        std::snprintf(text, sizeof(text), "Đang ngủ\n\nThẻ cần ôn: %u\nPin: %u%%\n\nBấm A để mở", static_cast<unsigned>(metadata.due_count),
                      static_cast<unsigned>(metadata.battery_percent));
    } else {
        std::snprintf(text, sizeof(text), "Đang ngủ\n\nThẻ cần ôn: %u\n\nBấm A để mở", static_cast<unsigned>(metadata.due_count));
    }
    const ink_ui_size_t size = canvas.text_measure(text, bounds.width, style);
    const ink_ui_rect_t area = ink::rect_align(bounds, size, INK_UI_ALIGN_CENTER, INK_UI_ALIGN_CENTER);
    canvas.text_draw(area, text, style, INK_UI_PAINT_BLACK);
}

/* Draw the background frame from metadata. Same firmware, same function, same numbers -> same pixels before sleep and
 * after wake, so wake does not flash. */
void SleepControl::draw_background(uint8_t *frame, const SleepMetadata &metadata) noexcept {
    ink::Canvas canvas{background_canvas_};
    canvas.bind(frame);
    draw_background_bound(metadata);
    canvas.bind(nullptr);
}

/* Write the scene stack and the app-level state of the open app into the app RTC slot. */
void SleepControl::save_app_slot() noexcept {
    if (!apps_.is_open()) { return; }
    const std::optional<std::span<uint8_t>> slot = rtc_slot(INK_PLATFORM_RTC_SLOT_APP);
    if (!slot) { return; }
    const std::span<uint8_t> payload = ink::slot_payload(*slot);
    if (payload.size() < sizeof(ink::SceneSnapshot)) { return; }
    apps_.save(payload);
    if (ink::slot_seal(*slot, kAppSlotVersion, payload.size(), crc32) != ink::SessionError::Ok) { ESP_LOGE(TAG, "seal app slot"); }
}

[[noreturn]] void SleepControl::enter_deep_sleep() noexcept {
    if (power_ != nullptr && power_->operations != nullptr && power_->operations->set_periph_power != nullptr) {
        ESP_ERROR_CHECK_WITHOUT_ABORT(power_->operations->set_periph_power(power_->context, false));
    }
    ink_platform_deep_sleep(wake_pin_mask_, vbus_wake_pin_);
}

/* SAVE: every module writes its snapshot, then the background frame goes to display with BEFORE_SLEEP. Deep sleep
 * follows the POWER_OFF report of that frame. */
void SleepControl::save_and_draw_background() noexcept {
    ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_stop(idle_timer_));
    apps_.cancel_after_report(); /* no second phase of a two-phase draw may cover the background frame */
    uint8_t battery_percent = INK_HAL_POWER_BATTERY_UNKNOWN;
    if (power_ != nullptr
        && power_->capabilities.has_battery_adc
        && power_->operations != nullptr
        && power_->operations->read_battery_percent != nullptr) {
        uint8_t measured = INK_HAL_POWER_BATTERY_UNKNOWN;
        if (power_->operations->read_battery_percent(power_->context, &measured) == ESP_OK) { battery_percent = measured; }
    }
    const SleepMetadata metadata = {
        .app_index       = apps_.open_index(),
        .battery_percent = battery_percent,
        .due_count       = due_count_ != nullptr ? due_count_() : static_cast<uint16_t>(0),
    };
    save_app_slot();
    save_system_slot(metadata);
    ink::FrameLease lease(background_canvas_);
    if (!lease) {
        ESP_LOGE(TAG, "acquire for the background frame: sleep without it, next wake is a cold boot");
        invalidate_system_slot();
        enter_deep_sleep();
    }
    draw_background_bound(metadata);
    const esp_err_t error = lease.submit(ink_platform_now_ms(), INK_DISPLAY_INTENT_PAGE, INK_DISPLAY_FLAG_BEFORE_SLEEP);
    if (error != ESP_OK) {
        ESP_LOGE(TAG, "submit of the background frame: %s", esp_err_to_name(error));
        invalidate_system_slot();
        enter_deep_sleep();
    }
    save_started_ms_ = ink_platform_now_ms();
    if (ink_platform_timer_start(idle_timer_, kPowerOffTimeoutMs) != ESP_OK) {
        ESP_LOGE(TAG, "power_off timeout timer: sleep without it, next wake is a cold boot");
        invalidate_system_slot();
        enter_deep_sleep();
    }
}

} // namespace ink::system

/* ---- API for scenes ---- */

namespace ink::system {

void keep_awake(uint32_t ms) noexcept {
    static_assert(ink::kKeepAwakeMaxMs == ink::kSessionKeepAwakeMaxMs, "keep awake caps differ");
    s_system.sleep().run_session(ink::SessionEventType::KeepAwake, ms);
}

void sleep() noexcept {
    s_system.sleep().run_session(ink::SessionEventType::Sleep, 0);
}

} // namespace ink::system
