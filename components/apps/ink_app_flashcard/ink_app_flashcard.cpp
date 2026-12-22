/* Design: docs/design/app-framework.md */
#include "ink_app_flashcard.hpp"

#include "esp_attr.h"
#include "esp_log.h"
#include "ink_display_frame.h"
#include "ink_fsrs.hpp"
#include "ink_record.hpp"
#include "ink_system_app.hpp"
#include "ink_system_frame.hpp"
#include "ink_ui.h"
#include "ink_ui.hpp"
#include "sdkconfig.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <optional>
#include <span>

namespace ink {
namespace {

constexpr const char *TAG = "ink_app_flashcard";

/* ---- Layout constants (240 x 416 portrait, system bar at y = 384..415) ---- */

constexpr int16_t kBarHeight          = 32;
constexpr int16_t kHeaderHeight       = 32;
constexpr int16_t kPaddingX           = 8;
constexpr uint8_t kRatingCount        = 4;
constexpr uint8_t kDefaultRatingIndex = 2; /* Good (third rating label) */

constexpr std::array<const char *, kRatingCount> s_rating_labels{"Lại", "Khó", "Tốt", "Dễ"};
constexpr std::array<FsrsRating, kRatingCount>   s_rating_values{
    FsrsRating::Again,
    FsrsRating::Hard,
    FsrsRating::Good,
    FsrsRating::Easy,
};

/* ---- Scenes and RTC state ---- */

enum : uint8_t {
    SCENE_DECK_LIST = 0, /* root scene; state: DeckListState */
    SCENE_CARD_FRONT,    /* prompt side; state: CardSceneState */
    SCENE_CARD_BACK,     /* answer side + ratings; state: CardSceneState */
    SCENE_COUNT,
};

/* WARN: stored in RTC memory; plain numbers, <= kSceneStateBytes. */
struct DeckListState {
    uint8_t selected;
};

/* WARN: stored in RTC memory; plain numbers, <= kSceneStateBytes. */
struct CardSceneState {
    uint8_t deck_index;
    uint8_t rating_index;
};

static_assert(sizeof(DeckListState) <= kSceneStateBytes);
static_assert(sizeof(CardSceneState) <= kSceneStateBytes);

/* ---- Keymap tables ---- */

/* A PRESS prev, B PRESS next, B HOLD select, A HOLD back. */
constexpr ink_keymap_table_t s_app_table = {
    .count = 4,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_PREV},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_NEXT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_BACK},
                  },
};

/* On card front, a quick B press flips the card immediately. BACK remains reachable via A HOLD. */
constexpr ink_keymap_table_t s_card_front_table = {
    .count = 3,
    .entries =
        {
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_SELECT},
                  {.gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_HOLD},
             .command = INK_KEYMAP_COMMAND_BACK},
                  },
};

/* ---- Study session ---- */

#if !CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY
#error "EXT_RAM_BSS_ATTR is empty without CONFIG_SPIRAM_ALLOW_BSS_SEG_EXTERNAL_MEMORY: delete sdkconfig to load sdkconfig.defaults"
#endif

/* WARN: in PSRAM: only the CPU may use it, never DMA or an ISR. */
EXT_RAM_BSS_ATTR constinit std::optional<StudySession> s_session;

/* ---- Text helpers ---- */

template <size_t N> void copy_bounded(const std::array<char, N> &src, uint8_t len, std::array<char, N + 1> &dst) noexcept {
    const size_t n = std::min<size_t>(len, N);
    if (n > 0) { std::memcpy(dst.data(), src.data(), n); }
    dst[n] = '\0';
}

const char *label_of(ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_PREV:
            return "Prev";
        case INK_KEYMAP_COMMAND_NEXT:
            return "Next";
        case INK_KEYMAP_COMMAND_SELECT:
            return "Select";
        case INK_KEYMAP_COMMAND_BACK:
            return "Back";
        default:
            return "";
    }
}

void draw_centered_text(Canvas &canvas, ink_ui_rect_t outer, const char *text, const ink_ui_text_style_t &style,
                        ink_ui_paint_t paint) noexcept {
    const ink_ui_size_t measured = canvas.text_measure(text, outer.width, style);
    const ink_ui_rect_t box =
        rect_align(outer, {outer.width, std::min(measured.height, outer.height)}, INK_UI_ALIGN_CENTER, INK_UI_ALIGN_CENTER);
    canvas.text_draw(box, text, style, paint);
}

