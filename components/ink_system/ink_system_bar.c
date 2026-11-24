/* Design: docs/design/app-framework.md */
#include "ink_system_internal.h"

#include "esp_log.h"
#include "ink_bar.h"
#include "ink_display_frame.h"
#include "ink_platform.h"
#include "views/system_bar_portrait_view.gen.h"
#include <stdio.h>
#include <string.h>

static const char *TAG = "ink_system";

#define HOLD_LABEL_BYTES 32

/* Everything that decides the pixels of the bar. Built over zeroed memory, so two can be compared with memcmp. */
typedef struct {
    ink_bar_look_t look;
    const char    *label_a;
    const char    *label_b;
    const char    *notice;
    char           hold_label[HOLD_LABEL_BYTES];
} content_t;

static ink_bar_state_t s_bar;
static ink_ui_canvas_t s_canvas; /* WARN: must not move after ink_ui_canvas_init() */
static const char     *s_notice;
static content_t       s_drawn; /* content drawn last */

bool system_bar_init(const ink_display_frame_info_t *info) {
    ink_bar_init(&s_bar);
    return ink_ui_canvas_init(&s_canvas, info, INK_UI_ROTATION_0) == INK_UI_OK;
}

void system_bar_gesture(const ink_gesture_t *gesture, uint32_t now_ms) {
    s_notice = nullptr;
    ink_bar_gesture(&s_bar, gesture, now_ms);
}

void system_bar_progress(const ink_gesture_progress_t *progress) {
    ink_bar_progress(&s_bar, progress);
}

void system_bar_tick(uint32_t now_ms) {
    ink_bar_tick(&s_bar, now_ms);
}

bool system_bar_next_deadline(uint32_t *out_ms) {
    return ink_bar_next_deadline(&s_bar, out_ms);
}

void system_bar_set_notice(const char *text) {
    s_notice = text;
}

/* ---- Content ---- */

/* Label of the command `gesture` is mapped to; "" when it has none. */
static const char *gesture_command_label(const system_bar_labels_t *labels, const ink_gesture_t *gesture) {
    ink_keymap_command_t command;
    if (labels->command_label == nullptr) { return ""; }
    if (!ink_keymap_lookup(labels->scene_table, labels->app_table, gesture, &command)) { return ""; }
    return labels->command_label(command);
}

static const char *press_label(const system_bar_labels_t *labels, ink_gesture_button_t button) {
    const ink_gesture_t gesture = {INK_GESTURE_MODIFIER_NONE, INK_GESTURE_SOURCE_BUTTON, button, INK_GESTURE_TYPE_PRESS};
    return gesture_command_label(labels, &gesture);
}

static void build_content(const system_bar_labels_t *labels, content_t *out) {
    memset(out, 0, sizeof(*out));
    const ink_bar_look_t look = ink_bar_look(&s_bar);
    memcpy(&out->look, &look, sizeof(look));
    out->label_a = press_label(labels, INK_GESTURE_BUTTON_A);
    out->label_b = press_label(labels, INK_GESTURE_BUTTON_B);
    out->notice  = s_notice;
    if (!look.is_held) { return; }
    const char *label = gesture_command_label(labels, &look.held);
    if (label[0] != '\0') { snprintf(out->hold_label, sizeof(out->hold_label), "Thả: %s", label); }
}

/* Field by field: padding bytes of the structs have no defined value. */
static bool content_equal(const content_t *a, const content_t *b) {
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        if (a->look.buttons[i] != b->look.buttons[i]) { return false; }
    }
    return a->look.hug == b->look.hug
        && a->label_a == b->label_a
        && a->label_b == b->label_b
        && a->notice == b->notice
        && strcmp(a->hold_label, b->hold_label) == 0;
}

/* ---- Pixels ---- */

static bool has_arm(ink_bar_button_t button) {
    return button == INK_BAR_BUTTON_REACH || button == INK_BAR_BUTTON_MODIFIER;
}

