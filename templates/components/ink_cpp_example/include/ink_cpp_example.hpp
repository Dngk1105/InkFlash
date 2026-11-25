/* Design: docs/design/code-structure.md */
#pragma once

/*
 * Template of a pure C++23 core module: takes events, returns actions. Includes nothing from
 * ESP-IDF or FreeRTOS and uses zero heap allocation. State lives inside an instance owned by the caller,
 * so host tests can construct many instances. Counts Tick events; after limit ticks returns Notify and resets.
 */
#include <cstdint>
#include <expected>
#include <span>

namespace ink {

/* ---- Errors ---- */

/** Errors of this module. List only errors the module really returns. */
enum class ExampleError : uint8_t {
    Ok = 0,
    InvalidArgument,
};

/* ---- Events in, actions out ---- */

/** Event type.
 * NOTE: fixed 1-byte underlying type, so the size stays the same when stored in flash or RTC memory. */
enum class ExampleEventType : uint8_t {
    Tick,
    Reset,
};

struct ExampleEvent {
    ExampleEventType type;
    uint32_t         time_ms; /**< passed in by the caller; the module never reads a clock */
};

enum class ExampleAction : uint8_t {
    None,
    Notify,
};

/* ---- Core class ---- */

/** Pure C++23 state machine counting Tick events up to a configured limit. */
class Example {
  public:
    /**
     * @brief Reset the counter and set the tick limit.
     * @par Called from
     * Shell or owner, once at boot.
     * @param limit Number of Tick events before Notify; must be greater than 0.
     * @retval ExampleError::InvalidArgument limit is 0.
     */
    [[nodiscard]] ExampleError init(uint32_t limit) noexcept;

    /**
     * @brief Handle one event and return the resulting action.
     * @par Called from
     * Main task or host test, once per event.
     * @return Action to take, or ExampleError::InvalidArgument if uninitialized or the event type is invalid.
     */
    [[nodiscard]] std::expected<ExampleAction, ExampleError> handle(const ExampleEvent &event) noexcept;

    /**
     * @brief Handle a span of events and return the last Notify action, or None.
     * @par Called from
     * Main task or host test.
     * @return Last Notify action, None if none triggered, or ExampleError::InvalidArgument on an invalid event.
     */
    [[nodiscard]] std::expected<ExampleAction, ExampleError> handle_batch(std::span<const ExampleEvent> events) noexcept;

    /** @brief Current tick count since the last reset or notification. */
    [[nodiscard]] uint32_t count() const noexcept {
        return count_;
    }

  private:
    uint32_t count_ = 0;
    uint32_t limit_ = 0;
};

} // namespace ink
