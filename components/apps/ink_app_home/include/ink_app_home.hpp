/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Home: the first app of the list (apps[0]). A menu of the other apps and Sleep; above it, a slot the app in focus fills
 * with its own numbers. system opens Home at boot, on HOLD_AB_SHORT, and when BACK leaves the root scene of another app.
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the Home app for the app list in main.cpp.
 * @return A static object; it lives for the whole program.
 */
[[nodiscard]] App &app_home() noexcept;

} // namespace ink
