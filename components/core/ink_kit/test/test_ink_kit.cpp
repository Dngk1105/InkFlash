/* Design: docs/design/figma-to-code.md */

/* Host test of the hand-written half of ink_kit, and of what generated components must keep: focus and edit only add ink. */
#include "ink_kit.h"
#include "unity.h"

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdio>
#include <cstring>

namespace {

constexpr int    kWidth      = 240;
constexpr int    kHeight     = 416;
constexpr size_t kFrameBytes = kWidth / 8 * kHeight;

using Frame = std::array<uint8_t, kFrameBytes>;

constexpr ink_display_frame_info_t kInfo = {.width = kWidth, .height = kHeight, .format = INK_DISPLAY_PIXEL_FORMAT_K1};

ink_ui_canvas_t s_canvas;
Frame           s_frame;

void start(ink_ui_rotation_t rotation) {
    TEST_ASSERT_EQUAL(INK_UI_OK, ink_ui_canvas_init(&s_canvas, &kInfo, rotation));
    s_frame.fill(0xFF);
    ink_ui_canvas_bind(&s_canvas, s_frame.data());
}

int black_pixels(const Frame &frame) {
    int count = 0;
    for (const uint8_t byte : frame) { count += 8 - std::popcount(byte); }
    return count;
}

/* Pixels black in `before` and white in `after`. */
int erased(const Frame &before, const Frame &after) {
    int count = 0;
    for (size_t i = 0; i < before.size(); i++) { count += std::popcount(static_cast<uint8_t>(~before[i] & after[i])); }
    return count;
}

bool is_black(int x, int y) {
    return (s_frame[static_cast<size_t>(y * kWidth / 8 + x / 8)] >> (7 - x % 8) & 1) == 0;
}

Frame draw_row(const ink_kit_list_row_t &row) {
    s_frame.fill(0xFF);
    ink_kit_list_row(&s_canvas, ink_kit_rect(16, 44, 224, 92), &row);
    return s_frame;
}

} // namespace

void setUp(void) {
    start(INK_UI_ROTATION_0);
}

void tearDown(void) {
}

/* Purpose: a set of gestures is the sum of its glyphs, so a longer hold never erases the shorter one.
 * Does: draws press, then press plus hold at the same place; checks that ink was only added. */
static void test_gestures_add_up(void) {
    ink_kit_gesture_draw(&s_canvas, 16, 16, 20, INK_KIT_GESTURE_IDLE | INK_KIT_GESTURE_PRESS_A);
    const Frame first = s_frame;
    ink_kit_gesture_draw(&s_canvas, 16, 16, 20, INK_KIT_GESTURE_IDLE | INK_KIT_GESTURE_PRESS_A | INK_KIT_GESTURE_HOLD_A);
    TEST_ASSERT_EQUAL(0, erased(first, s_frame));
    TEST_ASSERT_GREATER_THAN(black_pixels(first), black_pixels(s_frame));
}

/* Purpose: only the two sizes drawn in Figma exist, and the empty set draws nothing.
 * Does: draws an unknown size and an empty set, expects a white frame. */
static void test_gesture_ignores_bad_input(void) {
    ink_kit_gesture_draw(&s_canvas, 0, 0, 16, INK_KIT_GESTURE_PRESS_A);
    ink_kit_gesture_draw(&s_canvas, 0, 0, 15, INK_KIT_GESTURE_NONE);
    ink_kit_gesture_draw(nullptr, 0, 0, 15, INK_KIT_GESTURE_PRESS_A);
    TEST_ASSERT_EQUAL(0, black_pixels(s_frame));
}

/* Purpose: the segments fill the whole width for any step count, up to `value`.
 * Does: draws 6 steps with value 3 in 208 px; checks the first and last pixel of the strip and the thin end marks. */
static void test_segment_edit_spans_the_width(void) {
    constexpr ink_kit_segment_edit_t kSteps = {.steps = 6, .value = 3};
    ink_kit_segment_edit(&s_canvas, ink_kit_rect(16, 8, 224, 12), &kSteps);
    TEST_ASSERT_TRUE(is_black(16, 11));
    TEST_ASSERT_FALSE(is_black(15, 11));
    TEST_ASSERT_TRUE(is_black(223, 9));
    TEST_ASSERT_FALSE(is_black(223, 10));
    TEST_ASSERT_FALSE(is_black(224, 9));
    TEST_ASSERT_FALSE(is_black(200, 9));
}

