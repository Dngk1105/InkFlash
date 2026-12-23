/* Design: docs/design/wake-session.md */
#pragma once

/*
 * Wake session: decides when to arm the idle timer, save and sleep, and checks the header of RTC slots. Events in,
 * one action out. Pure C++23, zero ESP-IDF include, zero heap allocation; time is passed in, the caller owns the Session.
 */
#include <cstddef>
#include <cstdint>
#include <expected>
#include <optional>
#include <span>
#include <type_traits>

namespace ink {

inline constexpr uint32_t kSessionKeepAwakeMaxMs = 30000; /**< longest stay-awake of one KeepAwake event */

/* ---- Errors ---- */

enum class SessionError : uint8_t {
    Ok = 0,
    InvalidArgument,
};

/* ---- Phases ---- */

/** Phase of the wake session; one row of the state table in docs/design/wake-session.md. */
enum class SessionPhase : uint8_t {
    Boot = 0, /**< chip just booted; waits for Boot */
    Restore,  /**< snapshots being read (or cold boot); waits for Restored */
    Active,   /**< in use; the idle timer runs */
    Save,     /**< snapshots written, background frame drawing; waits for PowerOff */
    Sleep,    /**< deep sleep asked; no event changes anything */
};

/* ---- Events in, actions out ---- */

enum class SessionEventType : uint8_t {
    Boot = 0,  /**< `value` = 1 when the reset reason is deep sleep wake, 0 for cold boot */
    Restored,  /**< snapshots read (or cold boot handled); the first screen is on its way */
    Activity,  /**< a button was pressed or released */
    KeepAwake, /**< app asks to stay awake `value` ms from `time_ms`; capped at kSessionKeepAwakeMaxMs */
    Timer,     /**< the idle timer fired */
    Sleep,     /**< sleep asked now: HOLD_AB_LONG or the Sleep item in Home */
    PowerOff,  /**< display reported analog power off */
};

struct SessionEvent {
    SessionEventType type;
    uint32_t         time_ms; /**< caller's clock; wraps after 49 days, the module compares by difference */
    uint32_t         value;   /**< meaning depends on `type` */
};

enum class SessionAction : uint8_t {
    None = 0,
    Restore,   /**< deep sleep wake: read RTC slots, rebuild the background frame, then send Restored */
    ColdBoot,  /**< ignore RTC slots, open Home, then send Restored */
    ArmTimer,  /**< (re)start the idle timer for `delay_ms` */
    Save,      /**< stop the idle timer, write snapshots, draw the background frame with BEFORE_SLEEP */
    DeepSleep, /**< enter deep sleep */
};

struct SessionOutput {
    SessionAction action   = SessionAction::None;
    uint32_t      delay_ms = 0; /**< ArmTimer only */
};

/* ---- Session ---- */

/** State machine of one wake session. */
class Session {
  public:
    /**
     * @brief Reset the state to Boot.
     * @par Called from
     * Main task, once at boot.
     * @param idle_ms No activity for this long -> save and sleep.
     * @retval SessionError::InvalidArgument idle_ms is 0; the state is unchanged.
     */
    [[nodiscard]] SessionError init(uint32_t idle_ms) noexcept;

    /**
     * @brief Handle one event. An event that does not fit the phase gives SessionAction::None.
     * @par Called from
     * Main task, once per event.
     * @return Action to run, or SessionError::InvalidArgument if the event type is invalid.
     */
    [[nodiscard]] std::expected<SessionOutput, SessionError> handle(const SessionEvent &event) noexcept;

    /**
     * @brief Change the idle time; the next event uses it.
     * @par Called from
     * Main task, when the setting changes.
     * @param idle_ms 0 is ignored.
     */
    void set_idle(uint32_t idle_ms) noexcept;

    /** @brief Current phase. */
    [[nodiscard]] SessionPhase phase() const noexcept {
        return phase_;
    }

  private:
    [[nodiscard]] uint32_t      sleep_deadline() const noexcept;
    [[nodiscard]] SessionOutput arm_or_save(uint32_t now_ms) noexcept;

    SessionPhase phase_       = SessionPhase::Boot;
    bool         has_keep_    = false;
    uint32_t     idle_ms_     = 0;
    uint32_t     activity_ms_ = 0; /* time of the last activity (or of Restored) */
    uint32_t     keep_until_  = 0; /* end of the latest keep awake; valid when has_keep_ */
};

/* ---- RTC slot header ---- */

inline constexpr uint32_t kSlotMagic = 0x534B4E49u; /**< "INKS" in little endian */

/** Header at the start of every RTC slot; the payload follows it. */
struct SlotHeader {
    uint32_t magic;   /**< kSlotMagic */
    uint16_t version; /**< layout version of the payload, chosen by the owner module */
    uint16_t length;  /**< payload bytes */
    uint32_t crc;     /**< CRC of the payload */
};

/* WARN: the layout is stored in RTC memory; a change makes every old slot invalid. */
static_assert(std::is_trivially_copyable_v<SlotHeader> && std::is_standard_layout_v<SlotHeader>);
static_assert(sizeof(SlotHeader) == 12 && offsetof(SlotHeader, length) == 6 && offsetof(SlotHeader, crc) == 8);

/** CRC of `length` bytes; system passes the ROM CRC32, tests pass their own. */
using SlotCrc = uint32_t (*)(const uint8_t *data, size_t length);

/**
 * @brief Payload area of a slot: the bytes right after the header.
 * @par Called from
 * Main task.
 * @return Payload area; empty if the slot is not larger than the header.
 */
[[nodiscard]] std::span<uint8_t> slot_payload(std::span<uint8_t> slot) noexcept;
/** @brief Read-only variant of slot_payload(). */
[[nodiscard]] std::span<const uint8_t> slot_payload(std::span<const uint8_t> slot) noexcept;

/**
 * @brief Write the header for a payload already written into the slot.
 * @par Called from
 * Main task, before deep sleep.
 * @retval SessionError::InvalidArgument crc is nullptr or the payload does not fit the slot.
 */
[[nodiscard]] SessionError slot_seal(std::span<uint8_t> slot, uint16_t version, size_t length, SlotCrc crc) noexcept;

/**
 * @brief Check magic, version, length and CRC of a slot.
 * @par Called from
 * Main task, after a deep sleep wake.
 * @return Payload length; std::nullopt if the slot is invalid.
 */
[[nodiscard]] std::optional<size_t> slot_check(std::span<const uint8_t> slot, uint16_t version, SlotCrc crc) noexcept;

} // namespace ink
