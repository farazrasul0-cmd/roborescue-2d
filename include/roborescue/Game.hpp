#pragma once

#include "roborescue/InputState.hpp"
#include "roborescue/Audio.hpp"
#include "roborescue/Player.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/LaboratoryVisuals.hpp"
#include <SFML/Graphics/RenderWindow.hpp>
#include <filesystem>
#include <string>

namespace roborescue {
class Game {
public:
    Game(std::vector<LevelDefinition> levels, const std::filesystem::path& assets);
    void run();
    void smokeTest();

private:
    void handleEvents();
    void openDisplay(bool fullscreen);
    bool displayShortcut(const sf::Event::KeyEvent& key);
    bool fullscreen_=false;
    std::filesystem::path csv_;
    bool resetClock_=false;

    sf::RenderWindow window_;
    InputState input_;
    MissionSession session_;
    LaboratoryVisuals visuals_;
    Audio audio_;
    void resetView();
    bool faceLeft_ = false;
};
} // namespace roborescue
