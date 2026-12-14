#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Audio.hpp"
#include "roborescue/Player.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/Animation.hpp"
#include "roborescue/LaboratoryVisuals.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <filesystem>
#include <string>

namespace roborescue {
class Game {
public:
    Game(std::vector<LevelDefinition> levels, const std::filesystem::path& assets);
    void run();

private:
    void handleEvents();
    void render();

    sf::RenderWindow window_;
    InputState input_;
    MissionSession session_;
    LaboratoryVisuals visuals_;
    Audio audio_;
    void resetView();
    bool faceLeft_ = false;
};
} // namespace roborescue
