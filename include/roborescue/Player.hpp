#pragma once

#include "roborescue/Config.hpp"
#include "roborescue/InputState.hpp"
#include "roborescue/TileMap.hpp"

namespace roborescue {
class Player {
public:
    explicit Player(float startX = config::playerStartX) noexcept;
    void update(const InputState& input, float deltaSeconds) noexcept;
    void step(InputState& input, const TileMap& map, float deltaSeconds,
              const Rect* deck=nullptr, float carry=0, int dashDirection=0, float verticalCarry=0) noexcept;
    void reset(float x, float y) noexcept;
    [[nodiscard]] float x() const noexcept { return x_; }
    [[nodiscard]] float y() const noexcept { return y_; }
    [[nodiscard]] float velocityY() const noexcept { return velocityY_; }
    [[nodiscard]] bool grounded() const noexcept { return grounded_; }
    [[nodiscard]] Rect bounds() const noexcept { return {x_, y_, config::playerWidth, config::playerHeight}; }

private:
    float x_;
    float y_ = config::playerTop;
    float velocityY_ = 0.0f;
    bool grounded_ = false;
};
} // namespace roborescue
