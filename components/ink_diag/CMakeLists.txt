# Design: docs/design/tasks.md
# No source in release: the header then holds only empty inline functions. The dependencies stay unconditional because
# ESP-IDF reads them before CONFIG_* exists; the linker drops what nothing calls.
set(ink_diag_srcs "")
if(CONFIG_INK_DIAG)
    list(APPEND ink_diag_srcs "ink_diag.c")
endif()
idf_component_register(SRCS ${ink_diag_srcs}
                       INCLUDE_DIRS "include"
                       REQUIRES freertos esp_common
                       PRIV_REQUIRES console heap log)
