# Design: docs/design/figma-to-code.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
idf_component_register(SRCS "ink_app_foundations.cpp" "views/foundations_states.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_system
                       PRIV_REQUIRES ink_display ink_kit ink_platform ink_ui)
ink_cpp_component_flags(${COMPONENT_LIB})
