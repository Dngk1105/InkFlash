/* Design: docs/design/code-structure.md */

/*
 * The firmware on the PC: main.cpp, ink_system, ink_input, ink_storage and the apps as they are, over a simulated clock, two
 * buttons, a panel that is only a frame, and files in a folder. One run is one boot; deep sleep ends the program and keeps
 * RTC memory in the folder, so the next run with the same folder is the wake.
 *
 *     sim <state folder> <command>...
 *         press a|b|ab      hold a|b|ab <ms>    double a|b    mod a b (hold a, press b)
 *         down a|b          up a|b              wait <ms>     shot <name> (writes <name>.k1: the panel, 1 bit per pixel)
 *
 * Every frame prints one line: F <time ms> <intent> <flags> <pixels turned black> <pixels turned white>. A pending frame
 * replaced by a newer one prints DROP <time ms> <intent>.
 */
#include "esp_err.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "ink_bsp.h"
#include "ink_display.h"
#include "ink_platform.h"
#include "ink_record.hpp"
#include "sim.h"
#include "sim_files.h"
#undef fopen
#undef remove
#undef rename
#undef time

#include <algorithm>
#include <array>
#include <bit>
#include <condition_variable>
#include <cstdarg>
#include <cstring>
#include <deque>
#include <fstream>
#include <map>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

extern "C" void app_main();

namespace {

constexpr int64_t  kStartUnixS = 1798037100; /* 2026-12-23 21:45 in Vietnam */
constexpr uint32_t kPressMs    = 80;
constexpr size_t   kFrameBytes = 240 / 8 * 416;

std::string g_folder;
uint32_t    g_now_ms = 0;
int64_t     g_unix_offset_s;
bool        g_is_wake = false;

/* ---- State kept between runs: RTC memory and the wall clock ---- */

struct Persistent {
    alignas(4) std::array<uint8_t, 32 + 256 + 512> rtc;
    int64_t unix_s;
};

Persistent g_persistent{};

std::string state_path() {
    return g_folder + "/rtc.bin";
}

void load_state() {
    std::ifstream file(state_path(), std::ios::binary);
    g_is_wake       = static_cast<bool>(file.read(reinterpret_cast<char *>(&g_persistent), sizeof(g_persistent)));
    g_unix_offset_s = g_is_wake ? g_persistent.unix_s : kStartUnixS;
}

void save_state() {
    g_persistent.unix_s = sim_unix_time();
    std::ofstream(state_path(), std::ios::binary).write(reinterpret_cast<const char *>(&g_persistent), sizeof(g_persistent));
}

[[noreturn]] void end_run(int code) {
    std::fflush(nullptr);
    std::_Exit(code);
}

/* ---- Main task: runs in its own thread, but only while the script thread waits for it ---- */

std::mutex              g_mutex;
std::condition_variable g_changed;
bool                    g_is_waiting = false; /* the main task has handled every message */

/* ---- Timers and the display, both driven by the clock ---- */

struct Timer {
    ink_platform_timer_callback_t callback;
    void                         *user_data;
    bool                          is_set;
    uint32_t                      due_ms;
};

std::deque<Timer> g_timers;

struct Panel {
    ink_display_config_t             config{};
    std::array<uint8_t, kFrameBytes> shown{};     /* what the panel shows */
    std::array<uint8_t, kFrameBytes> submitted{}; /* latest image */
    std::array<uint8_t, kFrameBytes> drawing{};   /* frame the app holds */
    bool                             is_acquired = false;
    bool                             is_pending  = false; /* submitted, not taken yet */
    bool                             is_busy     = false;
    uint32_t                         done_ms     = 0;
    uint8_t                          flags       = 0;
    uint8_t                          busy_flags  = 0;
};

Panel g_panel;

/* Rough times of the real presets, so frames overlap as they do on the panel. */
uint32_t draw_ms(ink_display_intent_t intent, uint8_t flags) {
    if (flags & INK_DISPLAY_FLAG_BEFORE_SLEEP) { return 2760; }
    if (flags & INK_DISPLAY_FLAG_REDRAW_WINDOW || intent == INK_DISPLAY_INTENT_PAGE) { return 640; }
    return intent == INK_DISPLAY_INTENT_TEXT ? 340 : 240;
}

ink_display_intent_t g_intent;

constexpr const char *kIntentNames[] = {"AUTO", "TEXT", "UI", "PAGE"};

void start_drawing() {
    int added = 0, erased = 0;
    for (size_t i = 0; i < kFrameBytes; i++) {
        added += std::popcount(static_cast<uint8_t>(g_panel.shown[i] & ~g_panel.submitted[i]));
        erased += std::popcount(static_cast<uint8_t>(~g_panel.shown[i] & g_panel.submitted[i]));
    }
    std::printf("F %u %s %u %d %d\n", g_now_ms, kIntentNames[g_intent], g_panel.flags, added, erased);
    g_panel.shown      = g_panel.submitted;
    g_panel.is_pending = false;
    g_panel.is_busy    = true;
    g_panel.busy_flags = g_panel.flags;
    g_panel.done_ms    = g_now_ms + draw_ms(g_intent, g_panel.flags);
}

void finish_drawing() {
    g_panel.is_busy = false;
    ink_display_report_t report{};
    report.is_frame = true;
    g_panel.config.on_report(&report, g_panel.config.user_data);
    if (g_panel.busy_flags & INK_DISPLAY_FLAG_BEFORE_SLEEP) {
        report.is_frame = false;
        report.action   = INK_DISPLAY_ACTION_POWER_OFF;
        g_panel.config.on_report(&report, g_panel.config.user_data);
    }
    if (g_panel.is_pending) { start_drawing(); }
}

/* Let the main task handle what is queued. */
void settle() {
    std::unique_lock lock(g_mutex);
    g_changed.notify_all();
    if (!g_changed.wait_for(lock, std::chrono::seconds(20), [] { return g_is_waiting; })) {
        std::fprintf(stderr, "main task does not come back\n");
        end_run(4);
    }
}

void advance(uint32_t ms) {
    const uint32_t end_ms = g_now_ms + ms;
    for (;;) {
        settle();
        uint32_t next_ms = end_ms;
        for (const Timer &timer : g_timers) {
            if (timer.is_set) { next_ms = std::min(next_ms, timer.due_ms); }
        }
        if (g_panel.is_busy) { next_ms = std::min(next_ms, g_panel.done_ms); }
        g_now_ms   = std::max(g_now_ms, next_ms);
        bool fired = false;
        if (g_panel.is_busy && g_panel.done_ms <= g_now_ms) {
            finish_drawing();
            fired = true;
        }
        for (Timer &timer : g_timers) {
            if (!timer.is_set || timer.due_ms > g_now_ms) { continue; }
            timer.is_set = false;
            timer.callback(timer.user_data);
            fired = true;
        }
        if (!fired && g_now_ms == end_ms) { return; }
    }
}

/* ---- Buttons ---- */

struct Button {
    ink_hal_button_callback_t callback;
    void                     *user_data;
    bool                      is_down;
};

std::array<Button, 2> g_buttons{};

esp_err_t button_read(void *context, bool *out_pressed) {
    *out_pressed = static_cast<Button *>(context)->is_down;
    return ESP_OK;
}

esp_err_t button_set_callback(void *context, ink_hal_button_callback_t callback, void *user_data) {
    static_cast<Button *>(context)->callback  = callback;
    static_cast<Button *>(context)->user_data = user_data;
    return ESP_OK;
}

void set_button(size_t index, bool is_down) {
    settle();
    g_buttons[index].is_down = is_down;
    g_buttons[index].callback(g_buttons[index].user_data, is_down);
    settle();
}

void hold(const std::string &which, uint32_t ms) {
    for (const char name : which) { set_button(name == 'a' ? 0 : 1, true); }
    advance(ms);
    for (const char name : which) { set_button(name == 'a' ? 0 : 1, false); }
}

/* ---- Script ---- */

class Script {
  public:
    explicit Script(std::vector<std::string> words) : words_(std::move(words)) {
    }

