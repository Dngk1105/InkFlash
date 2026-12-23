/* Design: docs/design/wake-session.md */
#include "ink_session.hpp"

#include <cstring>

namespace ink {
namespace {

/* True when time a is later than time b; works across the 32-bit wrap. */
bool is_after(uint32_t a, uint32_t b) noexcept {
    return static_cast<int32_t>(a - b) > 0;
}

} // namespace

/* ---- Session ---- */

SessionError Session::init(uint32_t idle_ms) noexcept {
    if (idle_ms == 0) { return SessionError::InvalidArgument; }
    *this    = Session{};
    idle_ms_ = idle_ms;
    return SessionError::Ok;
}

void Session::set_idle(uint32_t idle_ms) noexcept {
    if (idle_ms != 0) { idle_ms_ = idle_ms; }
}

/* Time the machine may sleep: idle_ms after the last activity, or the end of keep awake if later. */
uint32_t Session::sleep_deadline() const noexcept {
    const uint32_t idle_end = activity_ms_ + idle_ms_;
    if (has_keep_ && is_after(keep_until_, idle_end)) { return keep_until_; }
    return idle_end;
}

/* Arm the timer for the rest of the wait; time already past the deadline means save now. */
SessionOutput Session::arm_or_save(uint32_t now_ms) noexcept {
    const uint32_t deadline = sleep_deadline();
    if (!is_after(deadline, now_ms)) {
        phase_ = SessionPhase::Save;
        return {.action = SessionAction::Save, .delay_ms = 0};
    }
    return {.action = SessionAction::ArmTimer, .delay_ms = deadline - now_ms};
}

std::expected<SessionOutput, SessionError> Session::handle(const SessionEvent &event) noexcept {
    const uint32_t now = event.time_ms;
    switch (event.type) {
        case SessionEventType::Boot:
            if (phase_ != SessionPhase::Boot) { return SessionOutput{}; }
            phase_ = SessionPhase::Restore;
            return SessionOutput{.action = event.value != 0 ? SessionAction::Restore : SessionAction::ColdBoot};
        case SessionEventType::Restored:
            if (phase_ != SessionPhase::Restore) { return SessionOutput{}; }
            phase_       = SessionPhase::Active;
            activity_ms_ = now;
            return arm_or_save(now);
        case SessionEventType::Activity:
            if (phase_ != SessionPhase::Active) { return SessionOutput{}; }
            activity_ms_ = now;
            return arm_or_save(now);
        case SessionEventType::KeepAwake: {
            if (phase_ != SessionPhase::Active) { return SessionOutput{}; }
            const uint32_t ms  = event.value < kSessionKeepAwakeMaxMs ? event.value : kSessionKeepAwakeMaxMs;
            const uint32_t end = now + ms;
            if (!has_keep_ || is_after(end, keep_until_)) {
                keep_until_ = end;
                has_keep_   = true;
            }
            return arm_or_save(now);
        }
        case SessionEventType::Timer:
            if (phase_ != SessionPhase::Active) { return SessionOutput{}; } /* a timer that fired just before Sleep: already saving */
            return arm_or_save(now);
        case SessionEventType::Sleep:
            if (phase_ != SessionPhase::Active) { return SessionOutput{}; }
            phase_ = SessionPhase::Save;
            return SessionOutput{.action = SessionAction::Save};
        case SessionEventType::PowerOff:
            /* While Active, display also powers off after power_off_ms without a draw; only the one after Save counts. */
            if (phase_ != SessionPhase::Save) { return SessionOutput{}; }
            phase_ = SessionPhase::Sleep;
            return SessionOutput{.action = SessionAction::DeepSleep};
    }
    return std::unexpected(SessionError::InvalidArgument); /* type outside the enum; the state is unchanged */
}

/* ---- RTC slot header ---- */

std::span<uint8_t> slot_payload(std::span<uint8_t> slot) noexcept {
    if (slot.data() == nullptr || slot.size() <= sizeof(SlotHeader)) { return {}; }
    return slot.subspan(sizeof(SlotHeader));
}

std::span<const uint8_t> slot_payload(std::span<const uint8_t> slot) noexcept {
    if (slot.data() == nullptr || slot.size() <= sizeof(SlotHeader)) { return {}; }
    return slot.subspan(sizeof(SlotHeader));
}

SessionError slot_seal(std::span<uint8_t> slot, uint16_t version, size_t length, SlotCrc crc) noexcept {
    const std::span<uint8_t> payload = slot_payload(slot);
    if (payload.empty() || crc == nullptr) { return SessionError::InvalidArgument; }
    if (length > payload.size() || length > UINT16_MAX) { return SessionError::InvalidArgument; }
    const SlotHeader header = {
        .magic   = kSlotMagic,
        .version = version,
        .length  = static_cast<uint16_t>(length),
        .crc     = crc(payload.data(), length),
    };
    std::memcpy(slot.data(), &header, sizeof(header)); /* memcpy: the slot start may not be aligned for the header */
    return SessionError::Ok;
}

std::optional<size_t> slot_check(std::span<const uint8_t> slot, uint16_t version, SlotCrc crc) noexcept {
    const std::span<const uint8_t> payload = slot_payload(slot);
    if (payload.empty() || crc == nullptr) { return std::nullopt; }
    SlotHeader header;
    std::memcpy(&header, slot.data(), sizeof(header));
    if (header.magic != kSlotMagic || header.version != version) { return std::nullopt; }
    if (header.length > payload.size()) { return std::nullopt; }
    if (crc(payload.data(), header.length) != header.crc) { return std::nullopt; }
    return static_cast<size_t>(header.length);
}

} // namespace ink
