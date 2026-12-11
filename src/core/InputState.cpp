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
    jumpHeld_ = jumpPending_ = false;
    interactHeld_ = interactPending_ = false;
}

void InputState::gainFocus() noexcept { focused_ = true; }

void InputState::setJump(bool pressed) noexcept {
    if (!focused_) return;
    if (pressed && !jumpHeld_) jumpPending_ = true;
    jumpHeld_ = pressed;
}

bool InputState::consumeJump() noexcept {
    const bool pending = focused_ && jumpPending_;
    jumpPending_ = false;
    return pending;
}
void InputState::setInteract(bool pressed) noexcept {
    if (!focused_) return;
    if (pressed && !interactHeld_) interactPending_ = true;
    interactHeld_ = pressed;
}
bool InputState::consumeInteract() noexcept {
    const bool pending=focused_ && interactPending_;
    interactPending_=false;
    return pending;
}

void InputState::reset() noexcept {
    a_ = left_ = d_ = right_ = jumpHeld_ = jumpPending_ = false;
    interactHeld_ = interactPending_ = false;
}

int InputState::horizontalAxis() const noexcept {
    const int moveRight = d_ || right_;
    const int moveLeft = a_ || left_;
    return focused_ ? moveRight - moveLeft : 0;
}
} // namespace roborescue
