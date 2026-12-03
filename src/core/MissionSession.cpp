#include "roborescue/MissionSession.hpp"
#include <utility>

namespace roborescue {
MissionSession::MissionSession(TileMap map) : world_(std::move(map)) {
    if (!world_.map().exit() || world_.map().rescues().empty() || world_.map().enemies().empty())
        throw std::runtime_error("Mission map requires an exit, rescue target and patrol enemy");
    for (const Point& enemy : world_.map().enemies()) {
        const int column = static_cast<int>(enemy.x / config::tileSize);
        const int supportRow = static_cast<int>(enemy.y / config::tileSize) + 1;
        if (!world_.map().solid(column, supportRow))
            throw std::runtime_error("Patrol marker has no solid supporting platform");
    }
}

void MissionSession::start(InputState& input) {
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
    world_.restart(input);
    state_ = MissionState::Menu;
}
void MissionSession::step(InputState& input, float dt) noexcept {
    if (state_ != MissionState::Playing) return;
    world_.step(input, dt);
    if (world_.failed()) state_ = MissionState::Failed;
    else if (world_.complete()) state_ = MissionState::Complete;
}
} // namespace roborescue
