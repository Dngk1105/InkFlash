# Design: docs/design/code-structure.md
include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/ink.cmake)
idf_component_register(SRCS "main.cpp"
                       PRIV_REQUIRES ink_example ink_example_shell ink_drv_example ink_app_example ink_keymap ink_periph_examples)
ink_cpp_component_flags(${COMPONENT_LIB})
