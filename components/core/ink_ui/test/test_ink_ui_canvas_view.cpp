/* Design: docs/design/ui.md */

/* Host test of ink::ui::Canvas: the C facade (NULL pointers, unbound frame, text edge cases) and the internal view
 * called directly. Host tests of a block may include its private headers (test/host/CMakeLists.txt). */
#include "ink_ui.h"
#include "ink_ui_internal.hpp"
#include "unity.h"

#include <array>
#include <cstdint>
#include <cstring>

static constexpr int16_t kPanelWidth  = 240;
static constexpr int16_t kPanelHeight = 416;
static constexpr size_t  kFrameBytes  = (kPanelWidth / 8) * kPanelHeight;

static constexpr ink_display_frame_info_t kInfo = {
    .width  = kPanelWidth,
    .height = kPanelHeight,
    .format = INK_DISPLAY_PIXEL_FORMAT_K1,
};

static constexpr ink_ui_paint_t kPaintBlack = {
    .color = {0, 0, 0},
    .mode  = INK_UI_PAINT_MODE_COPY,
};

static ink_ui_canvas_t                  s_canvas;
static std::array<uint8_t, kFrameBytes> s_frame;

void setUp(void) {
    TEST_ASSERT_EQUAL(INK_UI_OK, ink_ui_canvas_init(&s_canvas, &kInfo, INK_UI_ROTATION_0));
    s_frame.fill(0xFF);
    ink_ui_canvas_bind(&s_canvas, s_frame.data());
}

void tearDown(void) {
}

static void test_null_facade_arguments_safe(void) {
    const ink_ui_rect_t       rect   = {.x = 0, .y = 0, .width = 16, .height = 16};
    const uint8_t             bm_raw = 0xFF;
    const ink_ui_bitmap_t     bm     = {.width = 8, .height = 1, .format = INK_UI_BITMAP_FORMAT_MASK1, .data = &bm_raw};
    const ink_ui_text_style_t style  = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0};

    ink_ui_canvas_bind(nullptr, s_frame.data());
    ink_ui_canvas_set_clip(nullptr, rect);
    const ink_ui_rect_t null_bounds = ink_ui_canvas_bounds(nullptr);
    TEST_ASSERT_EQUAL_INT16(0, null_bounds.width);
    TEST_ASSERT_EQUAL_INT16(0, null_bounds.height);
    TEST_ASSERT_NULL(ink_ui_canvas_frame(nullptr, nullptr));

    ink_ui_fill(nullptr, rect, 0, kPaintBlack);
    ink_ui_stroke(nullptr, rect, 1, 0, kPaintBlack);
    ink_ui_line(nullptr, 0, 0, 10, 10, 1, kPaintBlack);
    ink_ui_bitmap(nullptr, 0, 0, &bm, kPaintBlack);
    ink_ui_bitmap(&s_canvas, 0, 0, nullptr, kPaintBlack);

    TEST_ASSERT_EQUAL_INT16(0, ink_ui_text_line_height(nullptr, &ink_ui_font_unifont_vi_16));
    TEST_ASSERT_EQUAL_INT16(0, ink_ui_text_line_height(&s_canvas, nullptr));

    const ink_ui_size_t m_null_canvas = ink_ui_text_measure(nullptr, "abc", 100, &style);
    const ink_ui_size_t m_null_text   = ink_ui_text_measure(&s_canvas, nullptr, 100, &style);
    const ink_ui_size_t m_null_style  = ink_ui_text_measure(&s_canvas, "abc", 100, nullptr);
    TEST_ASSERT_EQUAL_INT16(0, m_null_canvas.width);
    TEST_ASSERT_EQUAL_INT16(0, m_null_text.width);
    TEST_ASSERT_EQUAL_INT16(0, m_null_style.width);

    const ink_ui_size_t d_null_canvas = ink_ui_text_draw(nullptr, rect, "abc", &style, kPaintBlack);
    const ink_ui_size_t d_null_text   = ink_ui_text_draw(&s_canvas, rect, nullptr, &style, kPaintBlack);
    const ink_ui_size_t d_null_style  = ink_ui_text_draw(&s_canvas, rect, "abc", nullptr, kPaintBlack);
    TEST_ASSERT_EQUAL_INT16(0, d_null_canvas.width);
    TEST_ASSERT_EQUAL_INT16(0, d_null_text.width);
    TEST_ASSERT_EQUAL_INT16(0, d_null_style.width);
}

