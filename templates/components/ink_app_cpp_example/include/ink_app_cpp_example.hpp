/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Template of a minimal C++23 app: exports one C descriptor ink_app_cpp_example for ink_system.
 * Uses zero heap allocation; wraps C headers without __cplusplus guards in extern "C".
 */
extern "C" {
#include "ink_system_app.h"
}

extern "C" const ink_system_app_t ink_app_cpp_example;
