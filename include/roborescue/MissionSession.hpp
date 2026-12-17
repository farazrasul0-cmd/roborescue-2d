#pragma once
#include "roborescue/World.hpp"
#include <stdexcept>
#include <string>
#include <vector>

namespace roborescue {
enum class MissionState { Menu, Instructions, Playing, Paused, Failed, Complete, Victory };
enum class Sector { Laboratory, Factory, Control };
struct LevelDefinition {
    std::string name;
    TileMap map;
    std::size_t requiredRescues;
    bool smartHounds=false;
    Sector sector=Sector::Laboratory;
    bool practice=false;
};

class MissionSession {
public:
    explicit MissionSession(TileMap map);
    explicit MissionSession(std::vector<LevelDefinition> levels);
    Statistics totals() const noexcept { return banked_+world_.stats(); }
    bool practice() const noexcept { return levels_[levelIndex_].practice; }
    Sector sector() const noexcept { return levels_[levelIndex_].sector; }
    void start(InputState& input);
    void advance(InputState& input);
    void showInstructions() noexcept;
    void pause(InputState& input) noexcept;
    void resume(InputState& input) noexcept;
    void restart(InputState& input);
    void returnToMenu(InputState& input);
    void step(InputState& input, float dt) noexcept;
    [[nodiscard]] MissionState state() const noexcept { return state_; }
    [[nodiscard]] const World& world() const noexcept { return world_; }
    [[nodiscard]] std::size_t levelIndex() const noexcept { return levelIndex_; }
    [[nodiscard]] std::size_t levelCount() const noexcept { return levels_.size(); }
    [[nodiscard]] const std::string& levelName() const noexcept { return levels_[levelIndex_].name; }

private:
    std::vector<LevelDefinition> levels_;
    std::size_t levelIndex_ = 0;
    Statistics banked_;
    World world_;
    MissionState state_ = MissionState::Menu;
};
} // namespace roborescue
