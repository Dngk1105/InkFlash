# Design: docs/design/app-framework.md
idf_component_register(SRCS "ink_app_home.cpp" "views/home_main_portrait_view.gen.c"
                            "views/home_help_portrait_view.gen.c"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_system
                       PRIV_REQUIRES ink_app_flashcard ink_display ink_platform ink_ui)
ink_cpp_component_flags(${COMPONENT_LIB})
