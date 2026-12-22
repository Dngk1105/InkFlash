/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Template of an app: the smallest app that builds. One root scene shows a counter; NEXT adds one, SELECT clears it,
 * BACK is left to system (it returns to Home). An app exports one accessor and nothing else; system calls it through
 * ink::App and the app calls system, display and ui only (no storage, no hardware, no other app). Data shared with other
 * apps comes from ink::system::services(). Zero heap allocation.
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the app for the app list in main.cpp.
 * @return A static object; it lives for the whole program.
 */
[[nodiscard]] App &app_example() noexcept;

} // namespace ink
