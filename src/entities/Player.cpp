#include "roborescue/Player.hpp"
#include <algorithm>

namespace roborescue {
Player::Player(float startX) noexcept
    : x_(std::clamp(startX, config::leftEdge, config::rightEdge - config::playerWidth)) {}

void Player::update(const InputState& input, float deltaSeconds) noexcept {
    if (deltaSeconds <= 0.0f) return;
    const float displacement = static_cast<float>(input.horizontalAxis()) * config::playerSpeed * deltaSeconds;
    x_ = std::clamp(x_ + displacement, config::leftEdge, config::rightEdge - config::playerWidth);
}
} // namespace roborescue