    void run() {
        while (at_ < words_.size()) { command(next()); }
    }

  private:
    std::string next() {
        if (at_ == words_.size()) {
            std::fprintf(stderr, "script ends too early\n");
            end_run(2);
        }
        return words_[at_++];
    }

    void command(const std::string &name) {
        if (name == "press") {
            hold(next(), kPressMs);
        } else if (name == "hold") {
            const std::string which = next();
            hold(which, static_cast<uint32_t>(std::stoul(next())));
        } else if (name == "double") {
            const std::string which = next();
            hold(which, kPressMs);
            advance(kPressMs);
            hold(which, kPressMs);
        } else if (name == "mod") {
            const size_t held = next() == "a" ? 0 : 1;
            set_button(held, true);
            advance(300);
            hold(next(), kPressMs);
            set_button(held, false);
        } else if (name == "down" || name == "up") {
            set_button(next() == "a" ? 0 : 1, name == "down");
        } else if (name == "wait") {
            advance(static_cast<uint32_t>(std::stoul(next())));
        } else if (name == "shot") {
            settle();
            std::ofstream(g_folder + "/" + next() + ".k1", std::ios::binary)
                .write(reinterpret_cast<const char *>(g_panel.shown.data()), kFrameBytes);
        } else {
            std::fprintf(stderr, "unknown command %s\n", name.c_str());
            end_run(2);
        }
    }

