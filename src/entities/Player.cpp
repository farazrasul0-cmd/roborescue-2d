#include "roborescue/Player.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
Player::Player(float startX) noexcept
    : x_(std::clamp(startX, config::leftEdge, config::rightEdge - config::playerWidth)) {}

void Player::update(const InputState& input, float deltaSeconds) noexcept {
    if (deltaSeconds <= 0.0f) return;
    const float displacement = static_cast<float>(input.horizontalAxis()) * config::playerSpeed * deltaSeconds;
    x_ = std::clamp(x_ + displacement, config::leftEdge, config::rightEdge - config::playerWidth);
}

void Player::reset(float x, float y) noexcept {
    x_ = x;
    y_ = y;
    velocityY_ = 0.0f;
    grounded_ = false;
}

void Player::step(InputState& input, const TileMap& map, float dt, const Rect* deck, float carry, int dashDirection, float verticalCarry) noexcept {
    if (dt <= 0.0f) return;
    const bool jump = input.consumeJump();
    if (jump && grounded_) {
        velocityY_ = config::jumpVelocity;
        grounded_ = false;
    }

    const float oldFeet=y_+config::playerHeight;
    if (deck && grounded_ && std::abs(oldFeet-(deck->y-verticalCarry))<0.001f &&
        x_<deck->x+deck->width && x_+config::playerWidth>deck->x) y_+=verticalCarry;
    const float previousFeet = y_ + config::playerHeight;
    const bool riding = grounded_ && deck && std::abs(previousFeet-deck->y)<0.001f &&
        x_ < deck->x-carry+deck->width && x_+config::playerWidth > deck->x-carry;
    const float speed = dashDirection ? dashDirection*450.0f : input.horizontalAxis()*config::playerSpeed;
    const float dx = (riding ? carry : 0.0f) + speed*dt;
    x_ += dx;
    const Rect horizontal = bounds();
    const int left = static_cast<int>(std::floor(horizontal.x / config::tileSize));
    const int right = static_cast<int>(std::floor((horizontal.x + horizontal.width - 0.001f) / config::tileSize));
    const int top = static_cast<int>(std::floor(horizontal.y / config::tileSize));
    const int bottom = static_cast<int>(std::floor((horizontal.y + horizontal.height - 0.001f) / config::tileSize));
    for (int row = top; row <= bottom; ++row) {
        for (int column = left; column <= right; ++column) {
            if (!map.solid(column, row)) continue;
            if (dx > 0.0f) x_ = std::min(x_, column * config::tileSize - config::playerWidth);
            if (dx < 0.0f) x_ = std::max(x_, (column + 1) * config::tileSize * 1.0f);
        }
    }
    x_ = std::clamp(x_, 0.0f, map.pixelWidth() - config::playerWidth);

    velocityY_ = std::min(velocityY_ + config::gravity * dt, config::maxFallSpeed);
    y_ += velocityY_ * dt;
    grounded_ = false;
    const Rect vertical = bounds();
    // A one-way deck catches a descending foot crossing, never pushes from below.
    if (deck && oldFeet<=deck->y-verticalCarry+0.001f && vertical.y+vertical.height>=deck->y &&
        velocityY_>=0 && x_<deck->x+deck->width && x_+config::playerWidth>deck->x &&
        !map.intersectsSolid({x_,deck->y-config::playerHeight,config::playerWidth,config::playerHeight})) {
        y_=deck->y-config::playerHeight;
        velocityY_=0;
        grounded_=true;
    }
    const int vleft = static_cast<int>(std::floor(vertical.x / config::tileSize));
    const int vright = static_cast<int>(std::floor((vertical.x + vertical.width - 0.001f) / config::tileSize));
    const int vtop = static_cast<int>(std::floor(vertical.y / config::tileSize));
    const int vbottom = static_cast<int>(std::floor((vertical.y + vertical.height - 0.001f) / config::tileSize));
    for (int row = vtop; row <= vbottom; ++row) {
        for (int column = vleft; column <= vright; ++column) {
            if (!map.solid(column, row)) continue;
            if (velocityY_ > 0.0f) {
                y_ = std::min(y_, row * config::tileSize - config::playerHeight);
                grounded_ = true;
            } else if (velocityY_ < 0.0f) {
                y_ = std::max(y_, (row + 1) * config::tileSize * 1.0f);
            }
            velocityY_ = 0.0f;
        }
    }
}
} // namespace roborescue
