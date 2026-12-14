#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Audio.hpp"
#include "roborescue/Player.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/Animation.hpp"
#include "roborescue/Art.hpp"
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
    Art art_;
    LaboratoryVisuals laboratory_;
    Audio audio_;
    Animation animation_;
    bool faceLeft_ = false;
};
} // namespace roborescue
