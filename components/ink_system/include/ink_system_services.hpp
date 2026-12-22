/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Services: data that more than one app uses. main.cpp builds each one once and gives them to system at boot; apps get
 * them from ink::system::services(). They live for the whole program, so opening another app or a scene change never
 * loses them. Main task only.
 */
namespace ink {

class StudySession; /* only the name: system hands services on without depending on their modules */

/** EXTEND(services): add a field when a second app needs the same data; data of one app stays in that app. */
struct Services {
    StudySession &study; /**< decks, due cards, ratings (ink_study.hpp) */
};

} // namespace ink
