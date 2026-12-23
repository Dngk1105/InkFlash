# Design: docs/design/app-framework.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
ink_core_component(SRCS "ink_settings.cpp" REQUIRES ink_keymap ink_record)
