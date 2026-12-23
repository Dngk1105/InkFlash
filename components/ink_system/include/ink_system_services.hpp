/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Services: data that more than one app uses. main.cpp builds each one once and gives them to system at boot; apps get
 * them from ink::system::services(). They live for the whole program, so opening another app or a scene change never
 * loses them. Main task only.
 */
#include <cstdint>

namespace ink {

class SettingsStore;
class StudySession; /* only the name: system hands services on without depending on their modules */

/** What the machine is and how it is doing, read when asked for. */
struct DeviceInfo {
    const char *version;              /**< firmware version; lives as long as the program */
    uint32_t    now_s;                /**< Unix seconds */
    bool        time_trusted;         /**< false until something set the real time */
    uint8_t     battery_percent;      /**< above 100 = the board cannot measure it */
    uint8_t     storage_free_percent; /**< free flash for decks */
};

/** EXTEND(services): add a field when a second app needs the same data; data of one app stays in that app. */
struct Services {
    StudySession  &study;    /**< decks, due cards, ratings (ink_study.hpp) */
    SettingsStore &settings; /**< what the user chose (ink_settings.hpp); system reads it too */
    DeviceInfo (*device_info)() noexcept;
    bool (*erase_study_data)() noexcept; /**< delete all decks and reviews and reload `study`; false = storage error */
};

} // namespace ink
