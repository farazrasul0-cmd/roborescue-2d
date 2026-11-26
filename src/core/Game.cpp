#include "roborescue/Game.hpp"
#include "roborescue/Config.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <algorithm>
#include <array>
#include <string>

namespace roborescue {
namespace {
constexpr const char* title = "RoboRescue - Phase 2 Prototype";

bool movementKey(sf::Keyboard::Key key, MoveKey& mapped) {
    switch (key) {
    case sf::Keyboard::A: mapped = MoveKey::A; return true;
    case sf::Keyboard::Left: mapped = MoveKey::Left; return true;
    case sf::Keyboard::D: mapped = MoveKey::D; return true;
    case sf::Keyboard::Right: mapped = MoveKey::Right; return true;
    default: return false;
    }
}

// Five-column bitmap letters avoid any font asset or machine-specific font path.
std::array<const char*, 7> glyph(char c) {
    switch (c) {
    case 'A': return {"01110","10001","10001","11111","10001","10001","10001"};
    case 'C': return {"01111","10000","10000","10000","10000","10000","01111"};
    case 'D': return {"11110","10001","10001","10001","10001","10001","11110"};
    case 'E': return {"11111","10000","10000","11110","10000","10000","11111"};
    case 'F': return {"11111","10000","10000","11110","10000","10000","10000"};
    case 'G': return {"01111","10000","10000","10111","10001","10001","01111"};
    case 'H': return {"10001","10001","10001","11111","10001","10001","10001"};
    case 'I': return {"11111","00100","00100","00100","00100","00100","11111"};
    case 'L': return {"10000","10000","10000","10000","10000","10000","11111"};
    case 'M': return {"10001","11011","10101","10101","10001","10001","10001"};
    case 'N': return {"10001","11001","10101","10011","10001","10001","10001"};
    case 'O': return {"01110","10001","10001","10001","10001","10001","01110"};
    case 'P': return {"11110","10001","10001","11110","10000","10000","10000"};
    case 'R': return {"11110","10001","10001","11110","10100","10010","10001"};
    case 'S': return {"01111","10000","10000","01110","00001","00001","11110"};
    case 'T': return {"11111","00100","00100","00100","00100","00100","00100"};
    case 'U': return {"10001","10001","10001","10001","10001","10001","01110"};
    case 'V': return {"10001","10001","10001","10001","10001","01010","00100"};
    case 'X': return {"10001","10001","01010","00100","01010","10001","10001"};
    case 'Y': return {"10001","10001","01010","00100","00100","00100","00100"};
    case '0': return {"01110","10011","10101","10101","11001","10001","01110"};
    case '1': return {"00100","01100","00100","00100","00100","00100","01110"};
    case '2': return {"01110","10001","00001","00110","01000","10000","11111"};
    case '3': return {"11110","00001","00001","01110","00001","00001","11110"};
    case '4': return {"10010","10010","10010","11111","00010","00010","00010"};
    case '5': return {"11111","10000","11110","00001","00001","10001","01110"};
    case '/': return {"00001","00001","00010","00100","01000","10000","10000"};
    case ':': return {"00000","00100","00100","00000","00100","00100","00000"};
    default: return {"00000","00000","00000","00000","00000","00000","00000"};
    }
}

void drawText(sf::RenderWindow& window, const std::string& text, float x, float y,
              float scale, sf::Color color) {
    sf::RectangleShape pixel({scale, scale});
    pixel.setFillColor(color);
    for (char c : text) {
        auto rows = glyph(c);
        for (int row = 0; row < 7; ++row)
            for (int column = 0; column < 5; ++column)
                if (rows[static_cast<std::size_t>(row)][column] == '1') {
                    pixel.setPosition(x + column * scale, y + row * scale);
                    window.draw(pixel);
                }
        x += 6.0f * scale;
    }
}
} // namespace

Game::Game(const std::string& mapPath)
    : window_(sf::VideoMode(config::windowWidth, config::windowHeight), title,
              sf::Style::Titlebar | sf::Style::Close),
      world_(TileMap::fromFile(mapPath)) {
    window_.setVerticalSyncEnabled(true);
    window_.setKeyRepeatEnabled(false);
}

void Game::handleEvents() {
    sf::Event event{};
    while (window_.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window_.close();
        } else if (event.type == sf::Event::LostFocus) {
            input_.loseFocus();
        } else if (event.type == sf::Event::GainedFocus) {
            input_.gainFocus();
        } else if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased) {
            const bool pressed = event.type == sf::Event::KeyPressed;
            if (pressed && event.key.code == sf::Keyboard::Escape) window_.close();
            if (pressed && event.key.code == sf::Keyboard::R) {
                world_.restart(input_);
                window_.setTitle(title);
            }
            if (event.key.code == sf::Keyboard::Space) input_.setJump(pressed);
            MoveKey mapped{};
            if (movementKey(event.key.code, mapped)) input_.set(mapped, pressed);
        }
    }
}

