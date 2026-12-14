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

struct Palette { sf::Color sky, distant, middle, platform, ground, accent; };
Palette palette(std::size_t level) {
    if (level == 1) return {{17,21,30},{31,43,53},{48,60,65},{87,92,94},
                            {60,68,72},{228,157,59}};
    if (level == 2) return {{13,18,33},{24,34,60},{39,52,76},{70,87,109},
                            {39,54,72},{210,68,82}};
    return {{14,28,44},{27,48,63},{42,69,78},{67,103,121},
            {41,75,87},{204,72,84}};
}

// Repeated screen-space silhouettes cover the viewport at both parallax speeds.
void drawBackground(sf::RenderWindow& window, std::size_t level, float camera) {
    const Palette colors = palette(level);
    window.setView(window.getDefaultView());
    window.clear(colors.sky);
    struct Layer { float factor, spacing; sf::Color color; float base; };
    const std::array<Layer, 2> layers{{
        {0.2f, 192.0f, colors.distant, 480.0f},
        {0.5f, 128.0f, colors.middle, 555.0f}
    }};
    for (const auto& layer : layers) {
        const float offset = std::fmod(camera * layer.factor, layer.spacing);
        for (int column=-1; column<static_cast<int>(config::windowWidth/layer.spacing)+2; ++column) {
            sf::RectangleShape structure({layer.spacing*0.68f, static_cast<float>(config::windowHeight)-layer.base});
            structure.setPosition(column*layer.spacing-offset,layer.base);
            structure.setFillColor(layer.color);
            window.draw(structure);
            sf::RectangleShape light({8.0f,36.0f});
            light.setPosition(column*layer.spacing-offset+18.0f,layer.base+32.0f);
            light.setFillColor(colors.accent);
            window.draw(light);
        }
    }
}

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
    case 'B': return {"11110","10001","10001","11110","10001","10001","11110"};
    case 'C': return {"01111","10000","10000","10000","10000","10000","01111"};
    case 'D': return {"11110","10001","10001","10001","10001","10001","11110"};
    case 'E': return {"11111","10000","10000","11110","10000","10000","11111"};
    case 'F': return {"11111","10000","10000","11110","10000","10000","10000"};
    case 'G': return {"01111","10000","10000","10111","10001","10001","01111"};
    case 'H': return {"10001","10001","10001","11111","10001","10001","10001"};
    case 'I': return {"11111","00100","00100","00100","00100","00100","11111"};
    case 'J': return {"00111","00010","00010","00010","10010","10010","01100"};
    case 'K': return {"10001","10010","10100","11000","10100","10010","10001"};
    case 'L': return {"10000","10000","10000","10000","10000","10000","11111"};
    case 'M': return {"10001","11011","10101","10101","10001","10001","10001"};
    case 'N': return {"10001","11001","10101","10011","10001","10001","10001"};
    case 'O': return {"01110","10001","10001","10001","10001","10001","01110"};
    case 'P': return {"11110","10001","10001","11110","10000","10000","10000"};
    case 'Q': return {"01110","10001","10001","10001","10101","10010","01101"};
    case 'R': return {"11110","10001","10001","11110","10100","10010","10001"};
    case 'S': return {"01111","10000","10000","01110","00001","00001","11110"};
    case 'T': return {"11111","00100","00100","00100","00100","00100","00100"};
    case 'U': return {"10001","10001","10001","10001","10001","10001","01110"};
    case 'V': return {"10001","10001","10001","10001","10001","01010","00100"};
    case 'W': return {"10001","10001","10001","10101","10101","10101","01010"};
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

