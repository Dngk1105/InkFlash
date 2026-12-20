/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Flashcard study app: deck selector, card front, and card back with FSRS-5
 * ratings. Uses static storage and zero heap allocation; storage and clock are
 * bound once from app_main() before system::start().
 */
#include "ink_study.hpp"
#include "ink_system_app.hpp"

#include <cstdint>

namespace ink {

/**
 * @brief Get the Flashcard app for the app list in main.cpp.
 * @par Called from
 * app_main when building the static app list.
 * @return Reference to the static app instance; valid for the whole program.
 */
[[nodiscard]] App &app_flashcard() noexcept;

/**
 * @brief Construct the static StudySession bound to platform storage and clock, then reload data.
 * @par Called from
 * app_main once after storage is mounted and before system::start().
 * @param storage Mounted StudyStorage backend whose lifetime must exceed the program.
 * @param clock StudyClock source whose lifetime must exceed the program.
 */
void app_flashcard_bind(StudyStorage &storage, const StudyClock &clock) noexcept;

/**
 * @brief Return the total number of due cards across all active decks.
 * @par Called from
 * Home status display and system sleep metadata callback on the main task.
 * @return Cached due card count, or 0 if app_flashcard_bind() has not been called yet.
 */
[[nodiscard]] uint16_t app_flashcard_due_count() noexcept;

} // namespace ink
