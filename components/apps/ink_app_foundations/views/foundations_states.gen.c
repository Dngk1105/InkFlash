/* Generated from Figma: design/figma/snapshot.json; hash: sha256:7e01f664d84d47a6 */
/* Design: docs/design/figma-to-code.md */
#include "foundations_states.gen.h"

#include "ink_kit_list_view.gen.h"
#include "ink_kit_message_view.gen.h"

static void draw_ink_kit_list_view(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data) {
    ink_kit_list_view_draw(canvas, rect, data);
}

static void draw_ink_kit_message_view(ink_ui_canvas_t *canvas, ink_ui_rect_t rect, const void *data) {
    ink_kit_message_view_draw(canvas, rect, data);
}

static const ink_kit_list_view_data_t s_data_0 = {
    .header     = {.title = "Flashcard", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Tiếng Anh B2", .value = "16", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Thuật ngữ ESP32", .value = "8", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Từ vựng kinh tế", .value = "0", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cấu trúc dữ liệu", .value = "3", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Mạng máy tính", .value = "0", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Phrasal verbs", .value = "12", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Luật giao thông", .value = "0", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 7
};

static const ink_kit_list_view_data_t s_data_1 = {
    .header     = {.title = "Flashcard", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Tiếng Anh B2", .value = "16", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Thuật ngữ ESP32", .value = "8", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Từ vựng kinh tế", .value = "0", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cấu trúc dữ liệu", .value = "3", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_2 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 6
};

static const ink_kit_list_view_data_t s_data_3 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 6
};

static const ink_kit_list_view_data_t s_data_4 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_EDIT_LONG, .steps = {.steps = 6, .value = 3}},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 6
};

static const ink_kit_list_view_data_t s_data_5 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "10 phút", .state = INK_KIT_LIST_ROW_STATE_EDIT_LONG, .steps = {.steps = 6, .value = 4}},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 6
};

static const ink_kit_list_view_data_t s_data_6 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_EDIT_SHORT, .steps = {.steps = 3, .value = 2}},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 6
};

static const ink_kit_list_view_data_t s_data_7 = {
    .header     = {.title = "Cài đặt", .side = "2 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Kết nối", .value = "Wi-Fi", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Máy", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 2
};

static const ink_kit_list_view_data_t s_data_8 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Dọc", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Ẩn", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Kết nối", .value = "Wi-Fi", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 7
};

