# Design: docs/design/app-framework.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
idf_component_register(SRCS "ink_app_home.cpp" "views/home_main_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_system
                       PRIV_REQUIRES ink_display ink_kit ink_platform ink_settings ink_study ink_ui)
ink_cpp_component_flags(${COMPONENT_LIB})
