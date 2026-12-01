# Thiết kế: docs/design/display/display.md
idf_component_register(SRCS "ink_display.c" "ink_display_task.c" "ink_display_options.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_hal ink_display_policy ink_display_profile
                       PRIV_REQUIRES ink_frame_slots ink_platform freertos esp_timer heap)