void draw_header(Canvas &canvas, ink_ui_rect_t bounds, const char *title, uint16_t due) noexcept {
    constexpr ink_ui_text_style_t title_style = {
        .font      = &ink_ui_font_unifont_vi_16,
        .align     = INK_UI_ALIGN_START,
        .max_lines = 1,
        .line_gap  = 0,
    };
    constexpr ink_ui_text_style_t count_style = {
        .font      = &ink_ui_font_tiny5_8,
        .align     = INK_UI_ALIGN_END,
        .max_lines = 1,
        .line_gap  = 0,
    };

    const int16_t count_w = 96;
    const int16_t title_w = static_cast<int16_t>(bounds.width - kPaddingX * 2 - count_w - 4);
    canvas.text_draw({kPaddingX, 8, title_w, 20}, title, title_style, INK_UI_PAINT_BLACK);

    std::array<char, 24> count_buf{};
    if (due > 0) {
        std::snprintf(count_buf.data(), count_buf.size(), "Còn %u thẻ", static_cast<unsigned>(due));
    } else {
        std::snprintf(count_buf.data(), count_buf.size(), "Xong");
    }
    canvas.text_draw({static_cast<int16_t>(bounds.width - kPaddingX - count_w), 10, count_w, 16}, count_buf.data(), count_style,
                     INK_UI_PAINT_BLACK);
    canvas.line(0, kHeaderHeight, static_cast<int16_t>(bounds.width - 1), kHeaderHeight, 1, INK_UI_PAINT_BLACK);
}

const char *deck_title_at(uint8_t deck_index, std::array<char, kDeckNameMaxBytes + 1> &buf) noexcept {
    if (s_session.has_value()) {
        if (const DeckRecord *deck = s_session->deck_at(deck_index); deck != nullptr) {
            copy_bounded(deck->name, deck->name_len, buf);
            return buf.data();
        }
    }
    return "Flashcard";
}

/* ---- App and scenes ---- */

class FlashcardApp;

class DeckListScene final : public SceneOf<DeckListState> {
  public:
    constexpr explicit DeckListScene(FlashcardApp &app) noexcept : app_(app) {
    }

  private:
    void enter(DeckListState &state, bool restored) noexcept override;
    bool command(DeckListState &state, ink_keymap_command_t command) noexcept override;
    void draw(const DeckListState &state) const noexcept override;

    FlashcardApp &app_;
};

class CardFrontScene final : public SceneOf<CardSceneState> {
  public:
    constexpr explicit CardFrontScene(FlashcardApp &app) noexcept : SceneOf(&s_card_front_table), app_(app) {
    }

  private:
    void enter(CardSceneState &state, bool restored) noexcept override;
    bool command(CardSceneState &state, ink_keymap_command_t command) noexcept override;
    void draw(const CardSceneState &state) const noexcept override;

    FlashcardApp &app_;
};

class CardBackScene final : public SceneOf<CardSceneState> {
  public:
    constexpr explicit CardBackScene(FlashcardApp &app) noexcept : app_(app) {
    }

  private:
    void enter(CardSceneState &state, bool restored) noexcept override;
    bool command(CardSceneState &state, ink_keymap_command_t command) noexcept override;
    void draw(const CardSceneState &state) const noexcept override;

    FlashcardApp &app_;
};

class FlashcardApp final : public App {
  public:
    constexpr FlashcardApp() noexcept : App("Flashcard", s_app_table, true), deck_list_(*this), card_front_(*this), card_back_(*this) {
    }

    esp_err_t start(std::span<const uint8_t> snapshot) noexcept override;
    void      save(std::span<uint8_t> snapshot) const noexcept override;

    [[nodiscard]] std::span<Scene *const> scenes() const noexcept override {
        return scenes_;
    }

    [[nodiscard]] const char *command_label(ink_keymap_command_t command) const noexcept override {
        return label_of(command);
    }

    void submit_deck_list(const DeckListState &state, ink_display_intent_t intent) noexcept;
    void submit_card_front(const CardSceneState &state, ink_display_intent_t intent) noexcept;
    void submit_card_back(const CardSceneState &state, ink_display_intent_t intent) noexcept;

  private:
    ink_ui_canvas_t                       canvas_{}; /* WARN: must not move after start(); the app is static */
    DeckListScene                         deck_list_;
    CardFrontScene                        card_front_;
    CardBackScene                         card_back_;
    std::array<Scene *const, SCENE_COUNT> scenes_{&deck_list_, &card_front_, &card_back_};
};