Game::Game(std::vector<LevelDefinition> levels, const std::filesystem::path& assets)
    : window_(sf::VideoMode(config::windowWidth, config::windowHeight), title,
              sf::Style::Titlebar | sf::Style::Close),
      session_(std::move(levels)), laboratory_(assets), audio_(assets) {
    window_.setVerticalSyncEnabled(true);
    window_.setKeyRepeatEnabled(false);
    laboratory_.prepare(session_.world().map());
    laboratory_.reset(session_.world());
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
                session_.start(input_);
                animation_.reset();
                if (session_.levelIndex() == 0) laboratory_.reset(session_.world());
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
                session_.restart(input_); animation_.reset();
                if (session_.levelIndex() == 0) laboratory_.reset(session_.world());
            }
            if (pressed && event.key.code == sf::Keyboard::M) {
                session_.returnToMenu(input_); animation_.reset();
                laboratory_.reset(session_.world());
            }
            if (pressed && event.key.code == sf::Keyboard::F1) laboratory_.nextQuality();
            if (pressed && event.key.code == sf::Keyboard::F2) laboratory_.toggleReducedMotion();
            if (pressed && event.key.code == sf::Keyboard::F3) laboratory_.adjustBrightness(-1);
            if (pressed && event.key.code == sf::Keyboard::F4) laboratory_.adjustBrightness(1);
            if (pressed && event.key.code == sf::Keyboard::F5) laboratory_.adjustAmbient(-1);
            if (pressed && event.key.code == sf::Keyboard::F6) laboratory_.adjustAmbient(1);
            if (pressed && event.key.code == sf::Keyboard::F9) audio_.adjust(0);
            if (pressed && event.key.code == sf::Keyboard::F10) audio_.adjust(-10);
            if (pressed && event.key.code == sf::Keyboard::F11) audio_.adjust(10);
            if (pressed && event.key.code == sf::Keyboard::F8) laboratory_.toggleDebug();
            if (pressed && event.key.code == sf::Keyboard::F7) laboratory_.toggleBloom();
            if (pressed && event.key.code == sf::Keyboard::Q &&
                session_.state() == MissionState::Menu) window_.close();
            if (session_.state() != MissionState::Playing) continue;
            if (event.key.code == sf::Keyboard::Space) input_.setJump(pressed);
            if (event.key.code == sf::Keyboard::LShift || event.key.code == sf::Keyboard::RShift)
                input_.setDash(pressed);
            if (event.key.code == sf::Keyboard::F) input_.setPulse(pressed);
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
        audio_.music(window_.hasFocus() && session_.levelIndex()==0 && session_.state()==MissionState::Playing);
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
            session_.step(input_, config::fixedStepSeconds);
            if (playing) audio_.update(session_.world(),before,grounded);
            if (playing && session_.state() == MissionState::Playing) {
                if (input_.horizontalAxis() != 0) faceLeft_ = input_.horizontalAxis() < 0;
                const Player& player = session_.world().player();
                animation_.update(config::fixedStepSeconds, player.grounded(), player.velocityY(),
                                  input_.horizontalAxis() != 0, session_.world().invulnerability() > 0);
            }
            if (playing && session_.levelIndex() == 0)
                laboratory_.step(session_.world(),input_.horizontalAxis()!=0,
                                 faceLeft_,config::fixedStepSeconds);
            accumulator -= config::fixedStepSeconds;
        }
        render();
    }
}

