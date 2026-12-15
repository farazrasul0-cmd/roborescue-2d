#include "roborescue/Game.hpp"
#include "roborescue/Config.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <algorithm>
#include <array>
#include <cmath>
#include <string>
#include <utility>

namespace roborescue {
namespace {
constexpr const char* title = "RoboRescue";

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

Game::Game(std::vector<LevelDefinition> levels, const std::filesystem::path& assets)
    : window_(sf::VideoMode(config::windowWidth, config::windowHeight), title,
              sf::Style::Titlebar | sf::Style::Close),
      session_(std::move(levels)), visuals_(assets), audio_(assets) {
    window_.setVerticalSyncEnabled(true);
    window_.setKeyRepeatEnabled(false);
    resetView();
}
void Game::resetView() {
    faceLeft_=false;
    visuals_.prepare(session_.world().map(),session_.sector());
    visuals_.reset(session_.world());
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
            if (pressed && event.key.code == sf::Keyboard::Return) {
                const auto old=session_.state();
                session_.start(input_);
                if (old!=session_.state()) resetView();
            }
            if (pressed && event.key.code == sf::Keyboard::I) session_.showInstructions();
            if (pressed && event.key.code == sf::Keyboard::BackSpace &&
                session_.state() == MissionState::Instructions) session_.returnToMenu(input_);
            if (pressed && event.key.code == sf::Keyboard::P) {
                if (session_.state() == MissionState::Playing) session_.pause(input_);
                else session_.resume(input_);
            }
            if (pressed && event.key.code == sf::Keyboard::R &&
                session_.state() != MissionState::Menu) {
                session_.restart(input_); resetView();
            }
            if (pressed && event.key.code == sf::Keyboard::M) {
                session_.returnToMenu(input_); resetView();
            }
            if (pressed && event.key.code == sf::Keyboard::F1) visuals_.nextQuality();
            if (pressed && event.key.code == sf::Keyboard::F2) visuals_.toggleReducedMotion();
            if (pressed && event.key.code == sf::Keyboard::F3) visuals_.adjustBrightness(-1);
            if (pressed && event.key.code == sf::Keyboard::F4) visuals_.adjustBrightness(1);
            if (pressed && event.key.code == sf::Keyboard::F5) visuals_.adjustAmbient(-1);
            if (pressed && event.key.code == sf::Keyboard::F6) visuals_.adjustAmbient(1);
            if (pressed && event.key.code == sf::Keyboard::F9) audio_.adjust(0);
            if (pressed && event.key.code == sf::Keyboard::F10) audio_.adjust(-10);
            if (pressed && event.key.code == sf::Keyboard::F11) audio_.adjust(10);
            if (pressed && event.key.code == sf::Keyboard::F8) visuals_.toggleDebug();
            if (pressed && event.key.code == sf::Keyboard::F7) visuals_.toggleBloom();
            if (pressed && event.key.code == sf::Keyboard::Q &&
                session_.state() == MissionState::Menu) window_.close();
            if (session_.state() != MissionState::Playing) continue;
            if (event.key.code == sf::Keyboard::Space) input_.setJump(pressed);
            if (event.key.code == sf::Keyboard::LShift || event.key.code == sf::Keyboard::RShift)
                input_.setDash(pressed);
            if (event.key.code == sf::Keyboard::F) input_.setPulse(pressed);
            if (event.key.code==sf::Keyboard::E) input_.setTerminal(pressed);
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
        if (window_.hasFocus() && session_.state()==MissionState::Playing)
            visuals_.recordFrame(elapsed);
        handleEvents();
        if (!window_.isOpen()) break;
        audio_.music(window_.hasFocus() && session_.state()==MissionState::Playing,static_cast<int>(session_.sector()));
        if (!window_.hasFocus()) {
            accumulator = 0.0f;
            sf::sleep(sf::milliseconds(16));
            clock.restart();
            continue;
        }
        accumulator += std::min(elapsed, config::maxFrameSeconds);
        while (accumulator >= config::fixedStepSeconds) {
            const bool playing = session_.state() == MissionState::Playing;
            const auto before=session_.world().stats();
            const bool grounded=session_.world().player().grounded();
            const auto terminals=session_.world().online();
            const auto core=session_.world().coreState();
            session_.step(input_, config::fixedStepSeconds);
            if (playing) audio_.update(session_.world(),before,grounded,terminals,core);
            if (playing && session_.state() == MissionState::Playing) {
                if (input_.horizontalAxis() != 0) faceLeft_ = input_.horizontalAxis() < 0;
            }
            if (playing)
                visuals_.step(session_.world(),input_.horizontalAxis()!=0,
                                 faceLeft_,config::fixedStepSeconds);
            accumulator -= config::fixedStepSeconds;
        }
        render();
    }
}

void Game::render() {
    visuals_.render(window_,session_,faceLeft_);
}
} // namespace roborescue