/* ---- FlashcardApp ---- */

esp_err_t FlashcardApp::start(std::span<const uint8_t> snapshot) noexcept {
    ink_display_frame_info_t info;
    const esp_err_t          error = ink_display_frame_info(&info);
    if (error != ESP_OK) { return error; }
    if (Canvas(canvas_).init(info, INK_UI_ROTATION_0) != INK_UI_OK) { return ESP_ERR_NOT_SUPPORTED; }

    if (s_session.has_value()) {
        s_session->reload();
        if (snapshot.size() >= sizeof(StudySnapshot)) {
            StudySnapshot snap{};
            std::memcpy(&snap, snapshot.data(), sizeof(snap));
            if (snap.deck_id != 0) {
                if (!s_session->restore_snapshot(snap)) {
                    ESP_LOGW(TAG, "restore deck %lu failed", static_cast<unsigned long>(snap.deck_id));
                }
            }
        }
    }
    return ESP_OK;
}

void FlashcardApp::save(std::span<uint8_t> snapshot) const noexcept {
    if (!s_session.has_value() || snapshot.size() < sizeof(StudySnapshot)) { return; }
    const StudySnapshot snap = s_session->export_snapshot();
    std::memcpy(snapshot.data(), &snap, sizeof(snap));
}

void FlashcardApp::submit_deck_list(const DeckListState &state, ink_display_intent_t intent) noexcept {
    draw_frame(canvas_, TAG, intent, 0, [&] {
        Canvas              canvas(canvas_);
        const ink_ui_rect_t bounds = canvas.bounds();
        canvas.fill(bounds, 0, INK_UI_PAINT_WHITE);

        const uint16_t total_due = s_session.has_value() ? s_session->total_due_count() : 0;
        draw_header(canvas, bounds, "Flashcard", total_due);

        const size_t count = s_session.has_value() ? s_session->deck_count() : 0;
        if (count == 0) {
            constexpr ink_ui_text_style_t empty_style = {
                .font      = &ink_ui_font_unifont_vi_16,
                .align     = INK_UI_ALIGN_CENTER,
                .max_lines = 2,
                .line_gap  = 2,
            };
            draw_centered_text(canvas,
                               {kPaddingX, kHeaderHeight + 16, static_cast<int16_t>(bounds.width - kPaddingX * 2),
                                static_cast<int16_t>(bounds.height - kHeaderHeight - kBarHeight - 32)},
                               "Chưa có bộ thẻ", empty_style, INK_UI_PAINT_BLACK);
            system::draw_bar(canvas_);
            return;
        }

        constexpr ink_ui_text_style_t name_style = {
            .font      = &ink_ui_font_unifont_vi_16,
            .align     = INK_UI_ALIGN_START,
            .max_lines = 1,
            .line_gap  = 0,
        };
        constexpr ink_ui_text_style_t due_style = {
            .font      = &ink_ui_font_tiny5_8,
            .align     = INK_UI_ALIGN_START,
            .max_lines = 1,
            .line_gap  = 0,
        };

        const int16_t row_w   = static_cast<int16_t>(bounds.width - kPaddingX * 2);
        const int16_t row_h   = 64;
        const int16_t row_gap = 8;
        int16_t       y       = static_cast<int16_t>(kHeaderHeight + 12);

        for (size_t i = 0; i < count && i < kStudyMaxDecks; ++i) {
            const DeckRecord *deck = s_session->deck_at(i);
            if (deck == nullptr) { break; }
            const bool           is_selected = (i == state.selected);
            const ink_ui_rect_t  row_rect    = {kPaddingX, y, row_w, row_h};
            const ink_ui_paint_t fg          = is_selected ? INK_UI_PAINT_WHITE : INK_UI_PAINT_BLACK;

            if (is_selected) {
                canvas.fill(row_rect, 6, INK_UI_PAINT_BLACK);
            } else {
                canvas.stroke(row_rect, 1, 6, INK_UI_PAINT_BLACK);
            }

            std::array<char, kDeckNameMaxBytes + 1> name_buf{};
            copy_bounded(deck->name, deck->name_len, name_buf);
            canvas.text_draw({static_cast<int16_t>(row_rect.x + 12), static_cast<int16_t>(row_rect.y + 10),
                              static_cast<int16_t>(row_rect.width - 24), 22},
                             name_buf.data(), name_style, fg);

            const uint16_t       deck_due = s_session->due_count_for_deck(deck->deck_id);
            std::array<char, 24> due_buf{};
            if (deck_due > 0) {
                std::snprintf(due_buf.data(), due_buf.size(), "Còn %u thẻ", static_cast<unsigned>(deck_due));
            } else {
                std::snprintf(due_buf.data(), due_buf.size(), "Xong");
            }
            canvas.text_draw({static_cast<int16_t>(row_rect.x + 12), static_cast<int16_t>(row_rect.y + 38),
                              static_cast<int16_t>(row_rect.width - 24), 18},
                             due_buf.data(), due_style, fg);

            y = static_cast<int16_t>(y + row_h + row_gap);
        }

        system::draw_bar(canvas_);
    });
}

