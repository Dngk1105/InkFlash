/* Design: docs/design/wake-session.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_display.h"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_display_frame.h"
#include "ink_kit.h"
#include "ink_ui.h"
#include "ink_ui.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <expected>
#include <optional>
#include <span>
#include <tuple>

/* ---- Wake session ---- */
/* Design: docs/design/wake-session.md. ink::Session decides; this part reads the clock, runs the idle timer, writes the
 * RTC slots, draws the background frame and calls deep sleep. All of it runs on the main task, except boot. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

constexpr uint16_t kSystemSlotVersion = 2; /* layout of SleepMetadata */
constexpr uint16_t kAppSlotVersion    = 2; /* layout of the app slot: ink::SceneSnapshot, then app-level state */
constexpr uint16_t kCoverSlotVersion  = 1; /* layout of SleepCover */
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

/* Write `value` as the whole payload of a slot. */
template <class Value> void save_slot(ink_platform_rtc_slot_t which, uint16_t version, const Value &value) {
    const std::optional<std::span<uint8_t>> slot = rtc_slot(which);
    if (!slot) { return; }
    const std::span<uint8_t> payload = ink::slot_payload(*slot);
    if (payload.size() < sizeof(value)) { return; }
    std::memcpy(payload.data(), &value, sizeof(value));
    if (ink::slot_seal(*slot, version, sizeof(value), crc32) != ink::SessionError::Ok) { ESP_LOGE(TAG, "seal slot %d", which); }
}

/* Read what save_slot() wrote; false = slot not valid, `value` unchanged. */
template <class Value> [[nodiscard]] bool read_slot(ink_platform_rtc_slot_t which, uint16_t version, Value &value) {
    const std::optional<std::span<uint8_t>> slot = rtc_slot(which);
    if (!slot) { return false; }
    const std::span<const uint8_t> bytes{*slot};
    const std::optional<size_t>    length = ink::slot_check(bytes, version, crc32);
    if (!length || *length != sizeof(value)) { return false; }
    std::memcpy(&value, ink::slot_payload(bytes).data(), sizeof(value));
    return true;
}

/* Forget the system RTC slot: the next wake is handled as a cold boot. */
void invalidate_system_slot() {
    if (const std::optional<std::span<uint8_t>> slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM)) { std::ranges::fill(*slot, 0); }
}

/* Names every button that wakes the machine: with one of two stuck, the other one still works. Index: wake button mask. */
constexpr std::array<const char *, 4> kWakeTexts{"", "Bấm A để mở máy", "Bấm B để mở máy", "Bấm A hoặc B để mở máy"};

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

void SleepControl::set_cover(void (*cover)(SleepCover &) noexcept, uint8_t wake_buttons) noexcept {
    fill_cover_   = cover;
    wake_buttons_ = wake_buttons;
}

void SleepControl::set_frame_info(const ink_display_frame_info_t &info) noexcept {
    frame_info_ = info;
}

void SleepControl::set_preferences(bool landscape, uint32_t idle_ms) noexcept {
    landscape_ = landscape;
    session_.set_idle(idle_ms);
    run_session(ink::SessionEventType::Activity, 0); /* restarts the idle timer with the new time */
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
        SleepMetadata metadata{};
        if (read_slot(INK_PLATFORM_RTC_SLOT_SYSTEM, kSystemSlotVersion, metadata)
            && metadata.app_index < apps_.count()
            && read_slot(INK_PLATFORM_RTC_SLOT_COVER, kCoverSlotVersion, cover_)) {
            restored_  = metadata;
            landscape_ = metadata.landscape != 0;
        } else {
            ESP_LOGW(TAG, "system or cover RTC slot invalid: cold boot");
        }
    }
}

bool SleepControl::restoring() const noexcept {
    return restored_.has_value();
}

