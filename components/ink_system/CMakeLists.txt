# Thiết kế: docs/design/tasks.md
include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/ink.cmake)
idf_component_register(SRCS "ink_system.cpp" "ink_system_apps.cpp" "ink_system_bar.cpp" "ink_system_help.cpp" "ink_system_sleep.cpp"
                            "views/system_help_view.gen.c" "views/system_sleep_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_hal ink_display ink_keymap ink_kit ink_scene ink_ui
                       PRIV_REQUIRES freertos ink_bar ink_diag ink_input ink_platform ink_session ink_settings)
ink_cpp_component_flags(${COMPONENT_LIB})
