# Design: docs/design/app-framework.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
ink_core_component(SRCS "ink_bar.cpp" REQUIRES ink_gesture ink_kit)
