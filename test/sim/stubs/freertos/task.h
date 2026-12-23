/* Design: docs/design/code-structure.md */
#pragma once
#include "freertos/FreeRTOS.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef void *TaskHandle_t;
BaseType_t    xTaskCreatePinnedToCore(void (*task)(void *), const char *name, uint32_t stack, void *user_data, UBaseType_t priority,
                                      TaskHandle_t *out_task, BaseType_t core);
#ifdef __cplusplus
}
#endif
