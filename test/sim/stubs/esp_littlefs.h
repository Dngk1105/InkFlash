/* Design: docs/design/code-structure.md */
#pragma once
#include "esp_err.h"
#include <stddef.h>

typedef struct {
    const char *base_path;
    const char *partition_label;
    bool        format_if_mount_failed, read_only, dont_mount, grow_on_mount;
} esp_vfs_littlefs_conf_t;

static inline esp_err_t esp_vfs_littlefs_register(const esp_vfs_littlefs_conf_t *conf) {
    (void)conf;
    return ESP_OK;
}

static inline esp_err_t esp_vfs_littlefs_unregister(const char *label) {
    (void)label;
    return ESP_OK;
}

static inline esp_err_t esp_littlefs_info(const char *label, size_t *total, size_t *used) {
    (void)label;
    *total = 6000000;
    *used  = 3720000;
    return ESP_OK;
}