/* Purpose: a word takes the largest form that fits, and a soft hyphen is never drawn as text.
 * Does: lays out a short word, a long word with and without a soft hyphen, and a word for a buffer that is too small. */
static void test_word_layout(void) {
    std::array<char, 32> out{};
    TEST_ASSERT_EQUAL(INK_KIT_WORD_TITLE_FIT_LARGE, ink_kit_word_layout(&s_canvas, "ephe\u00ADmeral", 208, out.data(), out.size()));
    TEST_ASSERT_EQUAL_STRING("ephemeral", out.data());
    TEST_ASSERT_EQUAL(INK_KIT_WORD_TITLE_FIT_SMALL, ink_kit_word_layout(&s_canvas, "extraordinary", 208, out.data(), out.size()));
    TEST_ASSERT_EQUAL(INK_KIT_WORD_TITLE_FIT_TWO_LINES,
                      ink_kit_word_layout(&s_canvas, "ac\u00ADknowledge\u00ADment", 208, out.data(), out.size()));
    TEST_ASSERT_EQUAL_STRING("acknowledge-\nment", out.data());
    TEST_ASSERT_EQUAL(INK_KIT_WORD_TITLE_FIT_SMALL, ink_kit_word_layout(&s_canvas, "acknowledgement", 208, out.data(), out.size()));
    TEST_ASSERT_EQUAL_STRING("acknowledgement", out.data());
    (void)ink_kit_word_layout(&s_canvas, "ngắn", 208, out.data(), 4); /* the third letter needs 3 bytes */
    TEST_ASSERT_EQUAL_STRING("ng", out.data());
}

/* Purpose: e-ink rule: choosing or editing a row must not redraw its text, a new state only adds ink.
 * Does: draws the same row idle, focused and being edited (both glyph positions); counts pixels that turn white. */
static void test_list_row_states_only_add_ink(void) {
    ink_kit_list_row_t row = {
        .label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE, .steps = {.steps = 6, .value = 3}
    };
    const Frame idle       = draw_row(row);
    row.state              = INK_KIT_LIST_ROW_STATE_FOCUS;
    const Frame focus      = draw_row(row);
    row.state              = INK_KIT_LIST_ROW_STATE_EDIT_LONG;
    const Frame edit_long  = draw_row(row);
    row.state              = INK_KIT_LIST_ROW_STATE_EDIT_SHORT;
    const Frame edit_short = draw_row(row);
    TEST_ASSERT_EQUAL(0, erased(idle, focus));
    TEST_ASSERT_EQUAL(0, erased(focus, edit_long));
    TEST_ASSERT_EQUAL(0, erased(focus, edit_short));
}

/* Purpose: the kit follows the orientation of the canvas by itself.
 * Does: draws the rating grid on a landscape canvas; its height must be the landscape one. */
static void test_orientation_comes_from_the_canvas(void) {
    constexpr ink_kit_rating_grid_t kGrid = {};
    TEST_ASSERT_EQUAL_INT16(66, ink_kit_rating_grid(&s_canvas, ink_kit_rect(16, 306, 224, 372), &kGrid).height);
    start(INK_UI_ROTATION_90);
    TEST_ASSERT_EQUAL_INT16(176, ink_kit_rating_grid(&s_canvas, ink_kit_rect(263, 48, 367, 224), &kGrid).height);
}

/* Purpose: every gesture the buttons can make has its own glyph.
 * Does: asks for the glyph of each type on each button; each must be one new bit. */