static void test_unbound_canvas_skips_writes(void) {
    ink_ui_canvas_bind(&s_canvas, nullptr);
    TEST_ASSERT_NULL(ink_ui_canvas_frame(&s_canvas, nullptr));

    const ink_ui_text_style_t style = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0};
    ink_ui_fill(&s_canvas, {.x = 0, .y = 0, .width = 16, .height = 16}, 0, kPaintBlack);
    const ink_ui_size_t drawn = ink_ui_text_draw(&s_canvas, {.x = 0, .y = 0, .width = 64, .height = 32}, "Hi", &style, kPaintBlack);
    TEST_ASSERT_EQUAL_INT16(0, drawn.width);
    TEST_ASSERT_EQUAL_INT16(0, drawn.height);

    for (uint8_t byte : s_frame) { TEST_ASSERT_EQUAL_HEX8(0xFF, byte); }
}

static void test_text_measure_and_draw_edge_cases(void) {
    const ink_ui_text_style_t no_font = {.font = nullptr, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 0};
    const ink_ui_text_style_t style   = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 2};

    const ink_ui_size_t zero_width = ink_ui_text_measure(&s_canvas, "a b", 0, &style);
    TEST_ASSERT_EQUAL_INT16(0, zero_width.width);
    TEST_ASSERT_EQUAL_INT16(0, zero_width.height);

    const ink_ui_size_t missing_font = ink_ui_text_measure(&s_canvas, "a b", 100, &no_font);
    TEST_ASSERT_EQUAL_INT16(0, missing_font.width);
    TEST_ASSERT_EQUAL_INT16(0, missing_font.height);

    const int16_t       lh        = ink_ui_text_line_height(&s_canvas, &ink_ui_font_unifont_vi_16);
    const ink_ui_size_t two_lines = ink_ui_text_measure(&s_canvas, "line 1\nline 2", 200, &style);
    TEST_ASSERT_EQUAL_INT16(lh * 2 + 2, two_lines.height);

    const ink_ui_text_style_t one_line_style = {
        .font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_START, .max_lines = 1, .line_gap = 2};
    const ink_ui_size_t one_line = ink_ui_text_measure(&s_canvas, "line 1\nline 2", 200, &one_line_style);
    TEST_ASSERT_EQUAL_INT16(lh, one_line.height);

    const ink_ui_rect_t cut_rect = {.x = 0, .y = 0, .width = 48, .height = lh};
    const ink_ui_size_t cut_draw = ink_ui_text_draw(&s_canvas, cut_rect, "Very long text that overflows", &style, kPaintBlack);
    TEST_ASSERT_EQUAL_INT16(lh, cut_draw.height);
    TEST_ASSERT_TRUE(cut_draw.width > 0);
    TEST_ASSERT_TRUE(cut_draw.width <= cut_rect.width);
}

/* ---- Internal view, called directly ---- */

static void test_layout_keep_cuts_lines(void) {
    ink::ui::TextLayout layout{};
    layout.count = 3;
    layout.keep(0);
    TEST_ASSERT_EQUAL_UINT8(3, layout.count);
    TEST_ASSERT_FALSE(layout.is_cut);

    layout.keep(2);
    TEST_ASSERT_EQUAL_UINT8(2, layout.count);
    TEST_ASSERT_TRUE(layout.is_cut);
}

static void test_layout_size_of_empty_layout_is_zero(void) {
    const ink::ui::TextLayout layout{};
    const ink_ui_size_t       size = layout.size(16, 2);
    TEST_ASSERT_EQUAL_INT16(0, size.width);
    TEST_ASSERT_EQUAL_INT16(0, size.height);
}

static void test_view_measure_matches_c_api(void) {
    const ink_ui_text_style_t style = {.font = &ink_ui_font_unifont_vi_16, .align = INK_UI_ALIGN_START, .max_lines = 0, .line_gap = 2};
    const char               *text  = "first line\nsecond line";

    const ink_ui_size_t from_view = ink::ui::Canvas(s_canvas).text_measure(text, 200, style);
    const ink_ui_size_t from_c    = ink_ui_text_measure(&s_canvas, text, 200, &style);
    TEST_ASSERT_EQUAL_INT16(from_c.width, from_view.width);
    TEST_ASSERT_EQUAL_INT16(from_c.height, from_view.height);
    TEST_ASSERT_TRUE(from_view.height > ink_ui_text_line_height(&s_canvas, &ink_ui_font_unifont_vi_16));
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_null_facade_arguments_safe);
    RUN_TEST(test_unbound_canvas_skips_writes);
    RUN_TEST(test_text_measure_and_draw_edge_cases);
    RUN_TEST(test_layout_keep_cuts_lines);
    RUN_TEST(test_layout_size_of_empty_layout_is_zero);
    RUN_TEST(test_view_measure_matches_c_api);
    return UNITY_END();
}
