#include "roborescue/InputState.hpp"

namespace roborescue {
void InputState::set(MoveKey key, bool pressed) noexcept {
    if (!focused_) return;
    switch (key) {
    case MoveKey::A: a_ = pressed; break;
    case MoveKey::Left: left_ = pressed; break;
    case MoveKey::D: d_ = pressed; break;
    case MoveKey::Right: right_ = pressed; break;
    }
}

void InputState::loseFocus() noexcept {
    focused_ = false;
    a_ = left_ = d_ = right_ = false;
}

void InputState::gainFocus() noexcept { focused_ = true; }

int InputState::horizontalAxis() const noexcept {
    const int moveRight = d_ || right_;
    const int moveLeft = a_ || left_;
    return focused_ ? moveRight - moveLeft : 0;
}
} // namespace roborescue
