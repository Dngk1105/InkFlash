/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Settings app: device options, the gestures of the shared commands, information about the device, and erasing the study
 * data. A value is stored and used as soon as the user confirms it.
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the Settings app for the app list in main.cpp.
 * @return A static object; it lives for the whole program.
 */
[[nodiscard]] App &app_settings() noexcept;

} // namespace ink
