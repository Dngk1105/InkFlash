/* Design: docs/design/tasks.md, docs/design/app-framework.md, docs/design/wake-session.md */
#pragma once

/*
 * The parts of system and the one System that owns them. Each part is a class that owns its state; System holds the
 * parts as fields and lives in one static instance (s_system), so no part ever moves (the canvases of Screen and
 * SleepControl must not move after init). Main task only, except System::start() (app_main, before the main task
 * exists). Only ink_system.cpp knows the main queue and its Message; the queue and the dropped counter stay static
 * there because ISRs and timer callbacks use them.
 *   ink_system.cpp         System: boot order, main queue, main task, settings
 *   ink_system_apps.cpp    AppHost: open app, scene stack, commands, display reports
 *   ink_system_help.cpp    AppHost: help sheet over the open app
 *   ink_system_sleep.cpp   SleepControl: wake session, RTC slots, background frame, deep sleep
 *   ink_system_bar.cpp     Screen: canvas and its areas; BarView: bar of the open app
 * Who calls whom (each part keeps a reference to the parts it calls, given in its constructor):
 *   AppHost -> BarView (show the gesture), Screen (help sheet), SleepControl (session events, saving or not, save app slot)
 *   BarView -> AppHost (hint, may the bar draw), Screen, SleepControl (saving or not)
 *   SleepControl -> AppHost (open app, write its state before sleep)
 */
#include "esp_err.h"
#include "ink_bar.hpp"
#include "ink_display.h"
#include "ink_display_types.h"
#include "ink_gesture.hpp"
#include "ink_keymap.hpp"
#include "ink_kit.h"
#include "ink_platform.h"
#include "ink_scene.hpp"
#include "ink_session.hpp"
#include "ink_system.hpp"
#include "ink_system_app.hpp"
#include "ink_ui.h"
#include "views/system_help_view.gen.h"
#include "views/system_sleep_view.gen.h"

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

/** What the scene on top puts at the left end of the bar. */
struct BarHint {
    const char       *text  = nullptr; /**< nullptr = nothing */
    ink_kit_gesture_t glyph = INK_KIT_GESTURE_NONE;
};

/** Everything the bar shows; two equal contents give the same pixels. */
struct BarContent {
    ink_kit_gesture_t glyphs        = INK_KIT_GESTURE_IDLE;
    BarHint           hint          = {};
    const char       *notice        = nullptr; /**< in place of the hint */
    uint8_t           battery_level = 0;       /**< 0..5 marks; 0 when not measured */
    bool              is_charging   = false;

    [[nodiscard]] bool operator==(const BarContent &other) const noexcept;
};

/** Kept in the system RTC slot. */
struct SleepMetadata {
    uint8_t app_index; /**< app open before sleep */
    uint8_t landscape; /**< 1 = the background frame is drawn landscape */
};

/* WARN: the bytes of SleepMetadata are stored in the system RTC slot; a change needs a new kSystemSlotVersion. */
static_assert(std::is_trivially_copyable_v<SleepMetadata> && sizeof(SleepMetadata) == 2);
static_assert(std::is_trivially_copyable_v<SleepCover> && sizeof(SleepCover) == 452);

/* ---- Screen (ink_system_bar.cpp) ---- */

/** The canvas every app draws with, and which part of it belongs to the bar. */
class Screen {
  public:
    constexpr Screen() noexcept = default;

    Screen(const Screen &)            = delete;
    Screen &operator=(const Screen &) = delete;

    /**
     * @brief Set the orientation and whether the bar takes its space.
     * @par Called from
     * System::start(), then the main task when the settings change. The canvas must not be bound.
     * @return False if the frame info is not supported.
     */
    [[nodiscard]] bool init(const ink_display_frame_info_t &info, bool landscape, bool bar_hidden) noexcept;

    [[nodiscard]] ink_ui_canvas_t &canvas() noexcept {
        return canvas_;
    }

    [[nodiscard]] bool bar_hidden() const noexcept {
        return bar_hidden_;
    }

    /** @return Everything but the bar. */
    [[nodiscard]] ink_ui_rect_t content_rect() const noexcept;

    /** @return Strip along the bottom (portrait) or the right edge (landscape). */
    [[nodiscard]] ink_ui_rect_t bar_rect() const noexcept;

  private:
    ink_ui_canvas_t canvas_{}; /* WARN: must not move after init() */
    bool            bar_hidden_ = false;
};

/* ---- AppHost (ink_system_apps.cpp) ---- */

