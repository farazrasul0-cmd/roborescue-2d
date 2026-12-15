#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "roborescue/Game.hpp"
#include "roborescue/Config.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <algorithm>
#include <iostream>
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
    : csv_(assets.parent_path()/"RC2-frames.csv"), window_(sf::VideoMode(config::windowWidth, config::windowHeight), title,
              sf::Style::Titlebar | sf::Style::Close),
      session_(std::move(levels)), visuals_(assets), audio_(assets) {
    // Retain the original logical view, even when the desktop cannot fit the frame.
    const auto desktop=sf::VideoMode::getDesktopMode();
    if (desktop.width>32 && desktop.height>96) {
        const unsigned units=std::min((desktop.width-32)/16,(desktop.height-96)/9);
        if (units && units*16<config::windowWidth) {
            const sf::Vector2u size{16*units,9*units};
            window_.setSize(size);
            window_.setPosition({static_cast<int>((desktop.width-size.x)/2),
                                 static_cast<int>((desktop.height-size.y)/2)});
        }
    }
    window_.setVerticalSyncEnabled(true);
    window_.setKeyRepeatEnabled(false);
    resetView();
}
void Game::resetView() {
    resetClock_=true;
    audio_.stopEffects();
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
            resetClock_=true;
            input_.loseFocus();
        } else if (event.type == sf::Event::GainedFocus) {
            resetClock_=true;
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
                resetClock_=true;
                if (session_.state() == MissionState::Playing) session_.pause(input_);
                else session_.resume(input_);
            }
            if (pressed && event.key.code == sf::Keyboard::R &&
                session_.state() != MissionState::Menu && session_.state()!=MissionState::Instructions) {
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
            if (pressed && event.key.code==sf::Keyboard::LBracket) audio_.adjustMusic(-4);
            if (pressed && event.key.code==sf::Keyboard::RBracket) audio_.adjustMusic(4);
            if (pressed && event.key.code == sf::Keyboard::F9) audio_.adjust(0);
            if (pressed && event.key.code == sf::Keyboard::F10) audio_.adjust(-10);
            if (pressed && event.key.code == sf::Keyboard::F11) audio_.adjust(10);
            if (pressed && event.key.code==sf::Keyboard::F12 && visuals_.diagnostics()) {
                visuals_.exportFrames(csv_);
                resetClock_=true;
            }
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

// Optional CI exercise. Capture actual rendered frames in the caller's working directory.
void Game::smokeTest() {
    if (!window_.isOpen() || !window_.setActive()) throw std::runtime_error("Cannot capture window");
    const unsigned limit=sf::Texture::getMaximumSize();
    auto size=window_.getSize();
    if (size.x>limit) {
        size={limit/16*16,limit/16*9};
        window_.setSize(size);
    }
    sf::Texture capture;
    if (!capture.create(size.x,size.y)) throw std::runtime_error("Cannot allocate capture");
    std::cout<<"Texture limit "<<limit<<std::endl;
    auto draw=[&](const char* path) {
        visuals_.render(window_,session_,false);
        capture.update(window_);
        const auto image=capture.copyToImage();
        window_.display();
        if (!image.saveToFile(path)) throw std::runtime_error("Frame capture failed");
        std::cout<<path<<" shader="<<visuals_.compositing()<<std::endl;
    };
    draw(session_.practice()?"drill-menu.png":"menu.png");
    session_.start(input_);
    resetView();
    for (int tick=0;tick<300;++tick) {
        session_.step(input_,config::fixedStepSeconds);
        visuals_.step(session_.world(),false,false,config::fixedStepSeconds);
    }
    draw(session_.practice()?"drill.png":"high.png");
    visuals_.nextQuality();
    visuals_.nextQuality();
    draw(session_.practice()?"drill-low.png":"low.png");
    window_.close();
}

void Game::run() {
    sf::Clock clock;
    float accumulator=0;
    while (window_.isOpen()) {
        const float elapsed=clock.restart().asSeconds();
        handleEvents();
        if (!window_.isOpen()) break;
        const bool focused=window_.hasFocus();
        const bool playing=session_.state()==MissionState::Playing;
        audio_.music(focused && playing,static_cast<int>(session_.sector()));
        if (!focused) {
            sf::sleep(sf::milliseconds(16));
            continue;
        }
        // Discard time spent suspended, changing scenes or writing a snapshot.
        const bool reset=resetClock_ || !playing;
        resetClock_=false;
        if (reset) { accumulator=0; clock.restart(); }
        else accumulator+=std::min(elapsed, config::maxFrameSeconds);
        const bool trace=visuals_.diagnostics() && !reset;
        FrameSample sample;
        auto milliseconds=[&clock] { return clock.getElapsedTime().asSeconds()*1000.f; };
        const float begin=trace ? milliseconds() : 0;
        while (accumulator>=config::fixedStepSeconds && session_.state()==MissionState::Playing) {
            const auto before=session_.world().stats();
            const bool grounded=session_.world().player().grounded();
            const auto terminals=session_.world().online();
            const auto core=session_.world().coreState();
            session_.step(input_,config::fixedStepSeconds);
            const float startAudio=trace ? milliseconds() : 0;
            audio_.update(session_.world(),before,grounded,terminals,core);
            if (trace) sample.audio+=milliseconds()-startAudio;
            if (input_.horizontalAxis()) faceLeft_=input_.horizontalAxis()<0;
            visuals_.step(session_.world(),input_.horizontalAxis()!=0,faceLeft_,config::fixedStepSeconds);
            accumulator-=config::fixedStepSeconds;
            ++sample.updates;
        }
        const float submit=trace ? milliseconds() : 0;
        visuals_.render(window_,session_,faceLeft_);
        const float present=trace ? milliseconds() : 0;
        window_.display();
        if (trace && session_.state()==MissionState::Playing) {
            sample.ms=milliseconds();
            sample.simulation=std::max(0.f,submit-begin-sample.audio);
            sample.submission=present-submit;
            sample.present=sample.ms-present;
            const auto& p=session_.world().player();
            sample.y=p.y();
            sample.vy=p.velocityY();
            sample.grounded=p.grounded();
            visuals_.recordFrame(sample);
        }
    }
}
} // namespace roborescue
