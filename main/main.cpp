/* Design: docs/architecture.md */

/* app_main only wires modules together; no logic. Logs firmware version and board at boot (hardware-variants.md).
 * Any boot error is fatal: ESP_ERROR_CHECK aborts, and no module rolls back a failed start. */
#include "esp_app_desc.h"
#include "esp_attr.h"
#include "esp_err.h"
#include "esp_log.h"
#include "ink_app_flashcard.hpp"
#include "ink_app_foundations.hpp"
#include "ink_app_home.hpp"
#include "ink_app_settings.hpp"
#include "ink_bsp.h"
#include "ink_diag.h"
#include "ink_settings.hpp"
#include "ink_storage.hpp"
#include "ink_study.hpp"
#include "ink_system.hpp"
#include "ink_system_services.hpp"
#include "sdkconfig.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <string_view>

namespace {

constexpr const char *TAG = "main";

#if CONFIG_INK_DIAG
/* Deep sleep cuts the USB port and with it the console, and typing a command is not a gesture. The sleep item of Home
 * and HOLD_AB_LONG still sleep, so sleep itself can be tested. */
constexpr uint32_t kIdleMs = 24 * 60 * 60 * 1000;
#else
constexpr uint32_t kIdleMs = 0; /* the user's setting (docs/design/wake-session.md) */
#endif

ink::LittleFsStorage  s_storage;
ink::SystemStudyClock s_clock;

#if !CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY
#error "EXT_RAM_BSS_ATTR is empty without CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY: delete sdkconfig to load sdkconfig.defaults"
#endif

/* WARN: in PSRAM: only the CPU may use it, never DMA or an ISR. The section is not loaded from flash: the constructor must
 * stay a normal one that runs at startup (after ESP-IDF zeroed PSRAM); a constexpr one would lose its values. */
EXT_RAM_BSS_ATTR ink::StudySession s_study{s_storage, s_clock};

constinit ink::SettingsStore  s_settings{s_storage};
const ink_hal_power_device_t *s_power; /* set by app_main before system starts */

/* ---- Services: what apps may ask for without knowing the modules behind it ---- */

ink::DeviceInfo device_info() noexcept {
    ink::DeviceInfo info = {
        .version              = esp_app_get_description()->version,
        .now_s                = s_clock.now_seconds(),
        .time_trusted         = s_clock.time_trusted(),
        .battery_percent      = INK_HAL_POWER_BATTERY_UNKNOWN,
        .storage_free_percent = s_storage.free_percent(),
    };
    if (s_power != nullptr && s_power->capabilities.has_battery_adc && s_power->operations->read_battery_percent != nullptr) {
        uint8_t percent = INK_HAL_POWER_BATTERY_UNKNOWN;
        if (s_power->operations->read_battery_percent(s_power->context, &percent) == ESP_OK) { info.battery_percent = percent; }
    }
    return info;
}

bool erase_study_data() noexcept {
    const bool is_erased = s_storage.erase_study_data();
    s_study.reload();
    return is_erased;
}

/* EXTEND(main): add each new service here. */
const ink::Services s_services{
    .study            = s_study,
    .settings         = s_settings,
    .device_info      = device_info,
    .erase_study_data = erase_study_data,
};

/* ---- Sleep screen ---- */

/* Copy as much of `text` as fits, up to a whole UTF-8 character, and terminate it. */
void copy_text(std::span<char> out, std::string_view text) noexcept {
    size_t length = std::min(text.size(), out.size() - 1);
    while (length > 0 && length < text.size() && (static_cast<uint8_t>(text[length]) & 0xC0) == 0x80) { length--; }
    std::memcpy(out.data(), text.data(), length);
    out[length] = '\0';
}

/* The card that was hard last time, so it is seen once more on the sleeping panel. */
void sleep_cover(ink::system::SleepCover &cover) noexcept {
    cover.tomorrow             = s_study.tomorrow_count();
    const ink::StudyCard *card = s_study.hard_card();
    if (card == nullptr) { return; }
    cover.has_card = 1;
    copy_text(cover.word, ink::card_text(card->record, ink::CardField::Term));
    copy_text(cover.ipa, ink::card_text(card->record, ink::CardField::Detail));
    copy_text(cover.meaning, ink::card_text(card->record, ink::CardField::Body));
    if (card->record.kind == ink::CardKind::Word) { copy_text(cover.example, ink::card_text(card->record, ink::CardField::Example)); }
}

/* Apps built into the firmware; apps[0] is Home, which lists the others in this order. Each app is a static object, so
 * the list is filled before app_main.
 * EXTEND(main): add each new app here (tools/new.py app prints the reminder). */
const std::array s_apps{
    &ink::app_home(),
    &ink::app_flashcard(),
    &ink::app_settings(),
#if CONFIG_INK_DIAG
    &ink::app_foundations(),
#endif
};

} // namespace

extern "C" void app_main() {
    const esp_app_desc_t *app_description = esp_app_get_description();
    ESP_ERROR_CHECK(ink_bsp_init());
    /* TODO(main): add detected chips (IMU...) to this line once bsp probes them, as hardware-variants.md requires. */
    ESP_LOGI(TAG, "fw %s board %s", app_description->version, ink_bsp_board_name());
    ESP_ERROR_CHECK(s_storage.mount());
    s_settings.load();
    s_study.reload();
    const ink_hal_button_device_t *buttons      = nullptr;
    size_t                         button_count = 0;
    ESP_ERROR_CHECK(ink_bsp_buttons(&buttons, &button_count));
    const ink_hal_display_device_t *display = nullptr;
    ESP_ERROR_CHECK(ink_bsp_display(&display));
    const ink_hal_power_device_t *power = nullptr;
    ESP_ERROR_CHECK(ink_bsp_power(&power));
    s_power                          = power;
    const ink::system::Config config = {
        .buttons       = {buttons, button_count},
        .display       = display,
        .apps          = s_apps,
        .services      = &s_services,
        .idle_ms       = kIdleMs,
        .wake_pin_mask = ink_bsp_wake_pin_mask(),
        .wake_buttons  = ink_bsp_wake_button_mask(),
        .vbus_wake_pin = ink_bsp_vbus_wake_pin(),
        .power         = power,
        .sleep_cover   = sleep_cover,
    };
    ESP_ERROR_CHECK(ink_diag_start());
    ESP_ERROR_CHECK(ink::system::start(config));
}
