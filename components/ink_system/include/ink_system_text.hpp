/* Design: docs/design/app-framework.md */
#pragma once

/*
 * Views take `const char *`, so text built at run time ("3 / 20") must live somewhere until the frame is drawn. A TextPool is
 * that place: a fixed buffer, filled again for every frame. No heap.
 */
#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <string_view>

namespace ink {

/** Strings of one frame, one after the other in `Bytes` bytes. A string that no longer fits is cut at a character. */
template <size_t Bytes> class TextPool {
  public:
    /** @brief Forget every string; pointers given out before become invalid. */
    void clear() noexcept {
        used_ = 0;
    }

    /** @brief Copy `text` and terminate it. */
    [[nodiscard]] const char *copy(std::string_view text) noexcept {
        char        *start = start_string();
        const size_t count = fitting(text);
        std::ranges::copy(text.substr(0, count), start);
        return finish_string(count);
    }

    /** @brief Format as std::snprintf(). */
    [[nodiscard, gnu::format(printf, 2, 3)]] const char *print(const char *format, ...) noexcept {
        char   *start = start_string();
        va_list arguments;
        va_start(arguments, format);
        const int length = std::vsnprintf(start, bytes_.size() - used_, format, arguments);
        va_end(arguments);
        if (length < 0) { return finish_string(0); }
        const size_t room = bytes_.size() - used_ - 1;
        return finish_string(static_cast<size_t>(length) <= room ? static_cast<size_t>(length) : without_broken_end(start, room));
    }

  private:
    /* Where the next string starts; a full pool gives an empty string at its last byte. */
    [[nodiscard]] char *start_string() noexcept {
        used_ = std::min(used_, bytes_.size() - 1);
        return bytes_.data() + used_;
    }

    [[nodiscard]] const char *finish_string(size_t length) noexcept {
        char *start   = bytes_.data() + used_;
        start[length] = '\0';
        used_ += length + 1;
        return start;
    }

    [[nodiscard]] size_t fitting(std::string_view text) const noexcept {
        const size_t room = bytes_.size() - used_ - 1;
        return text.size() <= room ? text.size() : whole_characters(text, room);
    }

    /* The most bytes up to `limit`, below the size of `text`, that do not end inside a UTF-8 character. */
    [[nodiscard]] static size_t whole_characters(std::string_view text, size_t limit) noexcept {
        while (limit > 0 && (static_cast<uint8_t>(text[limit]) & 0xC0) == 0x80) { limit--; }
        return limit;
    }

    /* Same for text that vsnprintf already cut: drop a last character that is not complete. */
    [[nodiscard]] static size_t without_broken_end(const char *text, size_t length) noexcept {
        size_t lead = length;
        while (lead > 0 && (static_cast<uint8_t>(text[lead - 1]) & 0xC0) == 0x80) { lead--; }
        if (lead == 0) { return 0; }
        const uint8_t first = static_cast<uint8_t>(text[lead - 1]);
        const size_t  bytes = first < 0x80 ? 1 : first < 0xE0 ? 2 : first < 0xF0 ? 3 : 4;
        return lead - 1 + bytes == length ? length : lead - 1;
    }

    std::array<char, Bytes> bytes_{};
    size_t                  used_ = 0;
};

} // namespace ink