static const ink_kit_list_view_data_t s_data_9 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_10 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_11 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_EDIT_LONG, .steps = {.steps = 6, .value = 3}},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_12 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "10 phút", .state = INK_KIT_LIST_ROW_STATE_EDIT_LONG, .steps = {.steps = 6, .value = 4}},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_13 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Hiện", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_EDIT_SHORT, .steps = {.steps = 3, .value = 2}}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_14 = {
    .header     = {.title = "Cài đặt", .side = "2 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Tốc độ giữ", .value = "0,6 s", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Gán gesture", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Kết nối", .value = "Wi-Fi", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Máy", .value = "", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_list_view_data_t s_data_15 = {
    .header     = {.title = "Cài đặt", .side = "1 / 2", .tone = INK_KIT_HEADER_TONE_STRONG},
    .rows       = {{.label = "Hướng màn", .value = "Ngang", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Thanh hệ thống", .value = "Ẩn", .state = INK_KIT_LIST_ROW_STATE_FOCUS},
                   {.label = "Tự ngủ sau", .value = "5 phút", .state = INK_KIT_LIST_ROW_STATE_IDLE},
                   {.label = "Cỡ chữ thẻ", .value = "Vừa", .state = INK_KIT_LIST_ROW_STATE_IDLE}},
    .rows_count = 4
};

static const ink_kit_message_view_data_t s_data_16 = {
    .header  = {.title = "Flashcard",      .side = "",                .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Chưa có bộ thẻ",
                .body  = "Nối máy với máy tính rồi chép bộ thẻ vào.",
                .hint  = {.label = "Thử lại", .gesture = INK_KIT_GESTURE_PRESS_B}                      }
};

static const ink_kit_message_view_data_t s_data_17 = {
    .header  = {.title = "Tiếng Anh B2", .side = "",                            .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Đã ôn hết",
                .body  = "Ngày mai có 12 thẻ đến hạn. Còn 5 thẻ mới chưa học.",
                .hint  = {.label = "Học thẻ mới", .gesture = INK_KIT_GESTURE_HOLD_SHORT_B}                       }
};

static const ink_kit_message_view_data_t s_data_18 = {
    .header  = {.title = "Tiếng Anh B2",  .side = "",                       .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Chưa lưu được",
                .body  = "Thẻ vừa chấm chưa ghi vào máy. Kiểm tra bộ nhớ.",
                .hint  = {.label = "Thử lại", .gesture = INK_KIT_GESTURE_PRESS_B}                            }
};

static const ink_kit_message_view_data_t s_data_19 = {
    .header  = {.title = "Flashcard",      .side = "",                .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Chưa có bộ thẻ",
                .body  = "Nối máy với máy tính rồi chép bộ thẻ vào.",
                .hint  = {.label = "Thử lại", .gesture = INK_KIT_GESTURE_PRESS_B}                      }
};

static const ink_kit_message_view_data_t s_data_20 = {
    .header  = {.title = "Tiếng Anh B2", .side = "",                            .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Đã ôn hết",
                .body  = "Ngày mai có 12 thẻ đến hạn. Còn 5 thẻ mới chưa học.",
                .hint  = {.label = "Học thẻ mới", .gesture = INK_KIT_GESTURE_HOLD_SHORT_B}                       }
};

static const ink_kit_message_view_data_t s_data_21 = {
    .header  = {.title = "Tiếng Anh B2",  .side = "",                       .tone = INK_KIT_HEADER_TONE_PLAIN},
    .message = {.title = "Chưa lưu được",
                .body  = "Thẻ vừa chấm chưa ghi vào máy. Kiểm tra bộ nhớ.",
                .hint  = {.label = "Thử lại", .gesture = INK_KIT_GESTURE_PRESS_B}                            }
};

const foundations_state_t foundations_states[] = {
    {.name = "flashcard_decks",           .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_0 },
    {.name = "flashcard_decks_wide",      .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_1 },
    {.name = "settings_list_1",           .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_2 },
    {.name = "settings_list_focus",       .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_3 },
    {.name = "settings_edit",             .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_4 },
    {.name = "settings_edit_up",          .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_5 },
    {.name = "settings_edit_short",       .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_6 },
    {.name = "settings_list_2",           .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_7 },
    {.name = "settings_no_bar",           .landscape = false, .draw = draw_ink_kit_list_view,    .data = &s_data_8 },
    {.name = "settings_list_1_wide",      .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_9 },
    {.name = "settings_list_focus_wide",  .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_10},
    {.name = "settings_edit_wide",        .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_11},
    {.name = "settings_edit_up_wide",     .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_12},
    {.name = "settings_edit_short_wide",  .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_13},
    {.name = "settings_list_2_wide",      .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_14},
    {.name = "settings_no_bar_wide",      .landscape = true,  .draw = draw_ink_kit_list_view,    .data = &s_data_15},
    {.name = "flashcard_empty",           .landscape = false, .draw = draw_ink_kit_message_view, .data = &s_data_16},
    {.name = "flashcard_all_done",        .landscape = false, .draw = draw_ink_kit_message_view, .data = &s_data_17},
    {.name = "flashcard_save_error",      .landscape = false, .draw = draw_ink_kit_message_view, .data = &s_data_18},
    {.name = "flashcard_empty_wide",      .landscape = true,  .draw = draw_ink_kit_message_view, .data = &s_data_19},
    {.name = "flashcard_all_done_wide",   .landscape = true,  .draw = draw_ink_kit_message_view, .data = &s_data_20},
    {.name = "flashcard_save_error_wide", .landscape = true,  .draw = draw_ink_kit_message_view, .data = &s_data_21},
};
const uint8_t foundations_states_count = sizeof(foundations_states) / sizeof(foundations_states[0]);