void FlashcardApp::submit_card_front(const CardSceneState &state, ink_display_intent_t intent) noexcept {
    draw_frame(canvas_, TAG, intent, 0, [&] {
        Canvas              canvas(canvas_);
        const ink_ui_rect_t bounds = canvas.bounds();
        canvas.fill(bounds, 0, INK_UI_PAINT_WHITE);

        std::array<char, kDeckNameMaxBytes + 1> title_buf{};
        const uint16_t                          due = s_session.has_value() ? s_session->due_count() : 0;
        draw_header(canvas, bounds, deck_title_at(state.deck_index, title_buf), due);

        const int16_t       content_h = static_cast<int16_t>(bounds.height - kBarHeight);
        const ink_ui_rect_t card_rect = {12, static_cast<int16_t>(kHeaderHeight + 16), static_cast<int16_t>(bounds.width - 24),
                                         static_cast<int16_t>(content_h - kHeaderHeight - 58)};
        canvas.stroke(card_rect, 2, 8, INK_UI_PAINT_BLACK);

        constexpr ink_ui_text_style_t front_style = {
            .font      = &ink_ui_font_unifont_vi_16,
            .align     = INK_UI_ALIGN_CENTER,
            .max_lines = 0,
            .line_gap  = 4,
        };
        const ink_ui_rect_t inner = rect_inset(card_rect, 12, 12);

        const StudyCard *card = s_session.has_value() ? s_session->current_card() : nullptr;
        if (card == nullptr) {
            draw_centered_text(canvas, inner, "Đã ôn hết thẻ", front_style, INK_UI_PAINT_BLACK);
        } else {
            std::array<char, kCardFrontMaxBytes + 1> front_buf{};
            copy_bounded(card->record.front, card->record.front_len, front_buf);
            draw_centered_text(canvas, inner, front_buf.data(), front_style, INK_UI_PAINT_BLACK);

            constexpr ink_ui_text_style_t hint_style = {
                .font      = &ink_ui_font_tiny5_8,
                .align     = INK_UI_ALIGN_CENTER,
                .max_lines = 1,
                .line_gap  = 0,
            };
            canvas.text_draw({kPaddingX, static_cast<int16_t>(content_h - 30), static_cast<int16_t>(bounds.width - kPaddingX * 2), 18},
                             "B: Xem đáp án", hint_style, INK_UI_PAINT_BLACK);
        }

        system::draw_bar(canvas_);
    });
}

