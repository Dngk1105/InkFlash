/* Design: docs/design/data-and-sync.md */
#pragma once

/*
 * LittleFS-backed StudyStorage implementation and system StudyClock adapter.
 * Uses fixed stack buffers and avoids heap allocation inside record codecs and
 * file framing paths.
 */
#include "ink_study.hpp"

#include "esp_err.h"

#include <cstddef>
#include <cstdint>
#include <ctime>
#include <span>

namespace ink {

/** Persistent StudyStorage backed by a LittleFS partition via ESP-IDF VFS. */
class LittleFsStorage final : public StudyStorage {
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
     * @brief Load framed ReviewRecord entries from /littlefs/reviews.bin.
     * @par Called from
     * StudySession::reload on the main task.
     * @param out Destination span receiving decoded records.
     * @return Number of valid review records written to out.
     */
    [[nodiscard]] size_t load_reviews(std::span<ReviewRecord> out) noexcept override;

    /**
     * @brief Append one CRC-protected ReviewRecord to /littlefs/reviews.bin and fsync it.
     * @par Called from
     * StudySession::rate before committing the in-memory state transition.
     * @param review Review record to encode and persist.
     * @retval true Record was written, flushed, fsynced, and closed successfully.
     * @retval false Storage is unmounted, encoding failed, or file I/O failed.
     */
    [[nodiscard]] bool append_review(const ReviewRecord &review) noexcept override;

  private:
    bool mounted_ = false;
};

/** StudyClock backed by wall-clock Unix time when trusted, else monotonic uptime seconds. */
class SystemStudyClock final : public StudyClock {
  public:
    static constexpr std::time_t kMinTrustedEpoch = 1700000000; /**< 2023-11-14T22:13:20Z */

    /**
     * @brief Return Unix seconds if wall time is trusted, otherwise uptime seconds since boot.
     * @par Called from
     * StudySession::reload and StudySession::rate.
     * @return Timestamp in seconds so scheduling advances even before SNTP sync.
     */
    [[nodiscard]] uint32_t now_seconds() const noexcept override;

    /**
     * @brief Report whether the system wall clock is at or past kMinTrustedEpoch.
     * @par Called from
     * StudySession::rate when tagging kRecordFlagClockUntrusted.
     * @retval true Wall clock is valid (time(nullptr) >= 1700000000).
     * @retval false Wall clock has not been synchronized; caller flags records untrusted.
     */
    [[nodiscard]] bool time_trusted() const noexcept override;
};

} // namespace ink
