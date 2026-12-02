/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Home: the first app of the list (apps[0]). A room has one mascot per app (the sleep mascot puts the device to
 * sleep), then come the apps without a mascot; a help popup lists the gestures. system opens Home at boot, on
 * HOLD_AB_SHORT, and when BACK leaves the root scene of another app. The screens come from the Figma page 04 Home;
 * portrait only.
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the Home app for the app list in main.cpp.
 * @return A static object; it lives for the whole program.
 */
[[nodiscard]] App &app_home() noexcept;

} // namespace ink
