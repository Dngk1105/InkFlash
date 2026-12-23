/* Design: docs/design/data-and-sync.md */
#include "ink_storage.hpp"

#include "esp_attr.h"
#include "esp_littlefs.h"
#include "esp_log.h"

#include <algorithm>
#include <array>
#include <cerrno>
#include <cstdio>
#include <cstring>
#include <expected>
#include <string_view>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

namespace ink {
namespace {

constexpr const char *kTag             = "ink_storage";
constexpr const char *kDecksPath       = "/littlefs/decks.bin";
constexpr const char *kDecksTmpPath    = "/littlefs/decks.bin.tmp";
constexpr const char *kCardsPath       = "/littlefs/cards.bin";
constexpr const char *kCardsTmpPath    = "/littlefs/cards.bin.tmp";
constexpr const char *kReviewsPath     = "/littlefs/reviews.bin";
constexpr const char *kClockPath       = "/littlefs/clock.bin";
constexpr const char *kClockTmpPath    = "/littlefs/clock.bin.tmp";
constexpr const char *kSettingsPath    = "/littlefs/settings.bin";
constexpr const char *kSettingsTmpPath = "/littlefs/settings.bin.tmp";

constexpr size_t kMaxDeckFrameBytes   = kRecordFrameOverhead + sizeof(DeckRecord);
constexpr size_t kMaxReviewFrameBytes = kRecordFrameOverhead + sizeof(ReviewRecord);

constexpr uint32_t kSeedTimestamp = 1u;
constexpr uint32_t kSeedDeviceId  = 1u;

/* Set while the system time is a guess from advance_to(). It lives in RTC memory without init, so it lasts as long as the
 * system time does: a reset that clears the RTC domain (power on) sends the time back to 0 and leaves random bytes here. */
constexpr uint32_t       kEstimatedMark = 0x45535431u;
RTC_NOINIT_ATTR uint32_t s_estimated_mark;

/* ---- Sample decks ---- */

struct SeedCard {
    CardKind         kind;
    std::string_view term;
    std::string_view detail;
    std::string_view body;
    std::string_view example;
    std::string_view note;
};

/* Index + 1 is the deck id; kSeedCards of kind Word go to the first deck, the others to the second. */
constexpr std::array<std::string_view, 2> kSeedDeckNames{"Tiếng Anh B2", "Thuật ngữ ESP32"};
/* clang-format off */
constexpr std::array<SeedCard, 28> kSeedCards{
    {
     {CardKind::Word, "ephemeral", "adj.  /ɪˈfemərəl/", "phù du, chóng tàn", "Fame in the digital age is often ephemeral.", "Chỉ điều kéo dài trong thời gian rất ngắn."},
     {CardKind::Word, "acknowledge\u00AD" "ment", "n.  /əkˈnɒlɪdʒmənt/", "sự thừa nhận; lời cảm ơn", "She nodded in acknowledgement of his help.", ""},
     {CardKind::Word, "reluctant", "adj.  /rɪˈlʌktənt/", "miễn cưỡng", "He was reluctant to leave so early.", ""},
     {CardKind::Word, "scrutiny", "n.  /ˈskruːtəni/", "sự xem xét kĩ", "The plan came under close scrutiny.", "Hay đi với under."},
     {CardKind::Word, "mitigate", "v.  /ˈmɪtɪɡeɪt/", "làm giảm nhẹ", "Trees help mitigate the heat in cities.", ""},
     {CardKind::Word, "resilient", "adj.  /rɪˈzɪliənt/", "mau hồi phục", "Children are often remarkably resilient.", ""},
     {CardKind::Word, "ambiguous", "adj.  /æmˈbɪɡjuəs/", "mơ hồ, nhiều nghĩa", "The last question was ambiguous.", ""},
     {CardKind::Word, "concise", "adj.  /kənˈsaɪs/", "ngắn gọn", "Keep your answer clear and concise.", ""},
     {CardKind::Word, "feasible", "adj.  /ˈfiːzəbl/", "khả thi", "Is it feasible to finish by Friday?", ""},
     {CardKind::Word, "obsolete", "adj.  /ˈɒbsəliːt/", "lỗi thời", "This connector is now obsolete.", ""},
     {CardKind::Word, "inevitable", "adj.  /ɪnˈevɪtəbl/", "không tránh được", "Some mistakes are inevitable.", ""},
     {CardKind::Word, "thorough", "adj.  /ˈθʌrə/", "kĩ lưỡng", "They made a thorough check of the board.", ""},
     {CardKind::Word, "extraordinary", "adj.  /ɪkˈstrɔːdnri/", "phi thường", "It was an extraordinary result.", ""},
     {CardKind::Word, "compromise", "n.  /ˈkɒmprəmaɪz/", "sự thoả hiệp", "Both sides reached a compromise.", ""},
     {CardKind::Word, "deliberate", "adj.  /dɪˈlɪbərət/", "có chủ ý", "It was a deliberate choice.", ""},
     {CardKind::Word, "adjacent", "adj.  /əˈdʒeɪsnt/", "liền kề", "The two rooms are adjacent.", ""},
     {CardKind::Word, "subtle", "adj.  /ˈsʌtl/", "tinh tế, khó thấy", "There is a subtle difference in tone.", ""},
     {CardKind::Word, "longevity", "n.  /lɒnˈdʒevəti/", "tuổi thọ", "Good sleep is linked to longevity.", ""},
     {CardKind::Word, "misunder\u00AD" "standing", "n.  /ˌmɪsʌndəˈstændɪŋ/", "sự hiểu lầm", "It was only a small misunderstanding.", ""},
     {CardKind::Word, "tentative", "adj.  /ˈtentətɪv/", "tạm thời, chưa chắc", "We set a tentative date for the trip.", ""},
     {CardKind::Concept, "Ghosting", "Vì sao xảy ra trên e-ink, khắc phục thế nào?", "Hạt mực không về hết vị trí cũ sau khi vẽ, nên hình trước còn in mờ lại trên màn.\nVẽ nhanh nhiều lần làm lệch điện tích tích lại. Pixel đổi càng nhiều thì vết mờ càng rõ.\nKhắc phục: vẽ lại toàn màn khi vết mờ vượt ngưỡng; giữa hai lần đó chỉ thêm mực, tránh xoá.", "Vì sao xảy ra trên e-ink?", ""},
     {CardKind::Concept, "Deep sleep", "Chip giữ lại gì khi ngủ sâu?", "RAM và PSRAM mất hết. Chỉ RTC memory còn dữ liệu, nên chip boot lại từ đầu khi thức.", "Chip giữ lại gì?", ""},
     {CardKind::Concept, "Debounce", "Vì sao phải lọc rung nút?", "Tiếp điểm nảy vài mili giây sau mỗi lần bấm, nên một lần bấm sinh ra nhiều edge.", "Vì sao phải lọc?", ""},
     {CardKind::Concept, "Mutex", "Khác gì với semaphore nhị phân?", "Mutex có chủ: task nào lấy thì task đó trả.\nMutex có priority inheritance, nên giảm được priority inversion.", "Khác gì semaphore?", ""},
     {CardKind::Concept, "DMA", "Lợi gì so với CPU chép dữ liệu?", "Ngoại vi tự đọc ghi RAM. CPU rảnh để làm việc khác hoặc ngủ.", "Lợi gì so với CPU?", ""},
     {CardKind::Concept, "Watchdog", "Dùng để làm gì?", "Phát hiện task treo: quá hạn mà không được feed thì in cảnh báo hoặc reset chip.", "Dùng để làm gì?", ""},
     {CardKind::Concept, "Pull-up", "Vì sao nút nối GND cần pull-up?", "Để chân ở mức cao khi nhả nút. Không có pull-up thì chân lơ lửng, đọc ra mức ngẫu nhiên.", "Vì sao nút cần?", ""},
     {CardKind::Concept, "ISR", "Tránh làm gì trong ISR?", "Không chờ, không cấp phát heap, không in log dài. Chỉ ghi nhận sự kiện rồi báo cho task.", "Tránh làm gì?", ""},
     }
};
/* clang-format on */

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

/* Next frame of the file. Empty at the end of the file and at the first bad frame: the records before it stay usable. */
template <size_t FrameBytes>
[[nodiscard]] std::span<const uint8_t> read_frame(std::FILE *file, const char *path, std::array<uint8_t, FrameBytes> &buffer) noexcept {
    const size_t header_read = std::fread(buffer.data(), 1u, kRecordHeaderBytes, file);
    if (header_read == 0u && std::ferror(file) == 0) { return {}; } /* end of file */
    if (header_read < kRecordHeaderBytes) {
        ESP_LOGW(kTag, "%s: truncated header; keeping valid prefix", path);
        return {};
    }
    const auto frame_bytes = record_frame_size(std::span<const uint8_t>{buffer}.first(kRecordHeaderBytes));
    if (!frame_bytes.has_value() || *frame_bytes > buffer.size() || *frame_bytes < kRecordFrameOverhead) {
        ESP_LOGW(kTag, "%s: bad frame header; keeping valid prefix", path);
        return {};
    }
    const size_t rest = *frame_bytes - kRecordHeaderBytes;
    if (std::fread(buffer.data() + kRecordHeaderBytes, 1u, rest, file) < rest) {
        ESP_LOGW(kTag, "%s: truncated payload; keeping valid prefix", path);
        return {};
    }
    return std::span<const uint8_t>{buffer}.first(*frame_bytes);
}

/* Hand each valid record of the file to on_record until it returns false. */
template <size_t FrameBytes, typename DecodeFn, typename OnRecord>
void for_each_record(const char *path, DecodeFn decode, OnRecord on_record) noexcept {
    std::FILE *file = std::fopen(path, "rb");
    if (file == nullptr) {
        if (errno != ENOENT) { ESP_LOGW(kTag, "open %s for read failed: errno=%d", path, errno); }
        return;
    }

    std::array<uint8_t, FrameBytes> buffer{};
    for (auto frame = read_frame(file, path, buffer); !frame.empty(); frame = read_frame(file, path, buffer)) {
        const auto record = decode(frame);
        if (!record.has_value()) {
            ESP_LOGW(kTag, "%s: corrupt record, err=%u; keeping valid prefix", path, static_cast<unsigned>(record.error()));
            break;
        }
        if (!on_record(*record)) { break; }
    }
    (void)std::fclose(file);
}

template <size_t FrameBytes, typename RecordT, typename DecodeFn>
[[nodiscard]] size_t load_records(const char *path, std::span<RecordT> out, DecodeFn decode) noexcept {
    size_t count = 0u;
    if (out.empty()) { return count; }
    for_each_record<FrameBytes>(path, decode, [&](const RecordT &record) {
        out[count++] = record;
        return count < out.size();
    });
    return count;
}

/* ---- Cards ---- */

/* One card frame. In PSRAM and static: with the decoded card it would fill most of a task stack. Main task only. */
EXT_RAM_BSS_ATTR std::array<uint8_t, kCardFrameMaxBytes> s_card_frame;

/* Hand each valid card of the file to on_card until it returns false. */
template <typename OnCard> void for_each_card(OnCard on_card) noexcept {
    std::FILE *file = std::fopen(kCardsPath, "rb");
    if (file == nullptr) {
        if (errno != ENOENT) { ESP_LOGW(kTag, "open %s for read failed: errno=%d", kCardsPath, errno); }
        return;
    }
    for (auto frame = read_frame(file, kCardsPath, s_card_frame); !frame.empty(); frame = read_frame(file, kCardsPath, s_card_frame)) {
        const auto card = decode_card(frame);
        if (!card.has_value()) {
            ESP_LOGW(kTag, "%s: corrupt card, err=%u; keeping valid prefix", kCardsPath, static_cast<unsigned>(card.error()));
            break;
        }
        if (!on_card(*card)) { break; }
    }
    (void)std::fclose(file);
}

[[nodiscard]] bool append_card(std::FILE *file, const CardRecord &card) noexcept {
    const auto encoded = encode_card(card, s_card_frame);
    return encoded.has_value() && std::fwrite(s_card_frame.data(), 1u, *encoded, file) == *encoded;
}

/* Write a new cards file next to the old one and swap them; `write_all(file)` returns false on failure. */
template <typename WriteAll> [[nodiscard]] esp_err_t replace_cards(WriteAll write_all) noexcept {
    std::FILE *file = std::fopen(kCardsTmpPath, "wb");
    if (file == nullptr) {
        ESP_LOGE(kTag, "open %s for write failed: errno=%d", kCardsTmpPath, errno);
        return ESP_FAIL;
    }
    bool ok = write_all(file) && flush_and_sync(file);
    ok      = std::fclose(file) == 0 && ok;
    ok      = ok && std::rename(kCardsTmpPath, kCardsPath) == 0;
    if (ok) { return ESP_OK; }
    ESP_LOGE(kTag, "write %s failed: errno=%d", kCardsPath, errno);
    (void)std::remove(kCardsTmpPath);
    return ESP_FAIL;
}

/* Version of the first card frame; 0 when there is none. */
[[nodiscard]] uint16_t cards_version() noexcept {
    std::FILE *file = std::fopen(kCardsPath, "rb");
    if (file == nullptr) { return 0u; }
    std::array<uint8_t, kRecordHeaderBytes> header{};
    const size_t                            read = std::fread(header.data(), 1u, header.size(), file);
    (void)std::fclose(file);
    return read == header.size() ? static_cast<uint16_t>(header[4] | (header[5] << 8)) : uint16_t{0};
}

/* Rewrite cards of older firmware once. The old file stays until the new one is complete, so a power cut loses nothing.
 * The old frames are read through a second handle; s_card_frame is free again whenever append_card() runs. */
[[nodiscard]] esp_err_t upgrade_cards() noexcept {
    if (cards_version() != kRecordVersion) { return ESP_OK; }
    ESP_LOGI(kTag, "upgrading %s to card version %u", kCardsPath, static_cast<unsigned>(kCardRecordVersion));
    return replace_cards([](std::FILE *out) noexcept {
        bool ok = true;
        for_each_card([&](const CardRecord &card) { return ok = append_card(out, card); });
        return ok;
    });
}

[[nodiscard]] esp_err_t write_decks(size_t count) noexcept {
    return write_atomic_records<kMaxDeckFrameBytes>(kDecksPath, kDecksTmpPath, count, [](size_t i, std::span<uint8_t> out) noexcept {
        DeckRecord deck{};
        deck.deck_id      = static_cast<uint32_t>(i + 1u);
        deck.updated_at_s = kSeedTimestamp;
        deck.name_len     = copy_utf8(deck.name, kSeedDeckNames[i]);
        return encode_deck(deck, out);
    });
}

[[nodiscard]] bool write_seed_cards(std::FILE *file) noexcept {
    for (size_t i = 0u; i < kSeedCards.size(); ++i) {
        const SeedCard &seed = kSeedCards[i];
        CardRecord      card{};
        card.card_id      = static_cast<uint64_t>(i + 1u);
        card.deck_id      = seed.kind == CardKind::Word ? 1u : 2u;
        card.updated_at_s = kSeedTimestamp;
        card.device_id    = kSeedDeviceId;
        card.kind         = seed.kind;
        if (!card_set_texts(card, {seed.term, seed.detail, seed.body, seed.example, seed.note}) || !append_card(file, card)) {
            return false;
        }
    }
    return true;
}

/* Only a storage that never had decks gets the samples; after an erase the files exist and are empty. */
[[nodiscard]] esp_err_t seed_if_new() noexcept {
    if (file_exists(kDecksPath) && file_exists(kCardsPath)) { return ESP_OK; }
    ESP_LOGI(kTag, "seeding %zu decks and %zu cards", kSeedDeckNames.size(), kSeedCards.size());
    const esp_err_t error = write_decks(kSeedDeckNames.size());
    return error != ESP_OK ? error : replace_cards(write_seed_cards);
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

    const esp_err_t seed_err = seed_if_new();
    if (seed_err != ESP_OK) {
        ESP_LOGE(kTag, "seed_if_new failed: %s", esp_err_to_name(seed_err));
        return seed_err;
    }

    /* Not fatal: cards of version 1 are read as they are. */
    if (upgrade_cards() != ESP_OK) { ESP_LOGE(kTag, "cards not upgraded; trying again at the next boot"); }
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
    size_t count = 0u;
    if (out.empty()) { return count; }
    for_each_card([&](const CardRecord &card) {
        out[count++] = card;
        return count < out.size();
    });
    return count;
}

void LittleFsStorage::for_each_review(ReviewCallback on_review, void *context) noexcept {
    if (!mounted_) { return; }
    for_each_record<kMaxReviewFrameBytes>(kReviewsPath, decode_review, [&](const ReviewRecord &review) {
        on_review(context, review);
        return true;
    });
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

/* clock.bin: the time, then its complement as a check. */
uint32_t LittleFsStorage::load_last_time() noexcept {
    std::FILE *file = mounted_ ? std::fopen(kClockPath, "rb") : nullptr;
    if (file == nullptr) { return 0u; }
    std::array<uint32_t, 2> words{};
    const size_t            read = std::fread(words.data(), sizeof(uint32_t), words.size(), file);
    (void)std::fclose(file);
    return (read == words.size() && words[1] == ~words[0]) ? words[0] : 0u;
}

bool LittleFsStorage::save_last_time(uint32_t now_s) noexcept {
    if (!mounted_) { return false; }
    const std::array<uint32_t, 2> words{now_s, ~now_s};
    const auto                    encode = [&](size_t, std::span<uint8_t> out) noexcept -> std::expected<size_t, RecordError> {
        std::memcpy(out.data(), words.data(), sizeof(words));
        return sizeof(words);
    };
    return write_atomic_records<sizeof(words)>(kClockPath, kClockTmpPath, 1u, encode) == ESP_OK;
}

/* ---- Settings, erase, space ---- */

bool LittleFsStorage::load_settings(std::span<uint8_t> out) noexcept {
    std::FILE *file = mounted_ ? std::fopen(kSettingsPath, "rb") : nullptr;
    if (file == nullptr) { return false; }
    const size_t read = std::fread(out.data(), 1u, out.size(), file);
    (void)std::fclose(file);
    return read == out.size();
}

bool LittleFsStorage::save_settings(std::span<const uint8_t> bytes) noexcept {
    if (!mounted_ || bytes.size() > kSettingsBytes) { return false; }
    const auto encode = [&](size_t, std::span<uint8_t> out) noexcept -> std::expected<size_t, RecordError> {
        std::ranges::copy(bytes, out.begin());
        return bytes.size();
    };
    return write_atomic_records<kSettingsBytes>(kSettingsPath, kSettingsTmpPath, 1u, encode) == ESP_OK;
}

/* Decks first: cards and reviews without a deck are not shown, so a power cut in between leaves no half-erased deck. */
bool LittleFsStorage::erase_study_data() noexcept {
    if (!mounted_) { return false; }
    if (write_decks(0u) != ESP_OK) { return false; }
    if (replace_cards([](std::FILE *) noexcept { return true; }) != ESP_OK) { return false; }
    return std::remove(kReviewsPath) == 0 || errno == ENOENT;
}

uint8_t LittleFsStorage::free_percent() const noexcept {
    size_t total_bytes = 0u;
    size_t used_bytes  = 0u;
    if (!mounted_ || esp_littlefs_info(kPartitionLabel, &total_bytes, &used_bytes) != ESP_OK || total_bytes == 0u) { return 0u; }
    return static_cast<uint8_t>((total_bytes - std::min(used_bytes, total_bytes)) * 100u / total_bytes);
}

/* ---- SystemStudyClock ---- */

uint32_t SystemStudyClock::now_seconds() const noexcept {
    return static_cast<uint32_t>(std::time(nullptr));
}

/* EXTEND(storage): code that sets the real time (USB, SNTP) must clear s_estimated_mark. */
void SystemStudyClock::advance_to(uint32_t now_s) noexcept {
    const timeval now{.tv_sec = static_cast<std::time_t>(now_s), .tv_usec = 0};
    if (::settimeofday(&now, nullptr) != 0) {
        ESP_LOGE(kTag, "settimeofday failed: errno=%d", errno);
        return;
    }
    s_estimated_mark = kEstimatedMark;
    ESP_LOGW(kTag, "clock lost its time: continue from the latest known time (%lu s)", static_cast<unsigned long>(now_s));
}

bool SystemStudyClock::time_trusted() const noexcept {
    return s_estimated_mark != kEstimatedMark && std::time(nullptr) >= kMinTrustedEpoch;
}

} // namespace ink
