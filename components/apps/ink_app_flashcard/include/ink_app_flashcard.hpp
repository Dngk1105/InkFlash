/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Flashcard study app: deck selector, card front, and card back with FSRS-5
 * ratings. Uses static storage and zero heap allocation; the cards come from the
 * study service (ink::system::services()).
 */
#include "ink_system_app.hpp"

namespace ink {

/**
 * @brief Get the Flashcard app for the app list in main.cpp.
 * @par Called from
 * app_main when building the static app list.
 * @return Reference to the static app instance; valid for the whole program.
 */
[[nodiscard]] App &app_flashcard() noexcept;

} // namespace ink
