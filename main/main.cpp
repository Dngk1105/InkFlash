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
#include "ink_bsp.h"
#include "ink_diag.h"
#include "ink_storage.hpp"
#include "ink_study.hpp"
#include "ink_system.hpp"
#include "ink_system_services.hpp"
#include "sdkconfig.h"

#include <array>
#include <cstddef>

namespace {

constexpr const char *TAG = "main";

#if CONFIG_INK_DIAG
/* Deep sleep cuts the USB port and with it the console, and typing a command is not a gesture. The sleep item of Home
 * and HOLD_AB_LONG still sleep, so sleep itself can be tested. */
constexpr uint32_t kIdleMs = 24 * 60 * 60 * 1000;
#else
constexpr uint32_t kIdleMs = 60000; /* no gesture for 60 s -> deep sleep (docs/design/wake-session.md) */
#endif

ink::LittleFsStorage  s_storage;
ink::SystemStudyClock s_clock;

#if !CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY
#error "EXT_RAM_BSS_ATTR is empty without CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY: delete sdkconfig to load sdkconfig.defaults"
#endif

/* WARN: in PSRAM: only the CPU may use it, never DMA or an ISR. The section is not loaded from flash: the constructor must
 * stay a normal one that runs at startup (after ESP-IDF zeroed PSRAM); a constexpr one would lose its values. */
EXT_RAM_BSS_ATTR ink::StudySession s_study{s_storage, s_clock};

/* EXTEND(main): add each new service here. */
const ink::Services s_services{.study = s_study};

uint16_t due_count() noexcept {
    return s_study.total_due_count();
}

/* Apps built into the firmware; apps[0] is Home. Each app is a static object, so the list is filled before app_main.
 * EXTEND(main): add each new app here (tools/new.py app prints the reminder). */
const std::array<ink::App *const, 3> s_apps{&ink::app_home(), &ink::app_flashcard(), &ink::app_foundations()};

} // namespace

extern "C" void app_main() {
    const esp_app_desc_t *app_description = esp_app_get_description();
    ESP_ERROR_CHECK(ink_bsp_init());
    /* TODO(main): add detected chips (IMU...) to this line once bsp probes them, as hardware-variants.md requires. */
    ESP_LOGI(TAG, "fw %s board %s", app_description->version, ink_bsp_board_name());
    ESP_ERROR_CHECK(s_storage.mount());
    s_study.reload();
    const ink_hal_button_device_t *buttons      = nullptr;
    size_t                         button_count = 0;
    ESP_ERROR_CHECK(ink_bsp_buttons(&buttons, &button_count));
    const ink_hal_display_device_t *display = nullptr;
    ESP_ERROR_CHECK(ink_bsp_display(&display));
    const ink_hal_power_device_t *power = nullptr;
    ESP_ERROR_CHECK(ink_bsp_power(&power));
    const ink::system::Config config = {
        .buttons       = {buttons, button_count},
        .display       = display,
        .apps          = s_apps,
        .services      = &s_services,
        .idle_ms       = kIdleMs,
        .wake_pin_mask = ink_bsp_wake_pin_mask(),
        .vbus_wake_pin = ink_bsp_vbus_wake_pin(),
        .power         = power,
        .due_count     = due_count,
    };
    ESP_ERROR_CHECK(ink_diag_start());
    ESP_ERROR_CHECK(ink::system::start(config));
}
