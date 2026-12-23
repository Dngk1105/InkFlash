/* Design: docs/design/code-structure.md */
#pragma once

typedef struct {
    char version[32];
} esp_app_desc_t;

static inline const esp_app_desc_t *esp_app_get_description(void) {
    static const esp_app_desc_t s_description = {"0.3.0"};
    return &s_description;
}
