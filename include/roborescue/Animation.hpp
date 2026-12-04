#pragma once
namespace roborescue {
enum class AnimationFrame { Idle, RunA, RunB, Jump, Fall, Damage };

class Animation {
public:
    void update(float dt, bool grounded, float velocityY, bool moving, bool damaged) noexcept;
    void reset() noexcept;
    [[nodiscard]] AnimationFrame frame() const noexcept { return frame_; }

private:
    float runTime_ = 0.0f;
    AnimationFrame frame_ = AnimationFrame::Idle;
};
} // namespace roborescue