    std::vector<std::string> words_;
    size_t                   at_ = 0;
};

} // namespace

/* ---- Clock, files, log ---- */

void sim_log(char level, const char *tag, const char *format, ...) {
    std::printf("%c %u %s: ", level, g_now_ms, tag);
    va_list arguments;
    va_start(arguments, format);
    std::vprintf(format, arguments);
    va_end(arguments);
    std::printf("\n");
}

const char *sim_path(const char *path) noexcept {
    static std::array<std::string, 4> s_paths;
    static size_t                     s_next = 0;
    std::string                      &out    = s_paths[s_next++ % s_paths.size()];
    out                                      = g_folder + "/" + (std::strrchr(path, '/') + 1);
    return out.c_str();
}

long long sim_unix_time() noexcept {
    return g_unix_offset_s + g_now_ms / 1000;
}

int sim_settimeofday(const timeval *now) noexcept {
    g_unix_offset_s = now->tv_sec - g_now_ms / 1000;
    return 0;
}

int std::sim_rename(const char *from, const char *to) noexcept {
    (void)::remove(sim_path(to));
    return ::rename(sim_path(from), sim_path(to));
}

/* ---- FreeRTOS ---- */

struct sim_queue {
    size_t                           item_size;
    size_t                           length;
    std::deque<std::vector<uint8_t>> items;
};

QueueHandle_t xQueueCreate(UBaseType_t length, UBaseType_t item_size) {
    return new sim_queue{item_size, length, {}};
}

void vQueueDelete(QueueHandle_t queue) {
    delete queue;
}

BaseType_t xQueueSend(QueueHandle_t queue, const void *item, TickType_t) {
    const std::lock_guard lock(g_mutex);
    if (queue->items.size() >= queue->length) {
        std::fprintf(stderr, "main queue full\n");
        end_run(5);
    }
    const auto *bytes = static_cast<const uint8_t *>(item);
    queue->items.emplace_back(bytes, bytes + queue->item_size);
    g_is_waiting = false;
    return pdTRUE;
}

BaseType_t xQueueSendFromISR(QueueHandle_t queue, const void *item, BaseType_t *) {
    return xQueueSend(queue, item, 0);
}

BaseType_t xQueueReceive(QueueHandle_t queue, void *item, TickType_t) {
    std::unique_lock lock(g_mutex);
    if (queue->items.empty()) {
        g_is_waiting = true;
        g_changed.notify_all();
        g_changed.wait(lock, [&] { return !queue->items.empty(); });
    }
    std::memcpy(item, queue->items.front().data(), queue->item_size);
    queue->items.pop_front();
    return pdTRUE;
}

UBaseType_t uxQueueMessagesWaiting(QueueHandle_t queue) {
    const std::lock_guard lock(g_mutex);
    return static_cast<UBaseType_t>(queue->items.size());
}

BaseType_t xTaskCreatePinnedToCore(void (*task)(void *), const char *, uint32_t, void *user_data, UBaseType_t, TaskHandle_t *, BaseType_t) {
    std::thread(task, user_data).detach();
    return pdPASS;
}

/* ---- ink_platform ---- */

uint32_t ink_platform_now_ms(void) {
    return g_now_ms;
}

esp_err_t ink_platform_timer_create(ink_platform_timer_callback_t callback, void *user_data, const char *,
                                    ink_platform_timer_t *out_timer) {
    g_timers.push_back({callback, user_data, false, 0});
    *out_timer = reinterpret_cast<ink_platform_timer_t>(&g_timers.back());
    return ESP_OK;
}

esp_err_t ink_platform_timer_start(ink_platform_timer_t timer, uint32_t delay_ms) {
    auto *t   = reinterpret_cast<Timer *>(timer);
    t->is_set = true;
    t->due_ms = g_now_ms + std::max<uint32_t>(delay_ms, 1);
    return ESP_OK;
}

esp_err_t ink_platform_timer_stop(ink_platform_timer_t timer) {
    reinterpret_cast<Timer *>(timer)->is_set = false;
    return ESP_OK;
}

esp_err_t ink_platform_rtc_slot(ink_platform_rtc_slot_t slot, uint8_t **out_bytes, size_t *out_size) {
    constexpr std::array<size_t, INK_PLATFORM_RTC_SLOT_COUNT> kSizes{32, 256, 512};
    size_t                                                    offset = 0;
    for (size_t i = 0; i < slot; i++) { offset += kSizes[i]; }
    *out_bytes = g_persistent.rtc.data() + offset;
    *out_size  = kSizes[slot];
    return ESP_OK;
}

uint32_t ink_platform_crc32(const uint8_t *data, size_t length) {
    return ink::record_crc32({data, length});
}

bool ink_platform_woke_from_deep_sleep(void) {
    return g_is_wake;
}