void FlashcardApp::submit_card_back(const CardSceneState &state, ink_display_intent_t intent) noexcept {
    draw_frame(canvas_, TAG, intent, 0, [&] {
        Canvas              canvas(canvas_);
        const ink_ui_rect_t bounds = canvas.bounds();
        canvas.fill(bounds, 0, INK_UI_PAINT_WHITE);

        std::array<char, kDeckNameMaxBytes + 1> title_buf{};
        const uint16_t                          due = s_session.has_value() ? s_session->due_count() : 0;
        draw_header(canvas, bounds, deck_title_at(state.deck_index, title_buf), due);

        const int16_t    content_h = static_cast<int16_t>(bounds.height - kBarHeight);
        const StudyCard *card      = s_session.has_value() ? s_session->current_card() : nullptr;

        constexpr ink_ui_text_style_t text_style = {
            .font      = &ink_ui_font_unifont_vi_16,
            .align     = INK_UI_ALIGN_CENTER,
            .max_lines = 0,
            .line_gap  = 3,
        };

        if (card == nullptr) {
            draw_centered_text(canvas,
                               {12, static_cast<int16_t>(kHeaderHeight + 16), static_cast<int16_t>(bounds.width - 24),
                                static_cast<int16_t>(content_h - kHeaderHeight - 32)},
                               "Đã ôn hết thẻ", text_style, INK_UI_PAINT_BLACK);
            system::draw_bar(canvas_);
            return;
        }

        constexpr ink_ui_text_style_t front_compact_style = {
            .font      = &ink_ui_font_unifont_vi_16,
            .align     = INK_UI_ALIGN_CENTER,
            .max_lines = 4,
            .line_gap  = 2,
        };

        std::array<char, kCardFrontMaxBytes + 1> front_buf{};
        copy_bounded(card->record.front, card->record.front_len, front_buf);
        draw_centered_text(canvas, {12, static_cast<int16_t>(kHeaderHeight + 8), static_cast<int16_t>(bounds.width - 24), 84},
                           front_buf.data(), front_compact_style, INK_UI_PAINT_BLACK);

        const int16_t divider_y = static_cast<int16_t>(kHeaderHeight + 100);
        canvas.line(16, divider_y, static_cast<int16_t>(bounds.width - 17), divider_y, 1, INK_UI_PAINT_BLACK);

        const int16_t btn_h  = 40;
        const int16_t btn_y  = static_cast<int16_t>(content_h - btn_h - 12);
        const int16_t back_y = static_cast<int16_t>(divider_y + 8);
        const int16_t back_h = static_cast<int16_t>(btn_y - back_y - 10);

        std::array<char, kCardBackMaxBytes + 1> back_buf{};
        copy_bounded(card->record.back, card->record.back_len, back_buf);
        draw_centered_text(canvas, {12, back_y, static_cast<int16_t>(bounds.width - 24), back_h}, back_buf.data(), text_style,
                           INK_UI_PAINT_BLACK);

        /* 4 rating buttons row above the system bar. */
        const int16_t gap   = 5;
        const int16_t btn_w = static_cast<int16_t>((bounds.width - kPaddingX * 2 - gap * (kRatingCount - 1)) / kRatingCount);
        constexpr ink_ui_text_style_t btn_style = {
            .font      = &ink_ui_font_unifont_vi_16,
            .align     = INK_UI_ALIGN_CENTER,
            .max_lines = 1,
            .line_gap  = 0,
        };

        for (uint8_t i = 0; i < kRatingCount; ++i) {
            const ink_ui_rect_t  btn_rect = {static_cast<int16_t>(kPaddingX + i * (btn_w + gap)), btn_y, btn_w, btn_h};
            const bool           selected = (i == state.rating_index);
            const ink_ui_paint_t fg       = selected ? INK_UI_PAINT_WHITE : INK_UI_PAINT_BLACK;
            if (selected) {
                canvas.fill(btn_rect, 5, INK_UI_PAINT_BLACK);
            } else {
                canvas.stroke(btn_rect, 1, 5, INK_UI_PAINT_BLACK);
            }
            draw_centered_text(canvas, btn_rect, s_rating_labels[i], btn_style, fg);
        }

        system::draw_bar(canvas_);
    });
}

/* ---- DeckListScene ---- */

void DeckListScene::enter(DeckListState &state, bool restored) noexcept {
    (void)restored;
    const size_t count = s_session.has_value() ? s_session->deck_count() : 0;
    if (count == 0 || state.selected >= count) { state.selected = 0; }
}

void DeckListScene::draw(const DeckListState &state) const noexcept {
    app_.submit_deck_list(state, INK_DISPLAY_INTENT_PAGE);
}

bool DeckListScene::command(DeckListState &state, ink_keymap_command_t command) noexcept {
    const size_t count = s_session.has_value() ? s_session->deck_count() : 0;
    switch (command) {
        case INK_KEYMAP_COMMAND_NEXT:
            if (count == 0) { return true; }
            state.selected = static_cast<uint8_t>((state.selected + 1) % count);
            app_.submit_deck_list(state, INK_DISPLAY_INTENT_TEXT);
            return true;
        case INK_KEYMAP_COMMAND_PREV:
            if (count == 0) { return true; }
            state.selected = static_cast<uint8_t>((state.selected + count - 1) % count);
            app_.submit_deck_list(state, INK_DISPLAY_INTENT_TEXT);
            return true;
        case INK_KEYMAP_COMMAND_SELECT: {
            if (!s_session.has_value() || count == 0) {
                system::notice("Chưa có bộ thẻ");
                return true;
            }
            const DeckRecord *deck = s_session->deck_at(state.selected);
            if (deck == nullptr || !s_session->select_deck(deck->deck_id)) {
                system::notice("Chưa có bộ thẻ");
                return true;
            }
            if (s_session->due_count() == 0) {
                system::notice("Đã ôn hết thẻ");
                return true;
            }
            ESP_ERROR_CHECK_WITHOUT_ABORT(
                system::push_scene(SCENE_CARD_FRONT, CardSceneState{.deck_index = state.selected, .rating_index = kDefaultRatingIndex}));
            return true;
        }
        default:
            return false; /* BACK returns to Home via system */
    }
}