void SleepControl::draw_restored_background(uint8_t *frame) noexcept {
    (void)draw_cover(frame); /* only fails for a panel start() already refused */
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

/* Draw the background frame from cover_ and landscape_. Same firmware, same function, same bytes -> same pixels before
 * sleep and after wake, so wake does not flash. */
bool SleepControl::draw_cover(uint8_t *frame) noexcept {
    ink::Canvas canvas{background_canvas_};
    if (canvas.init(frame_info_, landscape_ ? INK_UI_ROTATION_90 : INK_UI_ROTATION_0) != INK_UI_OK) { return false; }
    canvas.bind(frame);
    const ink_ui_rect_t bounds = canvas.bounds();

    std::array<char, 8>                                            total{};
    std::array<char, 40>                                           tomorrow{};
    std::array<char, std::tuple_size_v<decltype(cover_.word)> + 2> word{};
    std::snprintf(total.data(), total.size(), "%u", static_cast<unsigned>(cover_.tomorrow));
    std::snprintf(tomorrow.data(), tomorrow.size(), "Ngày mai: %u thẻ", static_cast<unsigned>(cover_.tomorrow));

    cover_data_      = {};
    cover_data_.wake = kWakeTexts[wake_buttons_ % kWakeTexts.size()];
    if (cover_.has_card != 0) {
        const int16_t                  width = landscape_ ? SYSTEM_SLEEP_VIEW_WORD_LANDSCAPE_WIDTH : SYSTEM_SLEEP_VIEW_WORD_PORTRAIT_WIDTH;
        const ink_kit_word_title_fit_t fit = ink_kit_word_layout(&background_canvas_, cover_.word.data(), width, word.data(), word.size());
        const bool                     is_tall = fit == INK_KIT_WORD_TITLE_FIT_TWO_LINES && !landscape_;
        const ink_kit_word_title_t     title   = {.word = word.data(), .fit = fit};
        cover_data_.show_card                  = true;
        cover_data_.show_word                  = !is_tall;
        cover_data_.show_word_tall             = is_tall;
        cover_data_.word                       = title;
        cover_data_.word_tall                  = title;
        cover_data_.ipa                        = cover_.ipa.data();
        cover_data_.meaning                    = cover_.meaning.data();
        cover_data_.example                    = cover_.example.data();
        cover_data_.tomorrow                   = tomorrow.data();
    } else {
        cover_data_.show_none = true;
        cover_data_.total     = {.value = total.data(), .label = "thẻ"};
    }
    system_sleep_view_draw(&background_canvas_, bounds, &cover_data_);
    canvas.bind(nullptr);
    return true;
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

/* The panel will not show what the RTC slots describe: forget them, so the next wake is a cold boot, and sleep. */
[[noreturn]] void SleepControl::give_up_background(const char *what) noexcept {
    ESP_LOGE(TAG, "%s: sleep without the background frame, next wake is a cold boot", what);
    invalidate_system_slot();
    enter_deep_sleep();
}

/* SAVE: every module writes its snapshot, then the background frame goes to display with BEFORE_SLEEP. Deep sleep
 * follows the POWER_OFF report of that frame. */
void SleepControl::save_and_draw_background() noexcept {
    ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_stop(idle_timer_));
    apps_.cancel_after_report(); /* no second phase of a two-phase draw may cover the background frame */
    cover_ = {};
    if (fill_cover_ != nullptr) { fill_cover_(cover_); }
    save_app_slot();
    save_slot(INK_PLATFORM_RTC_SLOT_COVER, kCoverSlotVersion, cover_);
    save_slot(INK_PLATFORM_RTC_SLOT_SYSTEM, kSystemSlotVersion,
              SleepMetadata{.app_index = apps_.open_index(), .landscape = static_cast<uint8_t>(landscape_ ? 1 : 0)});

    uint8_t *frame = ink_display_acquire();
    if (frame == nullptr) { give_up_background("acquire"); }
    if (!draw_cover(frame)) { give_up_background("canvas"); }
    const esp_err_t error = ink_display_submit(frame, ink_platform_now_ms(), INK_DISPLAY_INTENT_PAGE, INK_DISPLAY_FLAG_BEFORE_SLEEP);
    if (error != ESP_OK) { give_up_background(esp_err_to_name(error)); }
    save_started_ms_ = ink_platform_now_ms();
    if (ink_platform_timer_start(idle_timer_, kPowerOffTimeoutMs) != ESP_OK) { give_up_background("power_off timeout timer"); }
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