/* The panel keeps its image without power: compared with the background frame the wake draws. */
void ink_platform_deep_sleep(uint64_t, int) {
    save_state();
    std::ofstream(g_folder + "/panel.k1", std::ios::binary).write(reinterpret_cast<const char *>(g_panel.shown.data()), kFrameBytes);
    std::printf("SLEEP %u\n", g_now_ms);
    end_run(0);
}

/* ---- ink_display ---- */

esp_err_t ink_display_start(const ink_display_config_t *config) {
    g_panel.config = *config;
    g_panel.shown.fill(0xFF);
    if (config->draw_background != nullptr) {
        config->draw_background(g_panel.shown.data(), config->user_data);
        std::array<uint8_t, kFrameBytes> before{};
        std::ifstream(g_folder + "/panel.k1", std::ios::binary).read(reinterpret_cast<char *>(before.data()), kFrameBytes);
        std::printf("WAKE background %s\n", before == g_panel.shown ? "same" : "DIFFERENT");
    }
    g_panel.submitted = g_panel.shown;
    return ESP_OK;
}

esp_err_t ink_display_frame_info(ink_display_frame_info_t *out_info) {
    *out_info = {.width = 240, .height = 416, .format = INK_DISPLAY_PIXEL_FORMAT_K1};
    return ESP_OK;
}

bool ink_display_has_pending(void) {
    return g_panel.is_pending;
}

uint8_t *ink_display_acquire(void) {
    if (g_panel.is_acquired) { return nullptr; }
    g_panel.is_acquired = true;
    g_panel.drawing     = g_panel.submitted;
    return g_panel.drawing.data();
}

esp_err_t ink_display_submit(uint8_t *frame, uint32_t, ink_display_intent_t intent, uint8_t flags) {
    if (!g_panel.is_acquired || frame != g_panel.drawing.data()) { return ESP_ERR_INVALID_STATE; }
    g_panel.is_acquired = false;
    if (g_panel.is_pending) { std::printf("DROP %u %s\n", g_now_ms, kIntentNames[g_intent]); }
    g_panel.submitted  = g_panel.drawing;
    g_panel.is_pending = true;
    g_panel.flags      = flags;
    g_intent           = intent;
    if (!g_panel.is_busy) { start_drawing(); }
    return ESP_OK;
}

esp_err_t ink_display_cancel(uint8_t *) {
    g_panel.is_acquired = false;
    return ESP_OK;
}

/* ---- ink_bsp ---- */

esp_err_t ink_bsp_init(void) {
    return ESP_OK;
}

const char *ink_bsp_board_name(void) {
    return "sim";
}

esp_err_t ink_bsp_buttons(const ink_hal_button_device_t **out_devices, size_t *out_count) {
    static const ink_hal_button_operations_t            kOperations{button_read, button_set_callback};
    static const std::array<ink_hal_button_device_t, 2> kDevices{
        {{&kOperations, &g_buttons[0], {.has_interrupt = true}}, {&kOperations, &g_buttons[1], {.has_interrupt = true}}}
    };
    *out_devices = kDevices.data();
    *out_count   = kDevices.size();
    return ESP_OK;
}

uint64_t ink_bsp_wake_pin_mask(void) {
    return 3;
}

uint8_t ink_bsp_wake_button_mask(void) {
    return 3;
}

int ink_bsp_vbus_wake_pin(void) {
    return -1;
}

esp_err_t ink_bsp_display(const ink_hal_display_device_t **out_device) {
    static ink_hal_display_device_t s_device{};
    s_device.capabilities.width        = 240;
    s_device.capabilities.height       = 416;
    s_device.capabilities.pixel_format = INK_DISPLAY_PIXEL_FORMAT_K1;
    *out_device                        = &s_device;
    return ESP_OK;
}

esp_err_t ink_bsp_power(const ink_hal_power_device_t **out_device) {
    static const ink_hal_power_operations_t kOperations = [] {
        ink_hal_power_operations_t operations{};
        operations.read_battery_percent = [](void *, uint8_t *out_percent) -> esp_err_t {
            *out_percent = 82;
            return ESP_OK;
        };
        return operations;
    }();
    static const ink_hal_power_device_t kDevice = [] {
        ink_hal_power_device_t device{};
        device.operations                   = &kOperations;
        device.capabilities.has_battery_adc = true;
        return device;
    }();
    *out_device = &kDevice;
    return ESP_OK;
}

int main(int argc, char **argv) {
    if (argc < 2) { return 2; }
    g_folder = argv[1];
    load_state();
    app_main();
    advance(1500);
    Script({argv + 2, argv + argc}).run();
    advance(0);
    std::printf("END %u\n", g_now_ms);
    end_run(0);
}