/** The fixed list of apps, the open app and its scene stack. Commands and redraws go to the scene on top. */
class AppHost {
  public:
    constexpr AppHost(Screen &screen, BarView &bar, SleepControl &sleep) noexcept : screen_(screen), bar_(bar), sleep_(sleep) {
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

    /** @return True when system may draw the bar alone (an app is open, no scene waits for a report). */
    [[nodiscard]] bool bar_refresh_allowed() const noexcept;

    /** @return Left end of the bar for the scene on top; empty while the help sheet is open. */
    [[nodiscard]] BarHint bar_hint() noexcept;

    /** @brief Use the gestures and the hold time the user chose. @par Called from System::apply_settings(). */
    void set_keymap(const ink::KeymapBindings &bindings, uint16_t hold_short_ms) noexcept;

    /** @return Gesture of a shared command; nullptr for an app command. */
    [[nodiscard]] const ink_gesture_t *binding(ink_keymap_command_t command) const noexcept;

    /* ---- Behind the API for scenes (ink_system_app.hpp); same errors ---- */

    [[nodiscard]] esp_err_t    push_scene(uint8_t scene_id, const ink::SceneState &state) noexcept;
    [[nodiscard]] esp_err_t    pop_scene() noexcept;
    [[nodiscard]] esp_err_t    replace_scene(uint8_t scene_id, const ink::SceneState &state) noexcept;
    void                       reset_scenes() noexcept;
    void                       set_wait_report(bool wait) noexcept;
    void                       start_capture() noexcept;
    [[nodiscard]] FrameOptions frame_options(ink_display_intent_t intent) const noexcept;

  private:
    /** The scene on top of the stack and its state bytes. */
    struct TopScene {
        ink::Scene      &scene;
        ink::SceneState &state;
        uint8_t          index; /* level in the stack, 0 = root */
    };

    [[nodiscard]] std::optional<TopScene> top_scene() noexcept;
    void                                  handle_gesture(const ink_gesture_t &gesture) noexcept;
    void                                  run_gesture(const TopScene &top, const ink_gesture_t &gesture) noexcept;
    void                                  refresh_keymap() noexcept;
    void                                  open_help() noexcept;
    void                                  close_help() noexcept;
    void                                  draw_help(const TopScene &top) noexcept;
    [[nodiscard]] size_t                  list_commands(const TopScene &top, std::span<ink_kit_help_row_t> rows) const noexcept;
    void                                  show_top_scene(bool call_enter) noexcept;
    void                                  close() noexcept;
    void                                  go_back() noexcept;
    template <class Call> void            call_scene(const TopScene &top, Call &&call) noexcept;
    void                                  mark_changed(uint8_t index) noexcept;

    std::span<ink::App *const> apps_{};              /* fixed list from the config; apps_[0] is Home */
    ink::App                  *app_ = nullptr;       /* open app; nullptr until the boot message is handled */
    ink::SceneStack            stack_{};             /* scene stack of the open app */
    bool                       wait_report_ = false; /* the scene on top asked for after_report() at the next frame report */
    /* Lowest stack level popped, replaced or rewritten during the current command; kSceneStackMax = none. A command's
     * state is written back only to a level below it (docs/design/app-framework.md). */
    uint8_t                 changed_from_  = ink::kSceneStackMax;
    ink::KeymapBindings     bindings_      = ink::kDefaultBindings;
    uint16_t                hold_short_ms_ = 0;
    ink_keymap_table_t      app_table_{};          /* table of the open app with the user's gestures */
    ink_keymap_table_t      scene_table_{};        /* table of the scene on top; empty when it has none */
    bool                    is_capturing_ = false; /* the next gesture goes to captured() of the scene on top */
    bool                    is_help_open_ = false; /* the help sheet covers the scene */
    bool                    closes_layer_ = false; /* the scene is drawing over a sheet that just closed */
    system_help_view_data_t help_data_{};          /* too large for the stack */
    Screen                 &screen_;
    BarView                &bar_;
    SleepControl           &sleep_;
};

/* ---- BarView (ink_system_bar.cpp) ---- */

/** Bar of the open app: ink::Bar picks the glyphs, this part draws the bar alone when no frame of the app will. */
class BarView {
  public:
    constexpr BarView(Screen &screen, AppHost &apps, const SleepControl &sleep) noexcept : screen_(screen), apps_(apps), sleep_(sleep) {
    }

    BarView(const BarView &)            = delete;
    BarView &operator=(const BarView &) = delete;

    /** @brief Set the optional board power HAL (nullptr = battery unknown and not charging). @par Called from System::start(). */
    void set_power(const ink_hal_power_device_t *power) noexcept;

