#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Player.hpp"
#include "roborescue/MissionSession.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

namespace roborescue {
class Game {
public:
    explicit Game(const std::string& mapPath);
    void run();

private:
    void handleEvents();
    void render();

    sf::RenderWindow window_;
    InputState input_;
    MissionSession session_;
};
} // namespace roborescue