/* ---- CardFrontScene ---- */

void CardFrontScene::enter(CardSceneState &state, bool restored) noexcept {
    (void)restored;
    const size_t deck_count = s_session.has_value() ? s_session->deck_count() : 0;
    if (deck_count == 0 || state.deck_index >= deck_count) { state.deck_index = 0; }
    if (state.rating_index >= kRatingCount) { state.rating_index = kDefaultRatingIndex; }
}

void CardFrontScene::draw(const CardSceneState &state) const noexcept {
    app_.submit_card_front(state, INK_DISPLAY_INTENT_PAGE);
}

bool CardFrontScene::command(CardSceneState &state, ink_keymap_command_t command) noexcept {
    if (command != INK_KEYMAP_COMMAND_SELECT) { return false; }
    if (!s_session.has_value() || s_session->current_card() == nullptr) {
        system::notice("Đã ôn hết thẻ");
        return true;
    }
    s_session->reveal();
    ESP_ERROR_CHECK_WITHOUT_ABORT(
        system::replace_scene(SCENE_CARD_BACK, CardSceneState{.deck_index = state.deck_index, .rating_index = kDefaultRatingIndex}));
    return true;
}

/* ---- CardBackScene ---- */

void CardBackScene::enter(CardSceneState &state, bool restored) noexcept {
    (void)restored;
    const size_t deck_count = s_session.has_value() ? s_session->deck_count() : 0;
    if (deck_count == 0 || state.deck_index >= deck_count) { state.deck_index = 0; }
    if (state.rating_index >= kRatingCount) { state.rating_index = kDefaultRatingIndex; }
}

void CardBackScene::draw(const CardSceneState &state) const noexcept {
    app_.submit_card_back(state, INK_DISPLAY_INTENT_PAGE);
}

bool CardBackScene::command(CardSceneState &state, ink_keymap_command_t command) noexcept {
    switch (command) {
        case INK_KEYMAP_COMMAND_PREV:
            state.rating_index = static_cast<uint8_t>((state.rating_index + kRatingCount - 1) % kRatingCount);
            app_.submit_card_back(state, INK_DISPLAY_INTENT_UI);
            return true;
        case INK_KEYMAP_COMMAND_NEXT:
            state.rating_index = static_cast<uint8_t>((state.rating_index + 1) % kRatingCount);
            app_.submit_card_back(state, INK_DISPLAY_INTENT_UI);
            return true;
        case INK_KEYMAP_COMMAND_SELECT: {
            if (!s_session.has_value() || s_session->current_card() == nullptr) {
                system::notice("Xong phiên ôn!");
                ESP_ERROR_CHECK_WITHOUT_ABORT(system::pop_scene());
                return true;
            }
            const FsrsRating rating = s_rating_values[state.rating_index < kRatingCount ? state.rating_index : kDefaultRatingIndex];
            const auto       result = s_session->rate(rating);
            if (!result.has_value()) {
                system::notice("Lỗi lưu thẻ");
                return true;
            }
            if (s_session->due_count() > 0) {
                ESP_ERROR_CHECK_WITHOUT_ABORT(system::replace_scene(
                    SCENE_CARD_FRONT, CardSceneState{.deck_index = state.deck_index, .rating_index = kDefaultRatingIndex}));
            } else {
                system::notice("Xong phiên ôn!");
                ESP_ERROR_CHECK_WITHOUT_ABORT(system::pop_scene());
            }
            return true;
        }
        default:
            return false; /* BACK pops to DeckList via system */
    }
}

constinit FlashcardApp s_app;

} // namespace

App &app_flashcard() noexcept {
    return s_app;
}

void app_flashcard_bind(StudyStorage &storage, StudyClock &clock) noexcept {
    s_session.emplace(storage, clock);
    s_session->reload();
}

uint16_t app_flashcard_due_count() noexcept {
    return s_session.has_value() ? s_session->total_due_count() : 0;
}

} // namespace ink
