/* Design: docs/design/tasks.md, docs/design/app-framework.md, docs/design/wake-session.md */
#pragma once

/*
 * The parts of system and the one System that owns them. Each part is a class that owns its state; System holds the
 * three parts as fields and lives in one static instance (s_system), so no part ever moves (the canvases of BarView
 * and SleepControl must not move after init). Main task only, except System::start() (app_main, before the main task
 * exists). Only ink_system.cpp knows the main queue and its Message; the queue and the dropped counter stay static
 * there because ISRs and timer callbacks use them.
 *   ink_system.cpp        System: boot order, main queue, main task
 *   ink_system_apps.cpp   AppHost: open app, scene stack, commands, display reports
 *   ink_system_sleep.cpp  SleepControl: wake session, RTC slots, background frame, deep sleep
 *   ink_system_bar.cpp    BarView: bar of the open app
 * Who calls whom (each part keeps a reference to the parts it calls, given in its constructor):
 *   AppHost -> BarView (show the gesture), SleepControl (session events, saving or not, save app slot)
 *   BarView -> AppHost (labels, may the bar draw), SleepControl (saving or not)
 *   SleepControl -> AppHost (open app, write its state before sleep)
 */
#include "esp_err.h"
#include "ink_bar.hpp"
#include "ink_display.h"
#include "ink_display_types.h"
#include "ink_gesture.hpp"
#include "ink_keymap.hpp"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_system.hpp"
#include "ink_system_app.hpp"
#include "ink_ui.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <type_traits>

namespace ink::system {

class AppHost;
class BarView;
class SleepControl;

/* ---- Data shared by the parts ---- */

/** Where the labels of the bar come from: the scene on top and the open app. */
struct BarLabels {
    const ink_keymap_table_t *scene_table; /**< may be nullptr */
    const ink_keymap_table_t *app_table;
    const ink::App           *app; /**< open app: the text of each label comes from app->command_label() */
};

inline constexpr size_t kHoldLabelBytes = 32; /**< hold label of the bar ("release: <label>"), with the NUL */

/** Everything that decides the pixels of the bar. */
struct BarContent {
    ink::BarLook                      look{};
    const char                       *label_a         = nullptr;
    const char                       *label_b         = nullptr;
    const char                       *notice          = nullptr;
    uint8_t                           battery_percent = INK_HAL_POWER_BATTERY_UNKNOWN;
    bool                              vbus_present    = false;
    std::array<char, kHoldLabelBytes> hold_label{};
};

/** What the background frame shows, kept in the system RTC slot; the frame is drawn again from it after wake. */
struct SleepMetadata {
    uint8_t  app_index;       /**< app open before sleep */
    uint8_t  battery_percent; /**< INK_HAL_POWER_BATTERY_UNKNOWN when not measured */
    uint16_t due_count;       /**< cards due for review */
};

/* WARN: the bytes of SleepMetadata are stored in the system RTC slot; a change needs a new kSystemSlotVersion. */
static_assert(std::is_trivially_copyable_v<SleepMetadata> && sizeof(SleepMetadata) == 4);
static_assert(offsetof(SleepMetadata, battery_percent) == 1 && offsetof(SleepMetadata, due_count) == 2);

/* ---- AppHost (ink_system_apps.cpp) ---- */

/** The fixed list of apps, the open app and its scene stack. Commands and redraws go to the scene on top. */
class AppHost {
  public:
    constexpr AppHost(BarView &bar, SleepControl &sleep) noexcept : bar_(bar), sleep_(sleep) {
    }

    AppHost(const AppHost &)            = delete;
    AppHost &operator=(const AppHost &) = delete;

    /** @brief True when the list is not empty and every app is usable (pure; called before init()). */
    [[nodiscard]] static bool list_is_valid(std::span<ink::App *const> apps) noexcept;

    /** @brief Remember the fixed list of apps (must live for the whole program). @par Called from System::start(). */
    void init(std::span<ink::App *const> apps) noexcept;

    /** @brief Number of apps; app 0 is Home. */
    [[nodiscard]] uint8_t count() const noexcept;

    /** @return The app at `app_index`, or nullptr if it is out of range. */
    [[nodiscard]] const ink::App *at(uint8_t app_index) const noexcept;

    /** @return Index of the open app; 0 if none. */
    [[nodiscard]] uint8_t open_index() const noexcept;

    /** @return True when an app is open. */
    [[nodiscard]] bool is_open() const noexcept;

    /**
     * @brief Write the scene stack, then the app-level state, into `payload`.
     * @par Called from
     * SleepControl, before sleep. The app must be open and `payload` at least sizeof(ink::SceneSnapshot) bytes.
     */
    void save(std::span<uint8_t> payload) noexcept;

    /** @brief Forget the after_report() asked for the next display report. @par Called from SleepControl, before sleep. */
    void cancel_after_report() noexcept;

