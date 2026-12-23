# Design: docs/design/figma-to-code.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
ink_core_component(SRCS "ink_kit.gen.c" "ink_kit_list_view.gen.c" "ink_kit_message_view.gen.c" "ink_kit_native.cpp" REQUIRES ink_gesture ink_ui)