    /** @brief Create the revert timer; `callback` posts the bar message. @par Called from System::start(). */
    [[nodiscard]] esp_err_t create_timer(ink_platform_timer_callback_t callback) noexcept;

    /** @brief See ink::Bar::set_show_press(). */
    void set_show_press(bool show) noexcept;

    /** @brief Show an emitted gesture; clears the notice of the previous one. */
    void on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept;

    /** @brief Bar message: back to the idle glyph if the deadline is due. */
    void tick(uint32_t now_ms) noexcept;

    /** @brief After every message: follow the held gesture, set the revert timer, draw the bar alone if it changed. */
    void update() noexcept;

    /** @brief Draw the bar into the frame the screen canvas is bound to; nothing when the bar is hidden. */
    void draw() noexcept;

    /** @brief Show `text` in place of the hint until the next gesture (ink::system::notice()). */
    void set_notice(const char *text) noexcept;

  private:
    [[nodiscard]] BarContent build_content() const noexcept;
    void                     draw_content(const BarContent &content) noexcept;

    ink::Bar                      bar_{};
    const char                   *notice_ = nullptr;
    BarContent                    drawn_{}; /* content drawn last */
    ink_platform_timer_t          timer_ = nullptr;
    const ink_hal_power_device_t *power_ = nullptr;
    Screen                       &screen_;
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

    /**
     * @brief Set what the sleep screen shows.
     * @par Called from
     * System::start().
     * @param cover Fills the text before sleep; nullptr = no card.
     * @param wake_buttons Buttons the text names, bit 0 = A, bit 1 = B.
     */
    void set_cover(void (*cover)(SleepCover &) noexcept, uint8_t wake_buttons) noexcept;

    /** @brief Frame layout of the panel, for the background frame. @par Called from System::start(). */
    void set_frame_info(const ink_display_frame_info_t &info) noexcept;

    /** @brief Orientation of the next background frame and idle time. @par Called from System::apply_settings(). */
    void set_preferences(bool landscape, uint32_t idle_ms) noexcept;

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
    [[nodiscard]] bool draw_cover(uint8_t *frame) noexcept;
    void               save_and_draw_background() noexcept;
    [[noreturn]] void  give_up_background(const char *what) noexcept;
    [[noreturn]] void  enter_deep_sleep() noexcept;

    ink::Session                  session_{};
    ink_platform_timer_t          idle_timer_      = nullptr;
    uint64_t                      wake_pin_mask_   = 0;
    int                           vbus_wake_pin_   = -1;
    uint32_t                      save_started_ms_ = 0; /* timestamp when Save armed the POWER_OFF timeout */
    ink_display_frame_info_t      frame_info_{};
    ink_ui_canvas_t               background_canvas_{}; /* set up again for every background frame */
    SleepCover                    cover_{};             /* text of the background frame, also in its RTC slot */
    system_sleep_view_data_t      cover_data_{};        /* too large for the stack */
    bool                          landscape_ = false;
    std::optional<SleepMetadata>  restored_{}; /* read after a deep sleep wake with valid RTC slots */
    const ink_hal_power_device_t *power_       = nullptr;
    void (*fill_cover_)(SleepCover &) noexcept = nullptr;
    uint8_t  wake_buttons_                     = 0;
    AppHost &apps_;
};

/* ---- System (ink_system.cpp) ---- */

/** Owns the parts. One static instance (s_system); never copied or moved. */
class System {
  public:
    /* Each part gets references to the others; binding a reference to a field built later is fine, using it is not,
     * and no constructor uses one. constexpr: s_system is constant-initialized, so nothing runs before app_main. */
    constexpr System() noexcept : apps_(screen_, bar_, sleep_), bar_(screen_, apps_, sleep_), sleep_(apps_) {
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

    /** @brief Hand the current settings to every part. @par Called from Main task: boot message, Settings app. */
    void apply_settings() noexcept;

    /* For the API functions of each part (ink_system_app.hpp). */
    [[nodiscard]] Screen &screen() noexcept {
        return screen_;
    }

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
    [[nodiscard]] uint32_t idle_ms() const noexcept;

    Screen                   screen_;
    AppHost                  apps_;
    BarView                  bar_;
    SleepControl             sleep_;
    const ink::Services     *services_ = nullptr; /* set by start() before the main task exists */
    ink_display_frame_info_t frame_info_{};
    uint32_t                 forced_idle_ms_ = 0; /* Config::idle_ms; 0 = the user's setting */
};

/** The one System (ink_system.cpp). */
extern constinit System s_system;

} // namespace ink::system