    /**
     * @brief Close the open app and open app `app_index`.
     * @param scenes Scene stack read after wake; std::nullopt = fresh open.
     * @param app_state What the app gets in start().
     * @retval ESP_ERR_INVALID_ARG app_index is out of range.
     * @return Other codes come from the start() of the app; Home is opened instead, unless Home itself failed.
     */
    esp_err_t open(uint8_t app_index, const std::optional<ink::SceneSnapshot> &scenes, std::span<const uint8_t> app_state) noexcept;

    /** @brief Open Home, log an error. */
    void open_home() noexcept;

    /** @brief Input gestures one by one: system gestures first, then the command of the scene on top. */
    void handle_gestures(const ink_gesture_output_t &gestures) noexcept;

    /** @brief Log a display report, power off to the session, call after_report() of the scene on top if it asked. */
    void handle_display_report(const ink_display_report_t &report) noexcept;

    /** @return True when system may draw the bar alone (open app shows the bar, no scene waits for a report). */
    [[nodiscard]] bool bar_refresh_allowed() const noexcept;

    /** @return Labels of the scene on top; std::nullopt when no app is open. */
    [[nodiscard]] std::optional<BarLabels> bar_labels() noexcept;

    /* ---- Behind the API for scenes (ink_system_app.hpp); same errors ---- */

    [[nodiscard]] esp_err_t push_scene(uint8_t scene_id, const ink::SceneState &state) noexcept;
    [[nodiscard]] esp_err_t pop_scene() noexcept;
    [[nodiscard]] esp_err_t replace_scene(uint8_t scene_id, const ink::SceneState &state) noexcept;
    void                    reset_scenes() noexcept;
    void                    set_wait_report(bool wait) noexcept;

  private:
    /** The scene on top of the stack and its state bytes. */
    struct TopScene {
        ink::Scene      &scene;
        ink::SceneState &state;
        uint8_t          index; /* level in the stack, 0 = root */
    };

    [[nodiscard]] std::optional<TopScene> top_scene() noexcept;
    void                                  handle_gesture(const ink_gesture_t &gesture) noexcept;
    void                                  refresh_wait_masks() noexcept;
    void                                  show_top_scene(bool call_enter) noexcept;
    void                                  close() noexcept;
    void                                  go_back() noexcept;
    void                                  run_command(const TopScene &top, ink_keymap_command_t command) noexcept;
    void                                  mark_changed(uint8_t index) noexcept;

    std::span<ink::App *const> apps_{};              /* fixed list from the config; apps_[0] is Home */
    ink::App                  *app_ = nullptr;       /* open app; nullptr until the boot message is handled */
    ink::SceneStack            stack_{};             /* scene stack of the open app */
    bool                       wait_report_ = false; /* the scene on top asked for after_report() at the next frame report */
    /* Lowest stack level popped, replaced or rewritten during the current command; kSceneStackMax = none. A command's
     * state is written back only to a level below it (docs/design/app-framework.md). */
    uint8_t       changed_from_ = ink::kSceneStackMax;
    BarView      &bar_;
    SleepControl &sleep_;
};

/* ---- BarView (ink_system_bar.cpp) ---- */

/** Bar of the open app: ink::Bar decides the look, this part turns it into pixels and draws it alone when needed. */
class BarView {
  public:
    constexpr BarView(AppHost &apps, const SleepControl &sleep) noexcept : apps_(apps), sleep_(sleep) {
    }

    BarView(const BarView &)            = delete;
    BarView &operator=(const BarView &) = delete;

    /** @brief Canvas of the bar; false if the frame info is not supported. @par Called from System::start(). */
    [[nodiscard]] bool init(const ink_display_frame_info_t &info) noexcept;

    /** @brief Set the optional board power HAL (nullptr = battery unknown and not charging). @par Called from System::start(). */
    void set_power(const ink_hal_power_device_t *power) noexcept;

    /** @brief Create the revert timer; `callback` posts the bar message. @par Called from System::start(). */
    [[nodiscard]] esp_err_t create_timer(ink_platform_timer_callback_t callback) noexcept;

    /** @brief Show an emitted gesture; clears the notice of the previous one. */
    void on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept;

    /** @brief Bar message: revert the look if the deadline is due. */
    void tick(uint32_t now_ms) noexcept;

    /** @brief After every message: feed the held gesture, set the revert timer, draw the bar alone if it changed. */
    void update() noexcept;

    /** @brief Draw the bar into the frame `canvas` is bound to (ink_system_draw_bar()). */
    void draw_into(ink_ui_canvas_t &canvas) noexcept;

    /** @brief Show `text` in place of the button labels until the next gesture (ink_system_notice()). */
    void set_notice(const char *text) noexcept;

  private:
    [[nodiscard]] BarContent build_content(const BarLabels &labels) const noexcept;
    void                     refresh(const BarLabels &labels) noexcept;

