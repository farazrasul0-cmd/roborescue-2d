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
    void setTerminal(bool down) noexcept { if (focused_) terminal_.set(down); }
    bool consumeTerminal() noexcept { return terminal_.consume(); }
    void setDash(bool down) noexcept { if (focused_) dash_.set(down); }
    void setPulse(bool down) noexcept { if (focused_) pulse_.set(down); }
    bool consumeDash() noexcept { return dash_.consume(); }
    bool consumePulse() noexcept { return pulse_.consume(); }
    void reset() noexcept;
    [[nodiscard]] int horizontalAxis() const noexcept;

private:
    struct Button {
        bool down=false, pending=false;
        void set(bool pressed) noexcept { pending |= pressed && !down; down=pressed; }
        bool consume() noexcept { const bool p=pending; pending=false; return p; }
    };
    Button dash_, pulse_, terminal_;
    bool focused_ = true;
    bool a_ = false;
    bool left_ = false;
    bool d_ = false;
    bool right_ = false;
    bool jumpHeld_ = false;
    bool jumpPending_ = false;
};
} // namespace roborescue