/* TODO(system): battery level and charging once the board can measure them; landscape bar once system knows the
 * orientation. */
static void draw_content(ink_ui_canvas_t *canvas, const content_t *content) {
    const ink_bar_button_t a      = content->look.buttons[0];
    const ink_bar_button_t b      = content->look.buttons[1];
    const bool             hug    = content->look.hug;
    const bool             arm_a  = !hug && has_arm(a);
    const bool             arm_b  = !hug && has_arm(b);
    const bool             middle = !hug && !arm_a && !arm_b; /* arms and hug cover the middle */
    const bool             hold   = middle && content->hold_label[0] != '\0';
    const bool             notice = middle && !hold && content->notice != nullptr;

    const system_bar_portrait_view_data_t data = {
        .show_a_idle          = !hug && a == INK_BAR_BUTTON_IDLE,
        .show_a_press         = !hug && a == INK_BAR_BUTTON_PRESS,
        .show_a_double_press  = !hug && a == INK_BAR_BUTTON_DOUBLE_PRESS,
        .show_a_hold_short    = !hug && a == INK_BAR_BUTTON_HOLD_SHORT,
        .show_a_hold          = !hug && a == INK_BAR_BUTTON_HOLD,
        .show_a_hold_long     = !hug && a == INK_BAR_BUTTON_HOLD_LONG,
        .show_a_reach         = !hug && a == INK_BAR_BUTTON_REACH,
        .show_a_modifier      = !hug && a == INK_BAR_BUTTON_MODIFIER,
        .show_b_idle          = !hug && b == INK_BAR_BUTTON_IDLE,
        .show_b_press         = !hug && b == INK_BAR_BUTTON_PRESS,
        .show_b_double_press  = !hug && b == INK_BAR_BUTTON_DOUBLE_PRESS,
        .show_b_hold_short    = !hug && b == INK_BAR_BUTTON_HOLD_SHORT,
        .show_b_hold          = !hug && b == INK_BAR_BUTTON_HOLD,
        .show_b_hold_long     = !hug && b == INK_BAR_BUTTON_HOLD_LONG,
        .show_b_reach         = !hug && b == INK_BAR_BUTTON_REACH,
        .show_b_modifier      = !hug && b == INK_BAR_BUTTON_MODIFIER,
        .show_battery_unknown = true,
        .show_hint            = middle && !hold && !notice,
        .label_a              = content->label_a,
        .label_b              = content->label_b,
        .show_notice          = notice,
        .notice               = content->notice != nullptr ? content->notice : "",
        .show_hold            = hold,
        .hold_label           = content->hold_label,
        .show_arm_a           = arm_a,
        .show_arm_b           = arm_b,
        .show_hug             = hug,
    };
    system_bar_portrait_view_draw_bar(canvas, &data);
}

void system_bar_draw(ink_ui_canvas_t *canvas, const system_bar_labels_t *labels) {
    build_content(labels, &s_drawn);
    draw_content(canvas, &s_drawn);
}

/* PERF(system): the debt of the bar counts for the whole panel, so a bar change can end in a whole-panel cleanup.
 * REVIEW(system): intent UI adds debt 2 per change; not measured on BB0. */
void system_bar_refresh(const system_bar_labels_t *labels) {
    content_t content;
    build_content(labels, &content);
    if (content_equal(&content, &s_drawn)) { return; }
    uint8_t *frame = ink_display_acquire();
    if (frame == nullptr) {
        ESP_LOGE(TAG, "acquire for the bar");
        return;
    }
    ink_ui_canvas_bind(&s_canvas, frame);
    draw_content(&s_canvas, &content);
    ink_ui_canvas_bind(&s_canvas, nullptr);
    s_drawn               = content;
    const esp_err_t error = ink_display_submit(frame, ink_platform_now_ms(), INK_DISPLAY_INTENT_UI, 0);
    if (error != ESP_OK) { ESP_LOGE(TAG, "submit of the bar: %s", esp_err_to_name(error)); }
}
