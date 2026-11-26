/* Design: docs/design/wake-session.md */
#include "ink_system_internal.hpp"

#include "esp_log.h"
#include "ink_display.h"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>
#include <span>
#include <type_traits>

/* ---- Wake session ---- */
/* Design: docs/design/wake-session.md. ink::Session decides; this part reads the clock, runs the idle timer, writes the
 * RTC slots, draws the background frame and calls deep sleep. All of it runs on the main task, except boot. */

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

constexpr uint16_t kSystemSlotVersion = 1;    /* layout of SleepMetadata */
constexpr uint16_t kAppSlotVersion    = 1;    /* layout of the app slot: ink::SceneSnapshot, then app-level state */
constexpr uint8_t  kBatteryUnknown    = 0xFF; /* battery_percent when the board cannot measure it */

/* What the background frame shows, kept in the system RTC slot; the frame is drawn again from it after wake. */
struct SleepMetadata {
    uint8_t  app_index;       /* app open before sleep */
    uint8_t  battery_percent; /* kBatteryUnknown when not measured */
    uint16_t due_count;       /* cards due for review */
};

/* WARN: the bytes of SleepMetadata are stored in the system RTC slot; a change needs a new kSystemSlotVersion. */
static_assert(std::is_trivially_copyable_v<SleepMetadata> && sizeof(SleepMetadata) == 4);
static_assert(offsetof(SleepMetadata, battery_percent) == 1 && offsetof(SleepMetadata, due_count) == 2);

ink::Session                 s_session;
ink_platform_timer_t         s_idle_timer;
uint64_t                     s_wake_pin_mask;
ink_ui_canvas_t              s_background_canvas; /* WARN: must not move after ink_ui_canvas_init() */
std::optional<SleepMetadata> s_restored; /* metadata read after a deep sleep wake with a valid system RTC slot; read by the boot message */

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

/* Draw the background content into an already-bound canvas.
 * TODO(system): temporary screen drawn with ui; replace with the Figma view. */
void draw_background_bound(const SleepMetadata &metadata) {
    const ink_ui_rect_t bounds = ink_ui_canvas_bounds(&s_background_canvas);
    ink_ui_fill(&s_background_canvas, bounds, 0, INK_UI_PAINT_WHITE);
    const ink_ui_text_style_t style = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_CENTER, .max_lines = 0, .line_gap = 0};
    char                      text[64];
    std::snprintf(text, sizeof(text), "Đang ngủ\n\nThẻ cần ôn: %u\n\nBấm A để mở", static_cast<unsigned>(metadata.due_count));
    /* TODO(system): draw the battery level once the board can measure it (battery_percent is kBatteryUnknown on BB0). */
    const ink_ui_size_t size = ink_ui_text_measure(&s_background_canvas, text, bounds.width, &style);
    const ink_ui_rect_t area = ink_ui_rect_align(bounds, size, INK_UI_ALIGN_CENTER, INK_UI_ALIGN_CENTER);
    ink_ui_text_draw(&s_background_canvas, area, text, &style, INK_UI_PAINT_BLACK);
}

/* Draw the background frame from metadata. Same firmware, same function, same numbers -> same pixels before sleep and
 * after wake, so wake does not flash. */
void draw_background(uint8_t *frame, const SleepMetadata &metadata) {
    ink_ui_canvas_bind(&s_background_canvas, frame);
    draw_background_bound(metadata);
    ink_ui_canvas_bind(&s_background_canvas, nullptr);
}

/* Write the scene stack and the app-level state of the open app into the app RTC slot. */
void save_app_slot() {
    if (!app_is_open()) { return; }
    const auto slot = rtc_slot(INK_PLATFORM_RTC_SLOT_APP);
    if (!slot) { return; }
    const std::span<uint8_t> payload = ink::slot_payload(*slot);
    if (payload.size() < sizeof(ink::SceneSnapshot)) { return; }
    save_app_state(payload);
    if (ink::slot_seal(*slot, kAppSlotVersion, payload.size(), crc32) != ink::SessionError::Ok) { ESP_LOGE(TAG, "seal app slot"); }
}

void save_system_slot(const SleepMetadata &metadata) {
    const auto slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM);
    if (!slot) { return; }
    const std::span<uint8_t> payload = ink::slot_payload(*slot);
    if (payload.size() < sizeof(metadata)) { return; }
    std::memcpy(payload.data(), &metadata, sizeof(metadata));
    if (ink::slot_seal(*slot, kSystemSlotVersion, sizeof(metadata), crc32) != ink::SessionError::Ok) { ESP_LOGE(TAG, "seal system slot"); }
}

/* Read the system RTC slot after a deep sleep wake; std::nullopt = slot invalid, boot as cold boot. */
std::optional<SleepMetadata> read_system_slot() {
    const auto slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM);
    if (!slot) { return std::nullopt; }
    const std::span<const uint8_t> bytes{*slot};
    const std::optional<size_t>    length = ink::slot_check(bytes, kSystemSlotVersion, crc32);
    if (!length || *length != sizeof(SleepMetadata)) { return std::nullopt; }
    SleepMetadata metadata;
    std::memcpy(&metadata, ink::slot_payload(bytes).data(), sizeof(metadata));
    if (metadata.app_index >= app_count()) { return std::nullopt; }
    return metadata;
}

/* Forget the system RTC slot: the next wake is handled as a cold boot. */
void invalidate_system_slot() {
    if (const auto slot = rtc_slot(INK_PLATFORM_RTC_SLOT_SYSTEM)) { std::ranges::fill(*slot, 0); }
}

/* SAVE: every module writes its snapshot, then the background frame goes to display with BEFORE_SLEEP. Deep sleep
 * follows the POWER_OFF report of that frame. */
