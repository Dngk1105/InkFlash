/* Design: docs/design/figma-to-code.md */
#pragma once

/*
 * Debug app: flips through every state of the ink_kit views on the real panel, to look for ghosting and for pixels that
 * differ from the golden images. Built into the firmware only with CONFIG_INK_DIAG.
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the app for the app list in main.cpp.
 * @return A static object; it lives for the whole program.
 */
[[nodiscard]] App &app_foundations() noexcept;

} // namespace ink
