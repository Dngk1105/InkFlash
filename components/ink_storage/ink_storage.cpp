/* Design: docs/design/data-and-sync.md */
#include "ink_storage.hpp"

#include "esp_littlefs.h"
#include "esp_log.h"
#include "ink_platform.h"

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <string_view>
#include <sys/stat.h>
#include <unistd.h>

namespace ink {
namespace {

constexpr const char *kTag          = "ink_storage";
constexpr const char *kDecksPath    = "/littlefs/decks.bin";
constexpr const char *kDecksTmpPath = "/littlefs/decks.bin.tmp";
constexpr const char *kCardsPath    = "/littlefs/cards.bin";
constexpr const char *kCardsTmpPath = "/littlefs/cards.bin.tmp";
constexpr const char *kReviewsPath  = "/littlefs/reviews.bin";

constexpr size_t kMaxDeckFrameBytes   = kRecordFrameOverhead + sizeof(DeckRecord);
constexpr size_t kMaxCardFrameBytes   = kRecordFrameOverhead + sizeof(CardRecord);
constexpr size_t kMaxReviewFrameBytes = kRecordFrameOverhead + sizeof(ReviewRecord);

constexpr uint32_t kSeedDeckId    = 1u;
constexpr uint32_t kSeedTimestamp = 1u;
constexpr uint32_t kSeedDeviceId  = 1u;

struct SeedCard {
    std::string_view front;
    std::string_view back;
};

constexpr std::string_view         kSeedDeckName = "Tiếng Anh cơ bản";
constexpr std::array<SeedCard, 12> kSeedCards{
    {
     {"ephemeral", "Phù du, ngắn ngủi"},
     {"resilient", "Kiên cường, bền bỉ"},
     {"lucid", "Rõ ràng, minh bạch"},
     {"serene", "Thanh bình, yên ả"},
     {"diligent", "Siêng năng, chăm chỉ"},
     {"ubiquitous", "Có mặt khắp nơi"},
     {"pragmatic", "Thực tế, thực dụng"},
     {"eloquent", "Hùng hồn, lưu loát"},
     {"candid", "Thẳng thắn, chân thật"},
     {"meticulous", "Tỉ mỉ, cẩn thận"},
     {"versatile", "Đa năng, linh hoạt"},
     {"coherent", "Mạch lạc, chặt chẽ"},
     }
};

[[nodiscard]] bool file_exists(const char *path) noexcept {
    struct stat st{};
    return ::stat(path, &st) == 0 && S_ISREG(st.st_mode);
}

[[nodiscard]] uint8_t copy_utf8(std::span<char> dst, std::string_view src) noexcept {
    const size_t n = std::min(dst.size(), src.size());
    std::fill(dst.begin(), dst.end(), '\0');
    if (n > 0u) { std::memcpy(dst.data(), src.data(), n); }
    return static_cast<uint8_t>(n);
}

[[nodiscard]] bool flush_and_sync(std::FILE *file) noexcept {
    if (std::fflush(file) != 0) { return false; }
    return ::fsync(fileno(file)) == 0;
}

template <size_t FrameBytes, typename EncodeAtFn>
[[nodiscard]] esp_err_t write_atomic_records(const char *path, const char *tmp_path, size_t count, EncodeAtFn encode_at) noexcept {
    std::FILE *file = std::fopen(tmp_path, "wb");
    if (file == nullptr) {
        ESP_LOGE(kTag, "open %s for write failed: errno=%d", tmp_path, errno);
        return ESP_FAIL;
    }

    std::array<uint8_t, FrameBytes> frame{};
    bool                            ok = true;
    for (size_t i = 0u; i < count; ++i) {
        const auto encoded = encode_at(i, std::span<uint8_t>{frame});
        if (!encoded.has_value()) {
            ESP_LOGE(kTag, "encode failed for %s index %zu: err=%u", path, i, static_cast<unsigned>(encoded.error()));
            ok = false;
            break;
        }
        if (std::fwrite(frame.data(), 1u, *encoded, file) != *encoded) {
            ESP_LOGE(kTag, "write %s failed: errno=%d", tmp_path, errno);
            ok = false;
            break;
        }
    }

    if (ok && !flush_and_sync(file)) {
        ESP_LOGE(kTag, "fsync %s failed: errno=%d", tmp_path, errno);
        ok = false;
    }

    if (std::fclose(file) != 0) {
        ESP_LOGE(kTag, "close %s failed: errno=%d", tmp_path, errno);
        ok = false;
    }

    if (!ok) {
        (void)std::remove(tmp_path);
        return ESP_FAIL;
    }

    if (std::rename(tmp_path, path) != 0) {
        ESP_LOGE(kTag, "rename %s -> %s failed: errno=%d", tmp_path, path, errno);
        (void)std::remove(tmp_path);
        return ESP_FAIL;
    }

    return ESP_OK;
}

template <size_t FrameBytes, typename RecordT, typename DecodeFn>
[[nodiscard]] size_t load_records(const char *path, std::span<RecordT> out, DecodeFn decode_fn) noexcept {
    if (out.empty()) { return 0u; }

    std::FILE *file = std::fopen(path, "rb");
    if (file == nullptr) {
        if (errno != ENOENT) { ESP_LOGW(kTag, "open %s for read failed: errno=%d", path, errno); }
        return 0u;
    }

    std::array<uint8_t, FrameBytes> frame{};
    size_t                          count = 0u;

    while (count < out.size()) {
        const size_t hdr_read = std::fread(frame.data(), 1u, kRecordHeaderBytes, file);
        if (hdr_read == 0u) {
            if (std::ferror(file) != 0) { ESP_LOGW(kTag, "read error on %s at record %zu", path, count); }
            break;
        }
        if (hdr_read < kRecordHeaderBytes) {
            ESP_LOGW(kTag, "truncated header in %s at record %zu (%zu/%zu bytes); keeping valid prefix", path, count, hdr_read,
                     kRecordHeaderBytes);
            break;
        }

        const auto frame_sz = record_frame_size(std::span<const uint8_t>{frame.data(), kRecordHeaderBytes});
        if (!frame_sz.has_value()) {
            ESP_LOGW(kTag, "bad frame header in %s at record %zu: err=%u; keeping valid prefix", path, count,
                     static_cast<unsigned>(frame_sz.error()));
            break;
        }
        if (*frame_sz > frame.size() || *frame_sz < kRecordFrameOverhead) {
            ESP_LOGW(kTag, "unexpected frame size %zu in %s at record %zu; keeping valid prefix", *frame_sz, path, count);
            break;
        }

        const size_t rest_len  = *frame_sz - kRecordHeaderBytes;
        const size_t rest_read = std::fread(frame.data() + kRecordHeaderBytes, 1u, rest_len, file);
        if (rest_read < rest_len) {
            ESP_LOGW(kTag, "truncated payload/crc in %s at record %zu (%zu/%zu bytes); keeping valid prefix", path, count, rest_read,
                     rest_len);
            break;
        }

        const auto decoded = decode_fn(std::span<const uint8_t>{frame.data(), *frame_sz});
        if (!decoded.has_value()) {
            ESP_LOGW(kTag, "corrupt record in %s at index %zu: err=%u; keeping valid prefix", path, count,
                     static_cast<unsigned>(decoded.error()));
            break;
        }

        out[count++] = *decoded;
    }

    (void)std::fclose(file);
    return count;
}

[[nodiscard]] esp_err_t seed_if_empty() noexcept {
    const bool has_decks = file_exists(kDecksPath);
    const bool has_cards = file_exists(kCardsPath);
    if (has_decks && has_cards) { return ESP_OK; }

    ESP_LOGI(kTag, "seeding default deck and %zu cards", kSeedCards.size());

    const esp_err_t deck_err =
        write_atomic_records<kMaxDeckFrameBytes>(kDecksPath, kDecksTmpPath, 1u, [](size_t, std::span<uint8_t> out) noexcept {
            DeckRecord deck{};
            deck.deck_id      = kSeedDeckId;
            deck.updated_at_s = kSeedTimestamp;
            deck.name_len     = copy_utf8(deck.name, kSeedDeckName);
            return encode_deck(deck, out);
        });
    if (deck_err != ESP_OK) { return deck_err; }

    return write_atomic_records<kMaxCardFrameBytes>(kCardsPath, kCardsTmpPath, kSeedCards.size(),
                                                    [](size_t i, std::span<uint8_t> out) noexcept {
                                                        CardRecord card{};
                                                        card.card_id      = static_cast<uint64_t>(i + 1u);
                                                        card.deck_id      = kSeedDeckId;
                                                        card.updated_at_s = kSeedTimestamp;
                                                        card.device_id    = kSeedDeviceId;
                                                        card.front_len    = copy_utf8(card.front, kSeedCards[i].front);
                                                        card.back_len     = copy_utf8(card.back, kSeedCards[i].back);
                                                        return encode_card(card, out);
                                                    });
}

} // namespace

/* ---- LittleFsStorage ---- */

esp_err_t LittleFsStorage::mount() noexcept {
    if (mounted_) { return ESP_OK; }

    esp_vfs_littlefs_conf_t conf{};
    conf.base_path              = kBasePath;
    conf.partition_label        = kPartitionLabel;
    conf.format_if_mount_failed = true;
    conf.read_only              = false;
    conf.dont_mount             = false;
    conf.grow_on_mount          = false;

    const esp_err_t err = esp_vfs_littlefs_register(&conf);
    if (err != ESP_OK) {
        ESP_LOGE(kTag, "esp_vfs_littlefs_register failed: %s", esp_err_to_name(err));
        return err;
    }

    mounted_ = true;

    size_t          total_bytes = 0u;
    size_t          used_bytes  = 0u;
    const esp_err_t info_err    = esp_littlefs_info(kPartitionLabel, &total_bytes, &used_bytes);
    if (info_err == ESP_OK) {
        ESP_LOGI(kTag, "mounted %s (%s): total=%zu used=%zu bytes", kBasePath, kPartitionLabel, total_bytes, used_bytes);
    } else {
        ESP_LOGW(kTag, "esp_littlefs_info failed: %s", esp_err_to_name(info_err));
    }

    const esp_err_t seed_err = seed_if_empty();
    if (seed_err != ESP_OK) {
        ESP_LOGE(kTag, "seed_if_empty failed: %s", esp_err_to_name(seed_err));
        return seed_err;
    }

    return ESP_OK;
}

void LittleFsStorage::unmount() noexcept {
    if (!mounted_) { return; }

    const esp_err_t err = esp_vfs_littlefs_unregister(kPartitionLabel);
    if (err != ESP_OK) { ESP_LOGW(kTag, "esp_vfs_littlefs_unregister failed: %s", esp_err_to_name(err)); }
    mounted_ = false;
}

bool LittleFsStorage::is_mounted() const noexcept {
    return mounted_;
}

size_t LittleFsStorage::load_decks(std::span<DeckRecord> out) noexcept {
    if (!mounted_) { return 0u; }
    return load_records<kMaxDeckFrameBytes>(kDecksPath, out, decode_deck);
}

size_t LittleFsStorage::load_cards(std::span<CardRecord> out) noexcept {
    if (!mounted_) { return 0u; }
    return load_records<kMaxCardFrameBytes>(kCardsPath, out, decode_card);
}

size_t LittleFsStorage::load_reviews(std::span<ReviewRecord> out) noexcept {
    if (!mounted_) { return 0u; }
    return load_records<kMaxReviewFrameBytes>(kReviewsPath, out, decode_review);
}

bool LittleFsStorage::append_review(const ReviewRecord &review) noexcept {
    if (!mounted_) { return false; }

    std::array<uint8_t, kMaxReviewFrameBytes> frame{};
    const auto                                encoded = encode_review(review, std::span<uint8_t>{frame});
    if (!encoded.has_value()) {
        ESP_LOGE(kTag, "encode_review failed: err=%u", static_cast<unsigned>(encoded.error()));
        return false;
    }

    std::FILE *file = std::fopen(kReviewsPath, "ab");
    if (file == nullptr) {
        ESP_LOGE(kTag, "open %s for append failed: errno=%d", kReviewsPath, errno);
        return false;
    }

    bool ok = std::fwrite(frame.data(), 1u, *encoded, file) == *encoded;
    if (!ok) { ESP_LOGE(kTag, "append %s failed: errno=%d", kReviewsPath, errno); }

    if (ok && !flush_and_sync(file)) {
        ESP_LOGE(kTag, "fsync %s failed: errno=%d", kReviewsPath, errno);
        ok = false;
    }

    if (std::fclose(file) != 0) {
        ESP_LOGE(kTag, "close %s failed: errno=%d", kReviewsPath, errno);
        ok = false;
    }

    return ok;
}

/* ---- SystemStudyClock ---- */

uint32_t SystemStudyClock::now_seconds() const noexcept {
    const std::time_t now = std::time(nullptr);
    if (now >= kMinTrustedEpoch) { return static_cast<uint32_t>(now); }
    return ink_platform_now_ms() / 1000u;
}

bool SystemStudyClock::time_trusted() const noexcept {
    return std::time(nullptr) >= kMinTrustedEpoch;
}

} // namespace ink
