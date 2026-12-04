#pragma once
#include "roborescue/Animation.hpp"
#include "roborescue/MissionSession.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <string>

namespace roborescue {
// Presentation-only Level 1 slice. World coordinates and collision remain in World.
class LaboratoryVisuals {
public:
    explicit LaboratoryVisuals(const std::filesystem::path& assetRoot);
    void background(sf::RenderWindow& window, float camera) const;
    void tile(sf::RenderWindow& window, int column, int row) const;
    void player(sf::RenderWindow& window, const Player& player,
                AnimationFrame frame, bool faceLeft) const;
    void object(sf::RenderWindow& window, int kind, float x, float y, bool open = false) const;
    void ambience(sf::RenderWindow& window, const World& world, float seconds) const;
    void exitLabel(sf::RenderWindow& window, float x, float y, bool open) const;
    void hud(sf::RenderWindow& window, const MissionSession& session) const;
    void screen(sf::RenderWindow& window, const MissionSession& session) const;
private:
    sf::Texture plate_, far_, middle_, near_, tiles_, player_, rescue_, enemy_, objects_, glow_;
    sf::Font font_;
    void label(sf::RenderWindow& window, const std::string& text,
               float x, float y, unsigned size, sf::Color color, bool bold = false) const;
};
}
