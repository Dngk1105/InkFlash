/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Stack of scenes of the open app: scene ids and their state bytes, with a snapshot for RTC memory.
 * Pure C++23, zero ESP-IDF include, zero heap allocation; the caller owns the SceneStack instance.
 */
#include <array>
#include <cstddef>
#include <cstdint>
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

/** One stack level. */
struct SceneEntry {
    uint8_t                               scene_id;
    std::array<uint8_t, kSceneStateBytes> state; /**< owned by the scene; written whenever the scene state changes */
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
