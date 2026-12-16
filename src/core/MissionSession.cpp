#include "roborescue/MissionSession.hpp"
#include <utility>

namespace roborescue {
namespace {
std::vector<LevelDefinition> validated(std::vector<LevelDefinition> levels) {
    if (levels.empty()) throw std::runtime_error("Mission requires at least one level");
    for (const LevelDefinition& level : levels) {
        const TileMap& map = level.map;
        if (level.name.empty() || !map.exit() || map.rescues().empty() || (map.enemies().empty() && !(level.practice && levels.size()==1)) ||
            (level.requiredRescues != 0 && level.requiredRescues != map.rescues().size()))
            throw std::runtime_error("Invalid level resources or rescue count: " + level.name);
        for (const Point& enemy : map.enemies()) {
        const int column = static_cast<int>(enemy.x / config::tileSize);
        const int supportRow = static_cast<int>(enemy.y / config::tileSize) + 1;
        if (!map.solid(column, supportRow))
            throw std::runtime_error("Patrol marker has no solid supporting platform");
        }
    }
    return levels;
}
}
MissionSession::MissionSession(TileMap map)
    : MissionSession(std::vector<LevelDefinition>{{"LABORATORY", std::move(map), 0}}) {}

MissionSession::MissionSession(std::vector<LevelDefinition> levels)
    : levels_(validated(std::move(levels))), world_(levels_.front().map,levels_.front().smartHounds) {}

void MissionSession::advance(InputState& input) {
    if (state_ != MissionState::Complete || levelIndex_ + 1 >= levels_.size()) return;
    banked_=totals();
    ++levelIndex_;
    world_ = World(levels_[levelIndex_].map,levels_[levelIndex_].smartHounds);
    input.reset();
    state_ = MissionState::Playing;
}

void MissionSession::start(InputState& input) {
    if (state_ == MissionState::Complete && levelIndex_ + 1 < levels_.size()) {
        advance(input);
        return;
    }
    if (state_ == MissionState::Victory) {
        returnToMenu(input);
    }
    if (state_ != MissionState::Menu && state_ != MissionState::Instructions &&
        state_ != MissionState::Complete) return;
    restart(input);
}
void MissionSession::showInstructions() noexcept {
    if (state_ == MissionState::Menu) state_ = MissionState::Instructions;
}
void MissionSession::pause(InputState& input) noexcept {
    if (state_ == MissionState::Playing) { input.reset(); state_ = MissionState::Paused; }
}
void MissionSession::resume(InputState& input) noexcept {
    if (state_ == MissionState::Paused) { input.reset(); state_ = MissionState::Playing; }
}
void MissionSession::restart(InputState& input) {
    world_.restart(input);
    state_ = MissionState::Playing;
}
void MissionSession::returnToMenu(InputState& input) {
    banked_={};
    levelIndex_ = 0;
    world_ = World(levels_.front().map,levels_.front().smartHounds);
    input.reset();
    state_ = MissionState::Menu;
}
void MissionSession::step(InputState& input, float dt) noexcept {
    if (state_ != MissionState::Playing) return;
    world_.step(input, dt);
    if (world_.failed()) state_ = MissionState::Failed;
    else if (world_.complete())
        state_ = practice() || (levels_.size() > 1 && levelIndex_ + 1 == levels_.size()) ?
                 MissionState::Victory : MissionState::Complete;
}
} // namespace roborescue
