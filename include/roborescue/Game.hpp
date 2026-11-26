#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Player.hpp"
#include <SFML/Graphics/RenderWindow.hpp>

namespace roborescue {
class Game {
public:
    Game();
    void run();

private:
    void handleEvents();
    void render();

    sf::RenderWindow window_;
    InputState input_;
    Player player_;
};
} // namespace roborescue