void Game::render() {
    if (session_.levelIndex() == 0) {
        laboratory_.render(window_,session_,faceLeft_);
        return;
    }
    const TileMap& map = session_.world().map();
    const Player& player = session_.world().player();
    const float camera = cameraX(player.x() + config::playerWidth / 2.0f,
                                 map.pixelWidth(), static_cast<float>(config::windowWidth));
    const sf::View worldView(sf::FloatRect(camera, 0.0f, static_cast<float>(config::windowWidth),
                                          static_cast<float>(config::windowHeight)));
    drawBackground(window_, session_.levelIndex(), camera);
    if (session_.state() == MissionState::Menu || session_.state() == MissionState::Instructions) {
        window_.setView(window_.getDefaultView());
        drawText(window_, "ROBORESCUE", 230.0f, 125.0f, 8.0f, sf::Color(209, 236, 244));
        if (session_.state() == MissionState::Menu) {
            drawText(window_, "ENTER START GAME", 310.0f, 325.0f, 4.0f, sf::Color::White);
            drawText(window_, "I INSTRUCTIONS", 350.0f, 390.0f, 3.0f, sf::Color::White);
            drawText(window_, "Q EXIT", 500.0f, 460.0f, 3.0f, sf::Color::White);
        } else {
            drawText(window_, "A D MOVE  SPACE JUMP", 240.0f, 320.0f, 3.0f, sf::Color::White);
            drawText(window_, "P PAUSE  R RESTART", 260.0f, 380.0f, 3.0f, sf::Color::White);
            drawText(window_, "RESCUE ROBOT THEN EXIT", 210.0f, 440.0f, 3.0f, sf::Color::White);
            drawText(window_, "ENTER START  BACKSPACE MENU", 260.0f, 510.0f, 2.0f, sf::Color::White);
        }
        window_.display();
        return;
    }
    window_.setView(worldView);
    const Palette colors = palette(session_.levelIndex());
    sf::RectangleShape tile({config::tileSize * 1.0f, config::tileSize * 1.0f});
    for (int row = 0; row < map.height(); ++row)
        for (int column = 0; column < map.width(); ++column) {
            if (map.at(column, row) != '#') continue;
            tile.setPosition(column * config::tileSize * 1.0f, row * config::tileSize * 1.0f);
            tile.setFillColor(row >= 20 ? colors.ground : colors.platform);
            window_.draw(tile);
            sf::RectangleShape edge({config::tileSize * 1.0f, 3.0f});
            edge.setPosition(tile.getPosition());
            edge.setFillColor(colors.accent);
            window_.draw(edge);
        }
    for (const Point& hazard : map.hazards())
        window_.draw(art_.sprite(Art::Hazard,hazard.x,hazard.y-16.0f,2.0f));
    for (std::size_t i = 0; i < map.energy().size(); ++i)
        if (session_.world().pickupActive(i))
            window_.draw(art_.sprite(Art::Energy,map.energy()[i].x+4.0f,map.energy()[i].y-4.0f,1.5f));
    for (std::size_t i = 0; i < map.rescues().size(); ++i)
        if (session_.world().rescueActive(i))
            window_.draw(art_.sprite(Art::Rescue,map.rescues()[i].x+4.0f,
                                     map.rescues()[i].y-4.0f,1.5f));
    for (const World::EnemyView enemy : session_.world().enemies())
        window_.draw(art_.sprite(Art::Patrol,enemy.x,enemy.y-8.0f,1.5f));
    if (map.exit()) {
        const bool open = session_.world().rescued() == map.rescues().size();
        window_.draw(art_.sprite(open ? Art::DoorOpen : Art::DoorLocked,
                                 map.exit()->x-8.0f,map.exit()->y-40.0f));
        drawText(window_, open ? "OPEN" : "LOCKED",
                 map.exit()->x - 20.0f, map.exit()->y - 60.0f, 2.0f, sf::Color::White);
    }
    window_.draw(art_.sprite(static_cast<Art::Frame>(animation_.frame()),
                             player.x()+4.0f,player.y(),3.0f,faceLeft_));
    window_.setView(window_.getDefaultView());
    sf::RectangleShape panel({430.0f, 155.0f});
    panel.setPosition(12.0f, 12.0f);
    panel.setFillColor(sf::Color(7, 14, 25, 225));
    window_.draw(panel);
    drawText(window_, "LEVEL " + std::to_string(session_.levelIndex()+1) + " " + session_.levelName(),
             24.0f,24.0f,2.0f,sf::Color::White);
    drawText(window_, "HP " + std::to_string(session_.world().health()), 24.0f, 56.0f, 2.0f, sf::Color::White);
    drawText(window_, "ENERGY " + std::to_string(session_.world().energy()) + "/100", 24.0f, 88.0f,
             2.0f, sf::Color(245, 205, 60));
    drawText(window_, "RESCUES " + std::to_string(session_.world().rescued()) + "/" +
             std::to_string(map.rescues().size()), 24.0f, 120.0f, 2.0f, sf::Color::White);
    if (session_.state() != MissionState::Playing) {
        sf::RectangleShape overlay({820.0f, 205.0f});
        overlay.setPosition(230.0f, 270.0f);
        overlay.setFillColor(sf::Color(55, 18, 25, 230));
        window_.draw(overlay);
        const MissionState state = session_.state();
        drawText(window_, state == MissionState::Paused ? "PAUSED" :
                 state == MissionState::Failed ? "MISSION FAILED" :
                 state == MissionState::Victory ? "RESCUE MISSION COMPLETE" : "MISSION COMPLETE",
                 260.0f, 295.0f, 3.0f, sf::Color::White);
        const Statistics stats=session_.totals();
        drawText(window_,"SCORE "+std::to_string(stats.score())+"  TIME "+std::to_string(stats.ticks/60)+
                 " S  RESCUES "+std::to_string(stats.rescues)+"  CELLS "+std::to_string(stats.cells),
                 270,335,2,sf::Color::White);
        drawText(window_,"DAMAGE "+std::to_string(stats.damage)+"  DASH "+std::to_string(stats.dashes)+
                 "  EMP "+std::to_string(stats.pulses),270,370,2,sf::Color::White);
        drawText(window_, state == MissionState::Paused ? "P RESUME  R RESTART  M MENU" :
                 state == MissionState::Failed ? "R RESTART  M MENU" :
                 state == MissionState::Victory ? "ALL 3 LEVELS DONE  ENTER REPLAY  M MENU" :
                 "ENTER NEXT LEVEL  R RESTART  M MENU",
                 270.0f, 425.0f, 2.0f, sf::Color::White);
    }
    window_.display();
}
} // namespace roborescue
