/* Design: docs/design/data-and-sync.md */
#pragma once

/*
 * LittleFS-backed StudyStorage implementation and system StudyClock adapter.
 * Uses fixed stack buffers and avoids heap allocation inside record codecs and
 * file framing paths.
 */
#include "ink_settings.hpp"
#include "ink_study.hpp"

#include "esp_err.h"

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <span>

namespace ink {

/** Persistent StudyStorage and SettingsStorage backed by a LittleFS partition via ESP-IDF VFS. */
class LittleFsStorage final : public StudyStorage, public SettingsStorage {
  public:
    static constexpr const char *kBasePath       = "/littlefs";
    static constexpr const char *kPartitionLabel = "storage";

    /**
     * @brief Register and mount the LittleFS partition, seeding default data if empty.
     * @par Called from
     * Main task during boot before StudySession::reload.
     * @retval ESP_OK Partition mounted and required seed files are present.
     * @retval ESP_ERR_NOT_FOUND Storage partition label does not exist in partition table.
     * @retval ESP_ERR_INVALID_STATE Partition is already mounted or encrypted.
     * @retval ESP_FAIL Mount, format, or initial seed write failed.
     */
    [[nodiscard]] esp_err_t mount() noexcept;

    /**
     * @brief Unmount and unregister the LittleFS partition if currently mounted.
     * @par Called from
     * Shutdown paths or host/integration teardown.
     */
    void unmount() noexcept;

    /**
     * @brief Report whether the LittleFS partition is currently mounted.
     * @par Called from
     * Main task or diagnostics.
     * @retval true Filesystem is mounted and ready for I/O.
     * @retval false Filesystem is not mounted.
     */
    [[nodiscard]] bool is_mounted() const noexcept;

    /**
     * @brief Load framed DeckRecord entries from /littlefs/decks.bin.
     * @par Called from
     * StudySession::reload on the main task.
     * @param out Destination span receiving decoded records.
     * @return Number of valid deck records written to out.
     */
    [[nodiscard]] size_t load_decks(std::span<DeckRecord> out) noexcept override;

    /**
     * @brief Load framed CardRecord entries from /littlefs/cards.bin.
     * @par Called from
     * StudySession::reload on the main task.
     * @param out Destination span receiving decoded records.
     * @return Number of valid card records written to out.
     */
    [[nodiscard]] size_t load_cards(std::span<CardRecord> out) noexcept override;

    /**
     * @brief Read every framed ReviewRecord of /littlefs/reviews.bin, up to the first bad frame.
     * @par Called from
     * StudySession::reload on the main task.
     */
    void for_each_review(ReviewCallback on_review, void *context) noexcept override;

    /**
     * @brief Append one CRC-protected ReviewRecord to /littlefs/reviews.bin and fsync it.
     * @par Called from
     * StudySession::rate before committing the in-memory state transition.
     * @param review Review record to encode and persist.
     * @retval true Record was written, flushed, fsynced, and closed successfully.
     * @retval false Storage is unmounted, encoding failed, or file I/O failed.
     */
    [[nodiscard]] bool append_review(const ReviewRecord &review) noexcept override;

    /**
     * @brief Load the time of /littlefs/clock.bin.
     * @par Called from
     * StudySession::reload on the main task.
     * @return Time in seconds, or 0 if the file is missing or damaged.
     */
    [[nodiscard]] uint32_t load_last_time() noexcept override;

    /**
     * @brief Replace /littlefs/clock.bin atomically.
     * @par Called from
     * StudySession::reload on the main task.
     * @retval true Time was written, fsynced and renamed into place.
     * @retval false Storage is unmounted or file I/O failed; the old file is kept.
     */
    [[nodiscard]] bool save_last_time(uint32_t now_s) noexcept override;

    /** @brief Read /littlefs/settings.bin. @par Called from SettingsStore::load(). */
    [[nodiscard]] bool load_settings(std::span<uint8_t> out) noexcept override;

    /** @brief Replace /littlefs/settings.bin. @par Called from SettingsStore::save(). */
    [[nodiscard]] bool save_settings(std::span<const uint8_t> bytes) noexcept override;

    /**
     * @brief Delete every deck, card and review; settings and the clock stay.
     * @par Called from
     * Main task (Settings app). Reload the study session afterwards.
     * @return False if a file could not be written; what was erased stays erased.
     */
    [[nodiscard]] bool erase_study_data() noexcept;

    /** @brief Free space of the partition, percent; 0 when not mounted. @par Called from Main task. */
    [[nodiscard]] uint8_t free_percent() const noexcept;

  private:
    bool mounted_ = false;
};

/** StudyClock backed by the system time, which the RTC timer keeps through deep sleep and every reset except power on. */
class SystemStudyClock final : public StudyClock {
  public:
    static constexpr std::time_t kMinTrustedEpoch = 1700000000; /**< 2023-11-14T22:13:20Z */

    /**
     * @brief Return the system time; it counts from 0 at power on until something sets it.
     * @par Called from
     * StudySession::reload and StudySession::rate.
     * @return Timestamp in seconds so scheduling advances even before the real time is known.
     */
    [[nodiscard]] uint32_t now_seconds() const noexcept override;

    /**
     * @brief Set the system time to a guess after power loss; time_trusted() stays false until the next power on.
     * @par Called from
     * StudySession::reload on the main task.
     * @param now_s Latest time known to have passed, in seconds.
     */
    void advance_to(uint32_t now_s) noexcept override;

    /**
     * @brief Report whether the system time was set to a real time (at or past kMinTrustedEpoch, not from advance_to()).
     * @par Called from
     * StudySession::rate when tagging kRecordFlagClockUntrusted.
     * @retval true System time is a real time.
     * @retval false System time was never set or is a guess; caller flags records untrusted.
     */
    [[nodiscard]] bool time_trusted() const noexcept override;
};

} // namespace ink
