#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Player.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/Animation.hpp"
#include "roborescue/Art.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace roborescue {
class Game {
public:
    explicit Game(std::vector<LevelDefinition> levels);
    void run();

private:
    void handleEvents();
    void render();

    sf::RenderWindow window_;
    InputState input_;
    MissionSession session_;
    Art art_;
    Animation animation_;
    bool faceLeft_ = false;
};
} // namespace roborescue
