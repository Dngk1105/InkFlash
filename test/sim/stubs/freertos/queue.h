/* Design: docs/design/code-structure.md */
#pragma once
#include "freertos/FreeRTOS.h"
#include <stddef.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct sim_queue *QueueHandle_t;
QueueHandle_t             xQueueCreate(UBaseType_t length, UBaseType_t item_size);
void                      vQueueDelete(QueueHandle_t queue);
BaseType_t                xQueueSend(QueueHandle_t queue, const void *item, TickType_t wait);
BaseType_t                xQueueSendFromISR(QueueHandle_t queue, const void *item, BaseType_t *woken);
BaseType_t                xQueueReceive(QueueHandle_t queue, void *item, TickType_t wait);
UBaseType_t               uxQueueMessagesWaiting(QueueHandle_t queue);
#ifdef __cplusplus
}
#endif
