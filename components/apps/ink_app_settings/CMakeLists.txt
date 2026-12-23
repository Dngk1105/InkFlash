# Design: docs/design/app-framework.md
include(${CMAKE_CURRENT_LIST_DIR}/../../../cmake/ink.cmake)
idf_component_register(SRCS "ink_app_settings.cpp" "ink_app_settings_device.cpp"
                            "views/settings_connect_view.gen.c" "views/settings_device_view.gen.c"
                            "views/settings_erase_view.gen.c" "views/settings_gestures_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_system
                       PRIV_REQUIRES ink_display ink_keymap ink_kit ink_platform ink_settings ink_study ink_ui)
ink_cpp_component_flags(${COMPONENT_LIB})
