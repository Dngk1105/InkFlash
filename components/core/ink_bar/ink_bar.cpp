/* Design: docs/design/app-framework.md */
#include "ink_bar.hpp"

namespace ink {
namespace {

bool is_plain_press(const ink_gesture_t &gesture) noexcept {
    return gesture.type == INK_GESTURE_TYPE_PRESS && gesture.modifier == INK_GESTURE_MODIFIER_NONE;
}

} // namespace

void Bar::reset() noexcept {
    *this = Bar{};
}

void Bar::set_show_press(bool show) noexcept {
    show_press_ = show;
}

/* `starts_over` drops the glyphs of an earlier gesture. */
void Bar::show(const ink_gesture_t &gesture, bool starts_over) noexcept {
    if (starts_over) { glyphs_ = INK_KIT_GESTURE_IDLE; }
    glyphs_ |= ink_kit_gesture_of(gesture);
}

void Bar::on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept {
    if (is_plain_press(gesture) && !show_press_) { return; }
    show(gesture, !is_held_ && !deadline_ms_);
    if (!is_held_) { deadline_ms_ = now_ms + kBarRevertMs; }
}

void Bar::on_progress(const ink_gesture_progress_t *progress, uint32_t now_ms) noexcept {
    if (progress == nullptr) {
        if (is_held_) { deadline_ms_ = now_ms + kBarRevertMs; }
        is_held_ = false;
        return;
    }
    const ink_gesture_t gesture = {
        .modifier = progress->modifier,
        .source   = INK_GESTURE_SOURCE_BUTTON,
        .button   = progress->button,
        .type     = progress->on_release,
    };
    if (is_plain_press(gesture) && !show_press_) { return; }
    show(gesture, !is_held_);
    is_held_     = true;
    deadline_ms_ = std::nullopt;
}

void Bar::tick(uint32_t now_ms) noexcept {
    if (!deadline_ms_ || static_cast<int32_t>(now_ms - *deadline_ms_) < 0) { return; }
    glyphs_      = INK_KIT_GESTURE_IDLE;
    deadline_ms_ = std::nullopt;
}

std::optional<uint32_t> Bar::next_deadline() const noexcept {
    return deadline_ms_;
}

ink_kit_gesture_t Bar::glyphs() const noexcept {
    return glyphs_;
}

} // namespace ink