static void test_every_gesture_has_one_glyph(void) {
    ink_kit_gesture_t seen = INK_KIT_GESTURE_IDLE;
    const auto        add  = [&](ink_gesture_modifier_t modifier, ink_gesture_button_t button, ink_gesture_type_t type) {
        const ink_kit_gesture_t glyph = ink_kit_gesture_of({modifier, INK_GESTURE_SOURCE_BUTTON, button, type});
        TEST_ASSERT_EQUAL(1, std::popcount(glyph));
        TEST_ASSERT_EQUAL(0, seen & glyph);
        seen |= glyph;
    };
    for (const ink_gesture_button_t button : {INK_GESTURE_BUTTON_A, INK_GESTURE_BUTTON_B}) {
        for (const ink_gesture_type_t type : {INK_GESTURE_TYPE_PRESS, INK_GESTURE_TYPE_DOUBLE_PRESS, INK_GESTURE_TYPE_HOLD_SHORT,
                                              INK_GESTURE_TYPE_HOLD, INK_GESTURE_TYPE_HOLD_LONG}) {
            add(INK_GESTURE_MODIFIER_NONE, button, type);
        }
    }
    add(INK_GESTURE_MODIFIER_A, INK_GESTURE_BUTTON_B, INK_GESTURE_TYPE_PRESS);
    add(INK_GESTURE_MODIFIER_B, INK_GESTURE_BUTTON_A, INK_GESTURE_TYPE_PRESS);
    add(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_PRESS);
    add(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_SHORT);
    add(INK_GESTURE_MODIFIER_NONE, INK_GESTURE_BUTTON_AB, INK_GESTURE_TYPE_HOLD_AB_LONG);
    TEST_ASSERT_EQUAL(INK_KIT_GESTURE_COUNT, std::popcount(seen));
}

/* Purpose: the pages of an answer hold the whole text, each fits its box, and long paragraphs are shared out evenly.
 * Does: pages a two-paragraph answer in every text size; joins the pages, draws each one, and compares the drawn height
 * with the box and the page before. */
static void test_answer_pages(void) {
    constexpr const char *kFirst =
        "Hạt mực không về hết vị trí cũ sau khi vẽ, nên hình trước còn in mờ lại trên màn. Vẽ nhanh nhiều lần làm lệch điện "
        "tích tích lại. Pixel đổi càng nhiều thì vết mờ càng rõ, và nền trắng dần thành xám.";
    constexpr const char        *kSecond = "Khắc phục: vẽ lại toàn màn.";
    static std::array<char, 640> text{};
    std::snprintf(text.data(), text.size(), "%s\n%s", kFirst, kSecond);
    constexpr ink_ui_size_t kBox = {.width = 208, .height = 110};
    for (const auto size : {INK_KIT_CARD_TEXT_SIZE_SMALL, INK_KIT_CARD_TEXT_SIZE_MEDIUM, INK_KIT_CARD_TEXT_SIZE_LARGE}) {
        const uint8_t pages = ink_kit_text_page(&s_canvas, text.data(), size, kBox, 0, nullptr, 0);
        TEST_ASSERT_GREATER_THAN_UINT8(2, pages);
        std::array<char, 640> joined{};
        std::array<char, 400> page{};
        for (uint8_t i = 0; i < pages; i++) {
            TEST_ASSERT_EQUAL_UINT8(pages, ink_kit_text_page(&s_canvas, text.data(), size, kBox, i, page.data(), page.size()));
            TEST_ASSERT_TRUE(page[0] != '\0');
            if (i + 1 < pages) { std::strcat(joined.data(), page.data()); }
            /* Drawn whole: "…" would change the frame against a box twice as high. */
            const ink_kit_card_text_t data = {.text = page.data(), .size = size};
            s_frame.fill(0xFF);
            ink_kit_card_text(&s_canvas, ink_kit_rect(16, 0, 224, kBox.height), &data);
            const Frame low = s_frame;
            s_frame.fill(0xFF);
            ink_kit_card_text(&s_canvas, ink_kit_rect(16, 0, 224, 2 * kBox.height), &data);
            TEST_ASSERT_TRUE(low == s_frame);
        }
        TEST_ASSERT_EQUAL_STRING(kFirst, joined.data());
        TEST_ASSERT_EQUAL_STRING(kSecond, page.data());
    }
    TEST_ASSERT_EQUAL_UINT8(1, ink_kit_text_page(&s_canvas, "", INK_KIT_CARD_TEXT_SIZE_SMALL, kBox, 0, nullptr, 0));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_answer_pages);
    RUN_TEST(test_every_gesture_has_one_glyph);
    RUN_TEST(test_gestures_add_up);
    RUN_TEST(test_gesture_ignores_bad_input);
    RUN_TEST(test_segment_edit_spans_the_width);
    RUN_TEST(test_word_layout);
    RUN_TEST(test_list_row_states_only_add_ink);
    RUN_TEST(test_orientation_comes_from_the_canvas);
    return UNITY_END();
}
