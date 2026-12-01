# Design: docs/design/display/display.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
ink_core_component(SRCS "ink_display_profile.cpp" REQUIRES ink_display_policy)