void save_and_draw_background() {
    ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_stop(s_idle_timer));
    cancel_after_report(); /* no second phase of a two-phase draw may cover the background frame */
    const SleepMetadata metadata = {
        .app_index       = open_app_index(),
        .battery_percent = kBatteryUnknown, /* TODO(system): measure the battery; BB0 has no measuring pin yet */
        .due_count       = 0,               /* TODO(system): count due cards through study once it exists */
    };
    save_app_slot();
    save_system_slot(metadata);
    ink::FrameLease lease(s_background_canvas);
    if (!lease) {
        ESP_LOGE(TAG, "acquire for the background frame: sleep without it, next wake is a cold boot");
        invalidate_system_slot();
        ink_platform_deep_sleep(s_wake_pin_mask);
    }
    draw_background_bound(metadata);
    const esp_err_t error = lease.submit(ink_platform_now_ms(), INK_DISPLAY_INTENT_PAGE, INK_DISPLAY_FLAG_BEFORE_SLEEP);
    if (error != ESP_OK) {
        ESP_LOGE(TAG, "submit of the background frame: %s", esp_err_to_name(error));
        invalidate_system_slot();
        ink_platform_deep_sleep(s_wake_pin_mask);
    }
    /* REVIEW(system): no time limit on the POWER_OFF report; a display task that hangs keeps the machine awake. */
}

} // namespace

/* ---- Boot ---- */

esp_err_t sleep_init(uint32_t idle_ms, uint64_t wake_pin_mask) {
    s_wake_pin_mask = wake_pin_mask;
    if (s_session.init(idle_ms) != ink::SessionError::Ok) { return ESP_ERR_INVALID_ARG; }
    return ESP_OK;
}

bool sleep_init_background(const ink_display_frame_info_t &info) {
    return ink_ui_canvas_init(&s_background_canvas, &info, INK_UI_ROTATION_0) == INK_UI_OK;
}

esp_err_t sleep_create_idle_timer(ink_platform_timer_callback_t callback) {
    return ink_platform_timer_create(callback, nullptr, "ink_idle", &s_idle_timer);
}

void sleep_boot_session() {
    /* Reset reason decides whether the RTC slots are read; only a deep sleep wake trusts them. */
    const ink::SessionEvent boot = {
        .type    = ink::SessionEventType::Boot,
        .time_ms = ink_platform_now_ms(),
        .value   = ink_platform_woke_from_deep_sleep() ? 1u : 0u,
    };
    const auto output = s_session.handle(boot);
    if (output && output->action == ink::SessionAction::Restore) {
        s_restored = read_system_slot();
        if (!s_restored) { ESP_LOGW(TAG, "system RTC slot invalid: cold boot"); }
    }
}

bool sleep_restoring() {
    return s_restored.has_value();
}

void sleep_draw_restored_background(uint8_t *frame) {
    draw_background(frame, *s_restored);
}

/* Open the app of the snapshot after wake (app slot invalid -> fresh open of that app), or Home on cold boot; then
 * start the idle timer. */
void handle_boot_message() {
    if (!s_restored) {
        open_home();
    } else {
        const auto slot = rtc_slot(INK_PLATFORM_RTC_SLOT_APP);
        if (const auto length = slot ? ink::slot_check(*slot, kAppSlotVersion, crc32) : std::nullopt;
            length && *length >= sizeof(ink::SceneSnapshot)) {
            const std::span<const uint8_t> payload = ink::slot_payload(std::span<const uint8_t>{*slot}).first(*length);
            ink::SceneSnapshot             scenes;
            std::memcpy(&scenes, payload.data(), sizeof(scenes));
            ESP_ERROR_CHECK_WITHOUT_ABORT(open_app(s_restored->app_index, &scenes, payload.subspan(sizeof(scenes))));
        } else {
            ESP_LOGW(TAG, "app RTC slot invalid: fresh open");
            ESP_ERROR_CHECK_WITHOUT_ABORT(open_app(s_restored->app_index, nullptr, {}));
        }
    }
    run_session(ink::SessionEventType::Restored, 0);
}

/* ---- Session ---- */

void run_session(ink::SessionEventType type, uint32_t value) {
    const ink::SessionEvent event  = {.type = type, .time_ms = ink_platform_now_ms(), .value = value};
    const auto              output = s_session.handle(event);
    if (!output) { return; }
    switch (output->action) {
        case ink::SessionAction::ArmTimer:
            ESP_ERROR_CHECK_WITHOUT_ABORT(ink_platform_timer_start(s_idle_timer, output->delay_ms));
            break;
        case ink::SessionAction::Save:
            ESP_LOGI(TAG, "save and sleep");
            save_and_draw_background();
            break;
        case ink::SessionAction::DeepSleep:
            ESP_LOGI(TAG, "deep sleep");
            ink_platform_deep_sleep(s_wake_pin_mask); /* [[noreturn]] */
            break;
        case ink::SessionAction::None:
        case ink::SessionAction::Restore: /* BOOT is handled in sleep_boot_session() */
        case ink::SessionAction::ColdBoot:
            break;
    }
}

bool session_active() {
    return s_session.phase() == ink::SessionPhase::Active;
}

} // namespace ink::system

/* ---- API for apps ---- */

void ink_system_keep_awake(uint32_t ms) {
    static_assert(INK_SYSTEM_KEEP_AWAKE_MAX_MS == ink::kSessionKeepAwakeMaxMs, "keep awake caps differ");
    ink::system::run_session(ink::SessionEventType::KeepAwake, ms);
}

void ink_system_sleep(void) {
    ink::system::run_session(ink::SessionEventType::Sleep, 0);
}
