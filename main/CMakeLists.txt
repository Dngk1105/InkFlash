# Design: docs/architecture.md
include(${CMAKE_CURRENT_LIST_DIR}/../cmake/ink.cmake)
idf_component_register(SRCS "main.cpp"
                       PRIV_REQUIRES esp_app_format ink_app_flashcard ink_app_foundations ink_app_home ink_app_settings ink_bsp ink_diag
                                     ink_hal ink_record ink_settings ink_storage ink_study ink_system)
ink_cpp_component_flags(${COMPONENT_LIB})
