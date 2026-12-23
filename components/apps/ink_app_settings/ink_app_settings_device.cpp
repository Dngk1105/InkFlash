/* Design: docs/design/app-framework.md */
#include "ink_app_settings_internal.hpp"

#include "esp_log.h"
#include "ink_kit.h"
#include "ink_study.hpp"
#include "ink_system_frame.hpp"
#include "views/settings_device_view.gen.h"
#include "views/settings_erase_view.gen.h"

#include <cstdint>
#include <ctime>

namespace ink::settings_app {
namespace {

settings_device_view_data_t s_device;
settings_erase_view_data_t  s_erase;

/* The two gestures are printed on the erase screen, so they do not follow the user's choice. */
constexpr ink_keymap_command_t kConfirm = app_command(0);

/* "23/12 21:45" in Vietnam time (UTC+7); there is no time zone setting. */
const char *clock_text(const DeviceInfo &info) noexcept {
    if (!info.time_trusted) { return "Chưa đặt"; }
    constexpr std::time_t kOffsetS = 25200; /* 7 h */
    const std::time_t     local_s  = static_cast<std::time_t>(info.now_s) + kOffsetS;
    std::tm               local{};
    gmtime_r(&local_s, &local);
    return s_text.print("%02d/%02d %02d:%02d", local.tm_mday, local.tm_mon + 1, local.tm_hour, local.tm_min);
}

unsigned card_total() noexcept {
    const StudySession &study = system::services().study;
    unsigned            total = 0;
    for (size_t i = 0; i < study.deck_count(); i++) { total += study.counts_for_deck(study.deck_at(i)->deck_id).total; }
    return total;
}

} // namespace

/* ---- Device ---- */

void DeviceScene::draw(const NoState &state) const noexcept {
    (void)state;
    s_text.clear();
    const DeviceInfo info = system::services().device_info();
    s_device              = {};
    s_device.header       = {.title = "Máy", .side = "", .tone = INK_KIT_HEADER_TONE_STRONG};
    s_device.infos[0]     = {.label = "Ngày giờ", .value = clock_text(info)};
    s_device.infos[1]     = {.label = "Pin",
                             .value =
                             info.battery_percent > 100 ? "Không đo" : s_text.print("%u%%", static_cast<unsigned>(info.battery_percent))};
    s_device.infos[2]     = {.label = "Bộ nhớ trống", .value = s_text.print("%u%%", static_cast<unsigned>(info.storage_free_percent))};
    s_device.infos[3]     = {.label = "Số thẻ", .value = s_text.print("%u", card_total())};
    s_device.infos[4]     = {.label = "Phiên bản", .value = info.version};
    s_device.infos_count  = 5;
    s_device.erase        = {.label = "Xoá dữ liệu", .value = "", .state = INK_KIT_LIST_ROW_STATE_FOCUS, .steps = {}};
    draw_screen(TAG, INK_DISPLAY_INTENT_PAGE,
                [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { settings_device_view_draw(canvas, rect, &s_device); });
}

bool DeviceScene::command(NoState &state, ink_keymap_command_t command) noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_SELECT) { ESP_ERROR_CHECK_WITHOUT_ABORT(system::push_scene(SCENE_ERASE)); }
    return command != INK_KEYMAP_COMMAND_BACK;
}

const char *DeviceScene::label(const NoState &state, ink_keymap_command_t command) const noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_SELECT) { return "Xoá dữ liệu"; }
    return command == INK_KEYMAP_COMMAND_BACK ? nullptr : "";
}

/* ---- Erase ---- */

constinit const ink_keymap_table_t kEraseTable = {
    .count = 2,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD_SHORT},
             .command = INK_KEYMAP_COMMAND_BACK},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = kConfirm},
                  },
};

void EraseScene::draw(const NoState &state) const noexcept {
    (void)state;
    s_erase         = {};
    s_erase.header  = {.title = "Máy", .side = "", .tone = INK_KIT_HEADER_TONE_STRONG};
    s_erase.cancel  = {.label = "Quay lại", .gesture = INK_KIT_GESTURE_HOLD_SHORT_A};
    s_erase.confirm = {.label = "Giữ 2 s để xoá hết", .gesture = INK_KIT_GESTURE_HOLD_B};
    draw_screen(TAG, INK_DISPLAY_INTENT_PAGE,
                [](ink_ui_canvas_t *canvas, ink_ui_rect_t rect) { settings_erase_view_draw(canvas, rect, &s_erase); });
}

bool EraseScene::command(NoState &state, ink_keymap_command_t command) noexcept {
    (void)state;
    if (command == kConfirm) {
        const bool is_erased = system::services().erase_study_data();
        ESP_LOGI(TAG, "study data erased: %d", is_erased);
        ESP_ERROR_CHECK_WITHOUT_ABORT(system::open_app(0));
    }
    return command != INK_KEYMAP_COMMAND_BACK;
}

const char *EraseScene::label(const NoState &state, ink_keymap_command_t command) const noexcept {
    (void)state;
    if (command == INK_KEYMAP_COMMAND_BACK) { return nullptr; }
    return command == kConfirm ? "Xoá hết" : "";
}

} // namespace ink::settings_app
