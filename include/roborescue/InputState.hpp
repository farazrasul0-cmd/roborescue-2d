#pragma once

namespace roborescue {
enum class MoveKey { A, Left, D, Right };

class InputState {
public:
    void set(MoveKey key, bool pressed) noexcept;
    void loseFocus() noexcept;
    void gainFocus() noexcept;
    void setJump(bool pressed) noexcept;
    [[nodiscard]] bool consumeJump() noexcept;
    void setInteract(bool pressed) noexcept;
    [[nodiscard]] bool consumeInteract() noexcept;
    void reset() noexcept;
    [[nodiscard]] int horizontalAxis() const noexcept;

private:
    bool focused_ = true;
    bool a_ = false;
    bool left_ = false;
    bool d_ = false;
    bool right_ = false;
    bool jumpHeld_ = false;
    bool jumpPending_ = false;
    bool interactHeld_ = false;
    bool interactPending_ = false;
};
} // namespace roborescue
