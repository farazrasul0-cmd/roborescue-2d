#pragma once

#include "roborescue/Config.hpp"
#include "roborescue/InputState.hpp"

namespace roborescue {
class Player {
public:
    explicit Player(float startX = config::playerStartX) noexcept;
    void update(const InputState& input, float deltaSeconds) noexcept;
    [[nodiscard]] float x() const noexcept { return x_; }

private:
    float x_;
};
} // namespace roborescue