    ink::Bar                      bar_{};
    ink_ui_canvas_t               canvas_{}; /* WARN: must not move after init() */
    const char                   *notice_ = nullptr;
    BarContent                    drawn_{}; /* content drawn last */
    ink_platform_timer_t          timer_ = nullptr;
    const ink_hal_power_device_t *power_ = nullptr;
    AppHost                      &apps_;
    const SleepControl           &sleep_;
};

/* ---- SleepControl (ink_system_sleep.cpp) ---- */

/** Wake session: ink::Session decides; this part runs the idle timer, writes the RTC slots, draws the background frame
 * and calls deep sleep. */
class SleepControl {
  public:
    constexpr explicit SleepControl(AppHost &apps) noexcept : apps_(apps) {
    }

    SleepControl(const SleepControl &)            = delete;
    SleepControl &operator=(const SleepControl &) = delete;

    /** @brief Set the wake pins and reset the session. @retval ESP_ERR_INVALID_ARG idle_ms is 0. */
    [[nodiscard]] esp_err_t init(uint32_t idle_ms, uint64_t wake_pin_mask, int vbus_wake_pin) noexcept;

    /** @brief Set the optional board power HAL (nullptr = battery unknown, no peripheral rail switch). @par Called from System::start(). */
    void set_power(const ink_hal_power_device_t *power) noexcept;

    /** @brief Set the optional callback returning due card count for the sleep screen. @par Called from System::start(). */
    void set_due_count(uint16_t (*due_count)() noexcept) noexcept;

    /** @brief Canvas of the background frame; false if the frame info is not supported. */
    [[nodiscard]] bool init_background(const ink_display_frame_info_t &info) noexcept;

    /** @brief Create the idle timer; `callback` posts the idle message. */
    [[nodiscard]] esp_err_t create_idle_timer(ink_platform_timer_callback_t callback) noexcept;

    /** @brief Send BOOT to the session; after a deep sleep wake, read the system RTC slot. Needs AppHost::init(). */
    void boot_session() noexcept;

    /** @return True when the system RTC slot of a deep sleep wake was valid. */
    [[nodiscard]] bool restoring() const noexcept;

    /** @brief Draw the background frame of the wake into `frame` (whole frame). Only when restoring(). */
    void draw_restored_background(uint8_t *frame) noexcept;

    /** @brief Boot message: open the app of the wake or Home, then tell the session. */
    void handle_boot_message() noexcept;

    /** @brief Hand one event to the session and run the action it returns. */
    void run_session(ink::SessionEventType type, uint32_t value) noexcept;

    /** @return True while the session is Active (nothing is saving or sleeping). */
    [[nodiscard]] bool session_active() const noexcept;

    /** @brief Write the scene stack and app-level state of the open app into the app RTC slot. */
    void save_app_slot() noexcept;

  private:
    void              draw_background_bound(const SleepMetadata &metadata) noexcept;
    void              draw_background(uint8_t *frame, const SleepMetadata &metadata) noexcept;
    void              save_and_draw_background() noexcept;
    [[noreturn]] void enter_deep_sleep() noexcept;

    ink::Session                  session_{};
    ink_platform_timer_t          idle_timer_      = nullptr;
    uint64_t                      wake_pin_mask_   = 0;
    int                           vbus_wake_pin_   = -1;
    uint32_t                      save_started_ms_ = 0; /* timestamp when Save armed the POWER_OFF timeout */
    ink_ui_canvas_t               background_canvas_{}; /* WARN: must not move after init_background() */
    std::optional<SleepMetadata>  restored_{};          /* read after a deep sleep wake with a valid system RTC slot */
    const ink_hal_power_device_t *power_ = nullptr;
    uint16_t (*due_count_)() noexcept    = nullptr;
    AppHost &apps_;
};

/* ---- System (ink_system.cpp) ---- */

/** Owns the three parts. One static instance (s_system); never copied or moved. */
class System {
  public:
    /* Each part gets references to the others; binding a reference to a field built later is fine, using it is not,
     * and no constructor uses one. constexpr: s_system is constant-initialized, so nothing runs before app_main. */
    constexpr System() noexcept : apps_(bar_, sleep_), bar_(apps_, sleep_), sleep_(apps_) {
    }

    System(const System &)            = delete;
    System &operator=(const System &) = delete;

    /**
     * @brief Start every part, the main queue and task, input and display, in that order; see ink_system_start().
     * @par Called from
     * app_main, once.
     */
    [[nodiscard]] esp_err_t start(const Config &config) noexcept;

    /** @brief Loop of the main task: take one message, hand it to its part, update the bar. */
    [[noreturn]] void run() noexcept;

    /* For the API functions of each part (ink_system_app.hpp). */
    [[nodiscard]] AppHost &apps() noexcept {
        return apps_;
    }

    [[nodiscard]] BarView &bar() noexcept {
        return bar_;
    }

    [[nodiscard]] SleepControl &sleep() noexcept {
        return sleep_;
    }

    [[nodiscard]] const ink::Services &services() const noexcept {
        return *services_;
    }

  private:
    AppHost              apps_;
    BarView              bar_;
    SleepControl         sleep_;
    const ink::Services *services_ = nullptr; /* set by start() before the main task exists */
};

/** The one System (ink_system.cpp). */
extern constinit System s_system;

} // namespace ink::system
