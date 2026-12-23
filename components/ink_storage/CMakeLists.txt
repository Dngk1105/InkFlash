# Design: docs/design/data-and-sync.md
include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/ink.cmake)
idf_component_register(SRCS "ink_storage.cpp"
                       INCLUDE_DIRS "include"
                       REQUIRES ink_record ink_settings ink_study
                       PRIV_REQUIRES joltwallet__littlefs esp_partition)
ink_cpp_component_flags(${COMPONENT_LIB})