void Game::run() {
    sf::Clock clock;
    float accumulator = 0.0f;
    while (window_.isOpen()) {
        const float elapsed = clock.restart().asSeconds();
        handleEvents();
        if (!window_.isOpen()) break;
        if (!window_.hasFocus()) {
            accumulator = 0.0f;
            sf::sleep(sf::milliseconds(16));
            clock.restart();
            continue;
        }
        accumulator += std::min(elapsed, config::maxFrameSeconds);
        while (accumulator >= config::fixedStepSeconds) {
            world_.step(input_, config::fixedStepSeconds);
            accumulator -= config::fixedStepSeconds;
        }
        if (world_.failed()) window_.setTitle("RoboRescue - System Offline - Press R to Restart");
        render();
    }
}

void Game::render() {
    const TileMap& map = world_.map();
    const Player& player = world_.player();
    const float camera = cameraX(player.x() + config::playerWidth / 2.0f,
                                 map.pixelWidth(), static_cast<float>(config::windowWidth));
    sf::View worldView(sf::FloatRect(camera, 0.0f, static_cast<float>(config::windowWidth),
                                    static_cast<float>(config::windowHeight)));
    window_.setView(worldView);
    window_.clear(sf::Color(15, 27, 43));

    sf::RectangleShape tile({config::tileSize * 1.0f, config::tileSize * 1.0f});
    for (int row = 0; row < map.height(); ++row) {
        for (int column = 0; column < map.width(); ++column) {
            if (map.at(column, row) != '#') continue;
            tile.setPosition(column * config::tileSize * 1.0f, row * config::tileSize * 1.0f);
            tile.setFillColor(row >= 20 ? sf::Color(44, 77, 83) : sf::Color(61, 107, 119));
            window_.draw(tile);
        }
    }
    for (const Point& hazard : map.hazards()) {
        sf::ConvexShape warning(3);
        warning.setPoint(0, {0.0f, 30.0f});
        warning.setPoint(1, {16.0f, 2.0f});
        warning.setPoint(2, {32.0f, 30.0f});
        warning.setPosition(hazard.x, hazard.y);
        warning.setFillColor(sf::Color(245, 85, 75));
        window_.draw(warning);
    }
    for (std::size_t i = 0; i < map.energy().size(); ++i) {
        if (!world_.pickupActive(i)) continue;
        sf::CircleShape cell(10.0f);
        cell.setPosition(map.energy()[i].x + 6.0f, map.energy()[i].y + 6.0f);
        cell.setFillColor(sf::Color(245, 205, 60));
        window_.draw(cell);
    }
    sf::RectangleShape body({config::playerWidth, config::playerHeight - 18.0f});
    body.setPosition(player.x(), player.y() + 18.0f);
    body.setFillColor(world_.invulnerability() > 0 ? sf::Color(250, 170, 170) : sf::Color(80, 177, 204));
    window_.draw(body);
    sf::RectangleShape head({config::playerWidth - 12.0f, 24.0f});
    head.setPosition(player.x() + 6.0f, player.y());
    head.setFillColor(sf::Color(209, 236, 244));
    window_.draw(head);
    for (float offset : {15.0f, 34.0f}) {
        sf::CircleShape eye(4.0f);
        eye.setPosition(player.x() + offset, player.y() + 8.0f);
        eye.setFillColor(sf::Color(17, 62, 90));
        window_.draw(eye);
    }

    window_.setView(window_.getDefaultView());
    sf::RectangleShape panel({310.0f, 86.0f});
    panel.setPosition(12.0f, 12.0f);
    panel.setFillColor(sf::Color(7, 14, 25, 225));
    window_.draw(panel);
    drawText(window_, "HP " + std::to_string(world_.health()), 24.0f, 24.0f, 2.0f, sf::Color::White);
    drawText(window_, "ENERGY " + std::to_string(world_.energy()) + "/100", 24.0f, 56.0f,
             2.0f, sf::Color(245, 205, 60));
    if (world_.failed()) {
        sf::RectangleShape overlay({820.0f, 125.0f});
        overlay.setPosition(230.0f, 270.0f);
        overlay.setFillColor(sf::Color(55, 18, 25, 230));
        window_.draw(overlay);
        drawText(window_, "SYSTEM OFFLINE", 270.0f, 295.0f, 4.0f, sf::Color::White);
        drawText(window_, "PRESS R TO RESTART", 300.0f, 355.0f, 2.0f, sf::Color::White);
    }
    window_.display();
}
} // namespace roborescue
