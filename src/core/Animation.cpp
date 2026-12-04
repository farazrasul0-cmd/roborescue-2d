#include "roborescue/Animation.hpp"
#include <cmath>

namespace roborescue {
void Animation::reset() noexcept { runTime_ = 0.0f; frame_ = AnimationFrame::Idle; }
void Animation::update(float dt, bool grounded, float velocityY, bool moving, bool damaged) noexcept {
    if (dt <= 0.0f) return;
    if (moving && grounded) runTime_ += dt;
    else runTime_ = 0.0f;
    if (damaged) frame_ = AnimationFrame::Damage;
    else if (!grounded) frame_ = velocityY < 0.0f ? AnimationFrame::Jump : AnimationFrame::Fall;
    else if (moving) frame_ = std::fmod(runTime_, 0.24f) < 0.12f ?
                              AnimationFrame::RunA : AnimationFrame::RunB;
    else frame_ = AnimationFrame::Idle;
}
} // namespace roborescue
