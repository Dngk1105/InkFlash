/* Design: docs/design/tasks.md */
#include "ink_diag.h"

#include "esp_check.h"
#include "esp_console.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "freertos/task.h"
#include <inttypes.h>
#include <stdatomic.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

static const char *TAG = "ink_diag";

/* ---- Numbers reported by the main task ---- */

#define QUEUE_NOT_USED UINT32_MAX

static _Atomic uint32_t s_queue_lowest_free = QUEUE_NOT_USED; /* main task writes, console task reads */
static size_t           s_heap_before_app;                    /* main task only */

void ink_diag_queue_received(QueueHandle_t queue) {
    /* The queue was fullest just before this receive, so count the message taken out as still inside. An ISR may have
     * refilled that place already: do not go below 0. */
    const uint32_t free_now    = uxQueueSpacesAvailable(queue);
    const uint32_t free_before = free_now > 0 ? free_now - 1 : 0;
    if (free_before < atomic_load(&s_queue_lowest_free)) { atomic_store(&s_queue_lowest_free, free_before); }
}

void ink_diag_app_starting(void) {
    s_heap_before_app = heap_caps_get_free_size(MALLOC_CAP_DEFAULT);
}

/* NOTE: the heap is shared, so memory another task took or gave back meanwhile counts too, and so does a library that
 * allocates once at first use. A leak is a loss that comes back every time the same app closes. */
void ink_diag_app_stopped(const char *app_name) {
    const ptrdiff_t change = (ptrdiff_t)heap_caps_get_free_size(MALLOC_CAP_DEFAULT) - (ptrdiff_t)s_heap_before_app;
    if (change != 0) { ESP_LOGW(TAG, "%s: free heap changed by %+td bytes between start() and stop()", app_name, change); }
}

/* ---- Print (console task) ---- */

/* NOTE: "lowest" adds up the lowest point of each heap region, which may not have happened at the same time: the real
 * lowest is this value or higher. */
static void print_heap_line(const char *name, uint32_t capabilities) {
    printf("%-8s  %8zu  %8zu  %13zu\n", name, heap_caps_get_free_size(capabilities), heap_caps_get_minimum_free_size(capabilities),
           heap_caps_get_largest_free_block(capabilities));
}

static void print_heap(void) {
    printf("heap (B)      free    lowest  largest block\n");
    print_heap_line("internal", MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT);
    print_heap_line("psram", MALLOC_CAP_SPIRAM);
}

static void print_queue(void) {
    const uint32_t lowest_free = atomic_load(&s_queue_lowest_free);
    if (lowest_free == QUEUE_NOT_USED) {
        printf("main queue: no message yet\n");
    } else {
        printf("main queue: lowest free %" PRIu32 " messages\n", lowest_free);
    }
}

#define TASKS_MAX 20

static void print_tasks(void) {
    static TaskStatus_t         tasks[TASKS_MAX]; /* static: too large for the console stack */
    configRUN_TIME_COUNTER_TYPE elapsed = 0;
    const UBaseType_t           count   = uxTaskGetSystemState(tasks, TASKS_MAX, &elapsed);
    if (count == 0 || elapsed == 0) {
        printf("tasks: more than %d, raise TASKS_MAX\n", TASKS_MAX);
        return;
    }
    /* The two cores add up to 200 %. FreeRTOS adds run time at a context switch, so a task that is running now shows a
     * little less than it used. */
    printf("task              priority  stack lowest free (B)  CPU since boot (%% of one core)\n");
    for (UBaseType_t i = 0; i < count; i++) {
        const unsigned permille = (unsigned)((uint64_t)tasks[i].ulRunTimeCounter * 1000 / elapsed);
        printf("%-16s  %8u  %21" PRIu32 "  %u.%u\n", tasks[i].pcTaskName, tasks[i].uxCurrentPriority, tasks[i].usStackHighWaterMark,
               permille / 10, permille % 10);
    }
}

/* ---- Commands ---- */

static int command_heap(int argc, char **argv) {
    (void)argc;
    (void)argv;
    print_heap();
    return 0;
}

static int command_tasks(int argc, char **argv) {
    (void)argc;
    (void)argv;
    print_tasks();
    return 0;
}

static int command_diag(int argc, char **argv) {
    (void)argc;
    (void)argv;
    print_heap();
    print_queue();
    print_tasks();
    return 0;
}

static const esp_console_cmd_t s_commands[] = {
    {.command = "diag",  .help = "Everything: heap, main queue, tasks",                   .func = command_diag },
    {.command = "heap",  .help = "Free heap now and lowest ever, internal RAM and PSRAM", .func = command_heap },
    {.command = "tasks", .help = "Lowest free stack and CPU share of each task",          .func = command_tasks},
};

/* ---- Start ---- */

esp_err_t ink_diag_start(void) {
    ESP_LOGW(TAG, "debug build: diagnostics console on, idle sleep after 24 h");
    esp_console_repl_config_t config = ESP_CONSOLE_REPL_CONFIG_DEFAULT();
    config.prompt                    = "ink>";
    config.max_history_len           = 2; /* the line being typed and the one before: a longer history would grow the heap
                                           * with each command and look like an app leak */
    esp_console_repl_t *repl = nullptr;
    /* The stdio REPL runs on the port the ESP-IDF console uses: USB Serial/JTAG in sdkconfig.defaults. */
    ESP_RETURN_ON_ERROR(esp_console_new_repl_stdio(&config, &repl), TAG, "new repl");
    for (size_t i = 0; i < sizeof(s_commands) / sizeof(s_commands[0]); i++) {
        ESP_RETURN_ON_ERROR(esp_console_cmd_register(&s_commands[i]), TAG, "register %s", s_commands[i].command);
    }
    return esp_console_start_repl(repl);
}
