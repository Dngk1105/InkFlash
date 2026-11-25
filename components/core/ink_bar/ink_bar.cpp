/* Design: docs/design/app-framework.md */
#include "ink_bar.hpp"

namespace ink {
namespace {

BarButton button_of_type(ink_gesture_type_t type) noexcept {
    switch (type) {
        case INK_GESTURE_TYPE_PRESS:
            return BarButton::Press;
        case INK_GESTURE_TYPE_DOUBLE_PRESS:
            return BarButton::DoublePress;
        case INK_GESTURE_TYPE_HOLD_SHORT:
            return BarButton::HoldShort;
        case INK_GESTURE_TYPE_HOLD:
            return BarButton::Hold;
        case INK_GESTURE_TYPE_HOLD_LONG:
            return BarButton::HoldLong;
        case INK_GESTURE_TYPE_HOLD_AB_SHORT:
        case INK_GESTURE_TYPE_HOLD_AB_LONG:
            break; /* drawn as hug, not per button */
    }
    return BarButton::Idle;
}

BarLook look_of(uint8_t modifier, uint8_t button, ink_gesture_type_t type) noexcept {
    BarLook look{};
    if (button == INK_GESTURE_BUTTON_AB) {
        look.hug = type != INK_GESTURE_TYPE_PRESS;
        look.buttons.fill(BarButton::Reach);
        return look;
    }
    for (uint8_t i = 0; i < INK_GESTURE_BUTTON_COUNT; i++) {
        const uint8_t bit = static_cast<uint8_t>(1u << i);
        if (button == bit) {
            look.buttons[i] = button_of_type(type);
        } else if (modifier == bit) {
            look.buttons[i] = BarButton::Modifier;
        }
    }
    return look;
}

} // namespace

void Bar::reset() noexcept {
    *this = Bar{};
}

void Bar::on_gesture(const ink_gesture_t &gesture, uint32_t now_ms) noexcept {
    look_         = look_of(gesture.modifier, gesture.button, gesture.type);
    has_deadline_ = true;
    deadline_ms_  = now_ms + kBarRevertMs;
}

void Bar::on_progress(const ink_gesture_progress_t *progress) noexcept {
    if (progress == nullptr) {
        if (look_.is_held) { look_ = BarLook{}; } /* released without a gesture */
        return;
    }
    if (progress->on_release == INK_GESTURE_TYPE_PRESS) { return; }
    BarLook look = look_of(progress->modifier, progress->button, progress->on_release);
    look.is_held = true;
    look.held    = ink_gesture_t{
           .modifier = progress->modifier,
           .source   = INK_GESTURE_SOURCE_BUTTON,
           .button   = progress->button,
           .type     = progress->on_release,
    };
    look_         = look;
    has_deadline_ = false;
}

void Bar::tick(uint32_t now_ms) noexcept {
    if (!has_deadline_) { return; }
    if (static_cast<int32_t>(now_ms - deadline_ms_) < 0) { return; }
    look_         = BarLook{};
    has_deadline_ = false;
}

std::optional<uint32_t> Bar::next_deadline() const noexcept {
    if (!has_deadline_) { return std::nullopt; }
    return deadline_ms_;
}

const BarLook &Bar::look() const noexcept {
    return look_;
}

} // namespace ink
