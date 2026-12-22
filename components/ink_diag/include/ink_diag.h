/* Design: docs/design/tasks.md */
#pragma once

/*
 * Debug build only (CONFIG_INK_DIAG): console commands that print stack, heap, main queue and CPU numbers, and a heap
 * leak check around each app. The console task only reads; the main task reports its numbers through the functions
 * below. In release they are empty inline functions, so callers need no #if.
 */
#include "esp_err.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "sdkconfig.h"

#ifdef __cplusplus
extern "C" {
#endif

#if CONFIG_INK_DIAG

/**
 * @brief Start the console task (commands diag, heap, tasks).
 * @par Called from
 * app_main, before ink::system::start(): the console allocates its buffers here, outside any leak check.
 * @retval ESP_ERR_NO_MEM out of memory.
 * @retval ESP_FAIL the console task could not be created.
 */
esp_err_t ink_diag_start(void);

/**
 * @brief Update the lowest free space of the main queue.
 * @par Called from
 * Main task, right after each successful receive.
 * @param queue The handle, not a count: release then never asks FreeRTOS for the count.
 */
void ink_diag_queue_received(QueueHandle_t queue);

/**
 * @brief Remember the free heap before an app starts.
 * @par Called from
 * Main task, right before App::start().
 */
void ink_diag_app_starting(void);

/**
 * @brief Log a warning if the free heap differs from the one ink_diag_app_starting() saw.
 * @par Called from
 * Main task, right after App::stop().
 */
void ink_diag_app_stopped(const char *app_name);

#else

static inline esp_err_t ink_diag_start(void) {
    return ESP_OK;
}

static inline void ink_diag_queue_received(QueueHandle_t queue) {
    (void)queue;
}

static inline void ink_diag_app_starting(void) {
}

static inline void ink_diag_app_stopped(const char *app_name) {
    (void)app_name;
}

#endif

#ifdef __cplusplus
}
#endif
