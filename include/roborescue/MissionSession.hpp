#pragma once
#include "roborescue/World.hpp"
#include <stdexcept>

namespace roborescue {
enum class MissionState { Menu, Instructions, Playing, Paused, Failed, Complete };

class MissionSession {
public:
    explicit MissionSession(TileMap map);
    void start(InputState& input);
    void showInstructions() noexcept;
    void pause(InputState& input) noexcept;
    void resume(InputState& input) noexcept;
    void restart(InputState& input);
    void returnToMenu(InputState& input);
    void step(InputState& input, float dt) noexcept;
    [[nodiscard]] MissionState state() const noexcept { return state_; }
    [[nodiscard]] const World& world() const noexcept { return world_; }

private:
    World world_;
    MissionState state_ = MissionState::Menu;
};
} // namespace roborescue
