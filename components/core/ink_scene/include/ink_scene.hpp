/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Stack of scenes of the open app: scene ids and their state bytes, with a snapshot for RTC memory; and the contract of
 * one scene (Scene, SceneOf<State>). Pure C++23, zero ESP-IDF include, zero heap allocation; the caller owns the
 * SceneStack instance, every app owns its scenes as static objects.
 */
#include "ink_keymap_types.h"

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace ink {

inline constexpr uint8_t kSceneStackMax   = 4; /**< depth of the stack, root included */
inline constexpr size_t  kSceneStateBytes = 8; /**< scene state bytes in one entry */

/* ---- Errors ---- */

enum class SceneError : uint8_t {
    Ok = 0,
    Uninitialized, /**< replace before init() */
    Full,          /**< push at kSceneStackMax */
    Empty,         /**< pop with only the root left */
    Snapshot,      /**< snapshot depth is not 1..kSceneStackMax, or a scene id is out of range */
};

/* ---- Data ---- */

/** Bytes of one scene state, as stored in a stack entry and in the RTC snapshot. */
using SceneState = std::array<uint8_t, kSceneStateBytes>;

/** One stack level. */
struct SceneEntry {
    uint8_t    scene_id;
    SceneState state; /**< owned by the scene; written whenever the scene state changes */
};

/** Copy of a stack for RTC memory. Plain numbers only; the same layout on every build. */
struct SceneSnapshot {
    uint8_t                                depth;
    std::array<SceneEntry, kSceneStackMax> entries;
};

/* WARN: the layout is stored in RTC memory; a change needs a new slot version. */
static_assert(std::is_trivially_copyable_v<SceneSnapshot> && std::is_standard_layout_v<SceneSnapshot>);
static_assert(sizeof(SceneEntry) == 9 && offsetof(SceneEntry, state) == 1);
static_assert(sizeof(SceneSnapshot) == 37 && offsetof(SceneSnapshot, entries) == 1);

/* ---- Scene ---- */

/**
 * A type a scene may keep as its state: plain numbers that fit one stack entry, so the RTC snapshot keeps its layout.
 * No pointer: the state must mean the same after deep sleep.
 */
template <class State>
concept SceneStateType =
    std::is_trivially_copyable_v<State> && std::is_trivially_default_constructible_v<State> && sizeof(State) <= kSceneStateBytes;

/** @return The bytes of `state`; bytes past sizeof(State) are zero. */
template <SceneStateType State> [[nodiscard]] SceneState scene_state_of(const State &state) noexcept {
    SceneState bytes{};
    std::memcpy(bytes.data(), &state, sizeof(State));
    return bytes;
}

/** @return The State stored in `bytes`. */
template <SceneStateType State> [[nodiscard]] State scene_state_as(const SceneState &bytes) noexcept {
    State state{};
    std::memcpy(&state, bytes.data(), sizeof(State));
    return state;
}

/**
 * One screen of an app, as system sees it: three calls over the bytes of its stack entry. Apps do not derive from
 * Scene directly; they derive from SceneOf<State>, which turns the bytes into a typed state.
 * Scenes are static objects (fields of their static app); never copied, never deleted through Scene.
 */
class Scene {
  public:
    Scene(const Scene &)            = delete;
    Scene &operator=(const Scene &) = delete;

    /** @return Scene table: only the entries that differ from the app table; nullptr = none. */
    [[nodiscard]] const ink_keymap_table_t *keymap() const noexcept {
        return keymap_;
    }

    /**
     * @brief The scene was pushed or replaced in (restored = false) or rebuilt from a snapshot after wake (restored = true).
     * @par Called from
     * Main task (system). Must not draw.
     */
    virtual void on_enter(SceneState &state, bool restored) noexcept = 0;

    /**
     * @brief A command for the scene on top.
     * @par Called from
     * Main task (system).
     * @return True if handled; an unhandled BACK pops the scene.
     */
    [[nodiscard]] virtual bool on_command(SceneState &state, ink_keymap_command_t command) noexcept = 0;

    /**
     * @brief Redraw the whole screen (acquire, draw, submit).
     * @par Called from
     * Main task (system): after enter, after wake, after the scene above was popped.
     */
    virtual void on_draw(const SceneState &state) const noexcept = 0;

    /**
     * @brief The display report the scene asked for arrived (second phase of a two-phase draw).
     * @par Called from
     * Main task (system), once per request.
     */
    virtual void on_report(const SceneState &state) const noexcept = 0;

    /**
     * @brief The gesture asked for with ink::system::capture_gesture() was made; it did not become a command.
     * @par Called from
     * Main task (system), once per request.
     */
    virtual void on_capture(SceneState &state, const ink_gesture_t &gesture) noexcept = 0;

    /**
     * @brief What a command does here, for the help sheet.
     * @par Called from
     * Main task (system).
     * @return Text that lives as long as the program; "" = not listed; nullptr = the usual name of a shared command.
     */
    [[nodiscard]] virtual const char *label_of(const SceneState &state, ink_keymap_command_t command) const noexcept = 0;

    /**
     * @brief Text beside the glyph of SELECT at the left end of the bar.
     * @par Called from
     * Main task (system), after every draw and every message.
     * @return Text that lives as long as the program; nullptr = nothing. It must not change while a button is held.
     */
    [[nodiscard]] virtual const char *hint_of(const SceneState &state) const noexcept = 0;

  protected:
    constexpr explicit Scene(const ink_keymap_table_t *keymap) noexcept : keymap_(keymap) {
    }

    ~Scene() = default;

  private:
    const ink_keymap_table_t *keymap_;
};

/**
 * A scene with a typed state. The derived scene writes enter(), command(), draw() over `State`; this class reads the
 * bytes of the stack entry into a State before each call and writes them back after enter() and command().
 */
template <class State> class SceneOf : public Scene {
    static_assert(std::is_trivially_copyable_v<State>, "scene state is copied byte by byte into RTC memory");
    static_assert(std::is_trivially_default_constructible_v<State>, "scene state starts as zeros");
    static_assert(sizeof(State) <= kSceneStateBytes, "scene state must fit one stack entry (kSceneStateBytes)");

  public:
    void on_enter(SceneState &bytes, bool restored) noexcept final {
        State state = scene_state_as<State>(bytes);
        enter(state, restored);
        bytes = scene_state_of(state);
    }

    [[nodiscard]] bool on_command(SceneState &bytes, ink_keymap_command_t command) noexcept final {
        State      state   = scene_state_as<State>(bytes);
        const bool handled = this->command(state, command);
        bytes              = scene_state_of(state);
        return handled;
    }

    void on_draw(const SceneState &bytes) const noexcept final {
        draw(scene_state_as<State>(bytes));
    }

    void on_report(const SceneState &bytes) const noexcept final {
        after_report(scene_state_as<State>(bytes));
    }

    void on_capture(SceneState &bytes, const ink_gesture_t &gesture) noexcept final {
        State state = scene_state_as<State>(bytes);
        captured(state, gesture);
        bytes = scene_state_of(state);
    }

    [[nodiscard]] const char *label_of(const SceneState &bytes, ink_keymap_command_t command) const noexcept final {
        return label(scene_state_as<State>(bytes), command);
    }

    [[nodiscard]] const char *hint_of(const SceneState &bytes) const noexcept final {
        return hint(scene_state_as<State>(bytes));
    }

  protected:
    constexpr explicit SceneOf(const ink_keymap_table_t *keymap = nullptr) noexcept : Scene(keymap) {
    }

    ~SceneOf() = default;

    /** @brief See Scene::on_enter(). `state` is what push/replace gave, or zeros; write the changes into it. */
    virtual void enter(State &state, bool restored) noexcept = 0;

    /** @brief See Scene::on_command(). Small changes (move the selection) draw at once, without waiting for draw(). */
    [[nodiscard]] virtual bool command(State &state, ink_keymap_command_t command) noexcept = 0;

    /** @brief See Scene::on_draw(). */
    virtual void draw(const State &state) const noexcept = 0;

    /** @brief See Scene::on_report(). Only scenes that draw in two phases override it. */
    virtual void after_report(const State &state) const noexcept {
        (void)state;
    }

    /** @brief See Scene::on_capture(). Only scenes that ask for a gesture override it. */
    virtual void captured(State &state, const ink_gesture_t &gesture) noexcept {
        (void)state;
        (void)gesture;
    }

    /** @brief See Scene::label_of(). The default uses the usual names. */
    [[nodiscard]] virtual const char *label(const State &state, ink_keymap_command_t command) const noexcept {
        (void)state;
        (void)command;
        return nullptr;
    }

    /** @brief See Scene::hint_of(). The default shows nothing. */
    [[nodiscard]] virtual const char *hint(const State &state) const noexcept {
        (void)state;
        return nullptr;
    }
};

/* ---- Stack ---- */

/** Scene stack; depth 0 until init() or restore(). */
class SceneStack {
  public:
    /**
     * @brief Start over with only the root scene, its state zeroed.
     * @par Called from
     * Main task (system), when an app opens.
     */
    void init(uint8_t root_id) noexcept;

    /**
     * @brief Push a scene on top.
     * @par Called from
     * Main task (system).
     * @param state kSceneStateBytes bytes copied in; nullptr = zeros.
     * @retval SceneError::Full the stack is at kSceneStackMax; it is unchanged.
     */
    [[nodiscard]] SceneError push(uint8_t scene_id, const uint8_t *state) noexcept;

    /**
     * @brief Remove the scene on top.
     * @par Called from
     * Main task (system).
     * @retval SceneError::Empty only the root is left; the root is never popped, the caller goes Home instead.
     */
    [[nodiscard]] SceneError pop() noexcept;

    /**
     * @brief Overwrite the scene on top; the depth stays.
     * @par Called from
     * Main task (system).
     * @param state kSceneStateBytes bytes copied in; nullptr = zeros.
     * @retval SceneError::Uninitialized the stack has no entry.
     */
    [[nodiscard]] SceneError replace(uint8_t scene_id, const uint8_t *state) noexcept;

    /**
     * @brief Drop every entry above the root; the root entry and its state are kept.
     * @par Called from
     * Main task (system).
     */
    void reset() noexcept;

    /**
     * @brief Get the entry on top.
     * @par Called from
     * Main task (system).
     * @return The entry, valid until the next push, pop, replace or reset; nullptr when depth is 0.
     */
    [[nodiscard]] SceneEntry *top() noexcept;

    /** @brief Number of entries; 0 before init(). */
    [[nodiscard]] uint8_t depth() const noexcept {
        return depth_;
    }

    /**
     * @brief Get the entry at `index`, counted from the root.
     * @par Called from
     * Main task (system), to call enter() from the bottom up after wake.
     * @param index 0 = root.
     * @return The entry; nullptr if index is not below the depth.
     */
    [[nodiscard]] SceneEntry *at(uint8_t index) noexcept;
    /** @brief Read-only variant of at(). */
    [[nodiscard]] const SceneEntry *at(uint8_t index) const noexcept;

    /**
     * @brief Copy the stack into a snapshot; unused entries are zero, so the bytes depend only on the used entries.
     * @par Called from
     * Main task (system), before sleep or before an app closes.
     */
    [[nodiscard]] SceneSnapshot save() const noexcept;

    /**
     * @brief Rebuild the stack from a snapshot.
     * @par Called from
     * Main task (system), after wake.
     * @param scene_count Number of scenes the app declares.
     * @retval SceneError::Snapshot depth or a scene id is out of range; the stack is unchanged.
     */
    [[nodiscard]] SceneError restore(const SceneSnapshot &snapshot, uint8_t scene_count) noexcept;

  private:
    uint8_t                                depth_ = 0;
    std::array<SceneEntry, kSceneStackMax> entries_{};
};

} // namespace ink
