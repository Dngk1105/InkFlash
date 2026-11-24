# Thiết kế: docs/design/tasks.md
idf_component_register(SRCS "ink_system.c" "ink_system_bar.c" "views/system_bar_portrait_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_hal ink_display ink_keymap ink_ui
                       PRIV_REQUIRES freertos ink_bar ink_input ink_platform ink_scene ink_session)
