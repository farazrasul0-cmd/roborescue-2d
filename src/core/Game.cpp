#include "roborescue/Game.hpp"
#include "roborescue/Config.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <algorithm>
#include <initializer_list>

namespace roborescue {
namespace {
bool movementKey(sf::Keyboard::Key key, MoveKey& mapped) {
    switch (key) {
    case sf::Keyboard::A: mapped = MoveKey::A; return true;
    case sf::Keyboard::Left: mapped = MoveKey::Left; return true;
    case sf::Keyboard::D: mapped = MoveKey::D; return true;
    case sf::Keyboard::Right: mapped = MoveKey::Right; return true;
    default: return false;
    }
}
} // namespace

Game::Game()
    : window_(sf::VideoMode(config::windowWidth, config::windowHeight),
              "RoboRescue \xE2\x80\x94 Phase 1 Prototype", sf::Style::Titlebar | sf::Style::Close) {
    window_.setVerticalSyncEnabled(true);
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
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Escape) {
                window_.close();
            }
            MoveKey mapped{};
            if (movementKey(event.key.code, mapped)) {
                input_.set(mapped, event.type == sf::Event::KeyPressed);
            }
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
        // Cap catch-up after stalls; simulation always advances in fixed steps.
        accumulator += std::min(elapsed, config::maxFrameSeconds);
        while (accumulator >= config::fixedStepSeconds) {
            player_.update(input_, config::fixedStepSeconds);
            accumulator -= config::fixedStepSeconds;
        }
        render();
    }
}

void Game::render() {
    window_.clear(sf::Color(16, 27, 42));
    sf::RectangleShape ground({static_cast<float>(config::windowWidth),
                               static_cast<float>(config::windowHeight) - config::groundTop});
    ground.setPosition(0.0f, config::groundTop);
    ground.setFillColor(sf::Color(38, 69, 78));
    window_.draw(ground);

    sf::RectangleShape guide({config::rightEdge - config::leftEdge, 3.0f});
    guide.setPosition(config::leftEdge, config::groundTop);
    guide.setFillColor(sf::Color(62, 226, 184));
    window_.draw(guide);

    const float x = player_.x();
    sf::RectangleShape body({config::playerWidth, config::playerHeight - 18.0f});
    body.setPosition(x, config::playerTop + 18.0f);
    body.setFillColor(sf::Color(80, 177, 204));
    body.setOutlineThickness(2.0f);
    body.setOutlineColor(sf::Color(209, 246, 255));
    window_.draw(body);

    sf::RectangleShape head({config::playerWidth - 12.0f, 24.0f});
    head.setPosition(x + 6.0f, config::playerTop);
    head.setFillColor(sf::Color(209, 236, 244));
    window_.draw(head);

    for (float eyeOffset : {15.0f, 34.0f}) {
        sf::CircleShape eye(4.0f);
        eye.setPosition(x + eyeOffset, config::playerTop + 8.0f);
        eye.setFillColor(sf::Color(17, 62, 90));
        window_.draw(eye);
    }
    window_.display();
}
} // namespace roborescue
