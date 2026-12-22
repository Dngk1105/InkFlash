/* Design: docs/design/tasks.md, docs/design/wake-session.md */
#include "ink_system.hpp"

#include "esp_attr.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "ink_diag.h"
#include "ink_display.h"
#include "ink_input.h"
#include "ink_platform.h"
#include "ink_system_internal.hpp"

#include <atomic>
#include <cstdint>
#include <cstdlib>
#include <span>
#include <type_traits>

namespace ink::system {
namespace {

constexpr const char *TAG = "ink_system";

/* ---- Messages to the main task ---- */
/* ISRs and timers of every module only build messages; all work happens on the main task. */

enum class MessageSource : uint8_t {
    Input = 0,
    Display, /* report of the display task: a frame was drawn, a cleanup ran... */
    Boot,    /* boot finished: open the first app on the main task (apps draw only from the main task) */
    Idle,    /* the idle timer of the wake session fired */
    Bar,     /* the revert timer of the bar fired */
    /* EXTEND(system): one source per module that posts messages (storage...). */
};

struct Message {
    MessageSource source;

    union {
        ink_input_message_t  input;
        ink_display_report_t display; /* copy: the report of the display task is valid only during its callback */
    };
};

/* The queue copies messages byte by byte. */
static_assert(std::is_trivially_copyable_v<Message>);

/* ---- Main queue ---- */

constexpr UBaseType_t kQueueLength = 32; /* REVIEW(system): sized for one bounce on both buttons; not measured */

QueueHandle_t         s_queue;
std::atomic<unsigned> s_dropped_count{0}; /* messages dropped on a full queue; ISR/helper tasks add, main reads */

/* NOTE: CONFIG_STDATOMIC_S32C1I_SPIRAM_WORKAROUND passes -mdisable-hardware-atomics (is_always_lock_free == false),
 * but s_dropped_count is in internal DRAM and esp_libc places stdatomic/stdatomic_s32c1i in IRAM (noflash). */

/* Called from helper tasks (timer, display task); never waits. */
void post_message(const Message &message) {
    if (xQueueSend(s_queue, &message, 0) != pdTRUE) { s_dropped_count.fetch_add(1); }
}

/* Message of a source that carries nothing but itself. */
void post_message_without_payload(MessageSource source) {
    Message message{};
    message.source = source;
    post_message(message);
}

/* WARN: runs in an ISR, in IRAM: it and everything it calls must not be in flash. */
__attribute__((always_inline)) inline void IRAM_ATTR post_message_from_isr(const Message &message) {
    BaseType_t higher_priority_task_woken = pdFALSE;
    if (xQueueSendFromISR(s_queue, &message, &higher_priority_task_woken) != pdTRUE) { s_dropped_count.fetch_add(1); }
    portYIELD_FROM_ISR(higher_priority_task_woken);
}

/* ---- Post functions given to each module ---- */

void post_input(const ink_input_message_t *input) {
    post_message({.source = MessageSource::Input, .input = *input});
}

/* WARN: runs in an ISR, in IRAM: build the message here, not through a function in flash. */
void IRAM_ATTR post_input_from_isr(const ink_input_message_t *input) {
    const Message message = {.source = MessageSource::Input, .input = *input};
    post_message_from_isr(message);
}

/* Runs on the display task right after each piece of work; copies the report into a message and does not wait. */
void post_display_report(const ink_display_report_t *report, void *user_data) {
    (void)user_data;
    post_message({.source = MessageSource::Display, .display = *report});
}

/* Timer callbacks: the bar and the idle timer know nothing of the queue. */

void post_bar(void *user_data) {
    (void)user_data;
    post_message_without_payload(MessageSource::Bar);
}

void post_idle(void *user_data) {
    (void)user_data;
    post_message_without_payload(MessageSource::Idle);
}

/* ---- Main task ---- */

/* WARN: stack must stay in internal RAM (xTaskCreatePinnedToCore default); deep sleep is called from this task.
 * REVIEW(system): raised from 4096 for the ui test screens (text layout on the stack); not measured. */
constexpr uint32_t    kTaskStackBytes = 8192;
constexpr UBaseType_t kTaskPriority   = 5;

void task_main(void *user_data) {
    (void)user_data;
    s_system.run();
}

/* ---- Boot ---- */

esp_err_t create_queue_task() {
    s_queue = xQueueCreate(kQueueLength, sizeof(Message));
    if (s_queue == nullptr) { return ESP_ERR_NO_MEM; }
    if (xTaskCreatePinnedToCore(task_main, "ink_main", kTaskStackBytes, nullptr, kTaskPriority, nullptr, tskNO_AFFINITY) != pdPASS) {
        vQueueDelete(s_queue);
        s_queue = nullptr;
        return ESP_ERR_NO_MEM;
    }
    return ESP_OK;
}

} // namespace

constinit System s_system;

esp_err_t System::start(const Config &config) noexcept {
    if (config.display == nullptr || !AppHost::list_is_valid(config.apps)) { return ESP_ERR_INVALID_ARG; }
    if (config.idle_ms == 0 || config.wake_pin_mask == 0) { return ESP_ERR_INVALID_ARG; }
    if (s_queue != nullptr) { return ESP_ERR_INVALID_STATE; }

    apps_.init(config.apps);
    if (sleep_.init(config.idle_ms, config.wake_pin_mask, config.vbus_wake_pin) != ESP_OK) { return ESP_ERR_INVALID_ARG; }
    bar_.set_power(config.power);
    sleep_.set_power(config.power);
    sleep_.set_due_count(config.due_count);
    const ink_display_frame_info_t frame_info = {
        .width  = config.display->capabilities.width,
        .height = config.display->capabilities.height,
        .format = config.display->capabilities.pixel_format,
    };
    if (!sleep_.init_background(frame_info) || !bar_.init(frame_info)) { return ESP_ERR_NOT_SUPPORTED; }

    esp_err_t error = sleep_.create_idle_timer(post_idle);
    if (error != ESP_OK) { return error; }
    error = bar_.create_timer(post_bar);
    if (error != ESP_OK) { return error; }

    /* NOTE: runs before create_queue_task() so a button edge cannot race session_.handle(Activity) on the main task
     * against Boot on app_main. */
    sleep_.boot_session();

    /* NOTE: a failure after create_queue_task() leaves the queue and task alive; no retry, because a boot error is
     * fatal (app_main aborts through ESP_ERROR_CHECK). */
    error = create_queue_task();
    if (error != ESP_OK) { return error; }
    error = ink_input_start(config.buttons.data(), config.buttons.size(), post_input, post_input_from_isr);
    if (error != ESP_OK) { return error; }

    uint8_t *background = nullptr; /* rebuilt background frame; display copies it at start */
    if (sleep_.restoring()) {
        /* REVIEW(system): text layout runs on the app_main stack here (6144 B); not measured. */
        background = static_cast<uint8_t *>(malloc((static_cast<size_t>(frame_info.width) + 7) / 8 * frame_info.height));
        if (background != nullptr) {
            sleep_.draw_restored_background(background);
        } else {
            ESP_LOGE(TAG, "no memory for the background frame: first draw is cleanup strong");
        }
    }
    ESP_LOGI(TAG, "boot: %s", sleep_.restoring() ? "deep sleep wake" : "cold boot");
    const ink_display_config_t display_config = {
        .device     = config.display,
        .background = background,
        .options    = config.display_options,
        .on_report  = post_display_report,
        .user_data  = nullptr,
    };
    error = ink_display_start(&display_config);
    free(background);
    if (error != ESP_OK) { return error; }

    post_message_without_payload(MessageSource::Boot);
    return ESP_OK;
}

void System::run() noexcept {
    Message              message;
    ink_gesture_output_t gestures;
    bool                 messages_dropped = false; /* messages dropped, input not told yet */
    for (;;) {
        if (xQueueReceive(s_queue, &message, portMAX_DELAY) != pdTRUE) { continue; }
        ink_diag_queue_received(s_queue);
        const unsigned dropped_count = s_dropped_count.exchange(0);
        if (dropped_count) {
            ESP_LOGW(TAG, "main queue full: dropped %u messages", dropped_count);
            messages_dropped = true;
        }
        switch (message.source) {
            case MessageSource::Input:
                /* Every press and release restarts the idle wait: a hold in progress is not a gesture yet, and the
                 * idle timer must not fire under a held button. */
                if (message.input.type == INK_INPUT_MESSAGE_BUTTON_EDGE) { sleep_.run_session(ink::SessionEventType::Activity, 0); }
                ink_input_handle(&message.input, &gestures);
                apps_.handle_gestures(gestures);
                break;
            case MessageSource::Display:
                apps_.handle_display_report(message.display);
                break;
            case MessageSource::Boot:
                sleep_.handle_boot_message();
                break;
            case MessageSource::Idle:
                sleep_.run_session(ink::SessionEventType::Timer, 0);
                break;
            case MessageSource::Bar:
                bar_.tick(ink_platform_now_ms());
                break;
        }
        if (uxQueueMessagesWaiting(s_queue) == 0) {
            ink_input_on_queue_empty(messages_dropped, &gestures);
            apps_.handle_gestures(gestures);
            messages_dropped = false;
        }
        bar_.update();
    }
}

} // namespace ink::system

esp_err_t ink::system::start(const Config &config) noexcept {
    return s_system.start(config);
}
