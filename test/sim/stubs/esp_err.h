/* Design: docs/design/code-structure.md */
#pragma once
#include <stdio.h>
#include <stdlib.h>
typedef int esp_err_t;
#define ESP_OK                0
#define ESP_FAIL              -1
#define ESP_ERR_NO_MEM        0x101
#define ESP_ERR_INVALID_ARG   0x102
#define ESP_ERR_INVALID_STATE 0x103
#define ESP_ERR_INVALID_SIZE  0x104
#define ESP_ERR_NOT_FOUND     0x105
#define ESP_ERR_NOT_SUPPORTED 0x106
#define ESP_ERR_TIMEOUT       0x107

static inline const char *esp_err_to_name(esp_err_t error) {
    static char s_name[16];
    snprintf(s_name, sizeof(s_name), "0x%x", (unsigned)error);
    return s_name;
}

/* A failed check ends the simulator, also where the firmware only logs: every such log is a bug here. */
#define ESP_ERROR_CHECK(expression)                                                                                    \
    do {                                                                                                               \
        const esp_err_t sim_error = (expression);                                                                      \
        if (sim_error != ESP_OK) {                                                                                     \
            fprintf(stderr, "ESP_ERROR_CHECK %s:%d: 0x%x %s\n", __FILE__, __LINE__, (unsigned)sim_error, #expression); \
            fflush(NULL);                                                                                              \
            _Exit(3);                                                                                                  \
        }                                                                                                              \
    } while (0)
#define ESP_ERROR_CHECK_WITHOUT_ABORT(expression) ESP_ERROR_CHECK(expression)
