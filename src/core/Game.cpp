#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "roborescue/Game.hpp"
#include "roborescue/Config.hpp"
#include "roborescue/Display.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/System/Sleep.hpp>
#include <algorithm>
#include <iostream>
#include <string>
#include <utility>

namespace roborescue {
namespace {
constexpr const char* title = "RoboRescue";

sf::VideoMode initialMode() {
    const auto desktop=sf::VideoMode::getDesktopMode();
    const auto area=windowArea(desktop.width,desktop.height);
    return {area.width,area.height,desktop.bitsPerPixel};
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

} // namespace

Game::Game(std::vector<LevelDefinition> levels, const std::filesystem::path& assets)
    : csv_(assets.parent_path()/"RC3-frames.csv"),
      window_(initialMode(),title,sf::Style::Default),
      session_(std::move(levels)), visuals_(assets), audio_(assets) {
    openDisplay(false);
    resetView();
}

void Game::openDisplay(bool fullscreen) {
    const auto desktop=sf::VideoMode::getDesktopMode();
    const auto area=fullscreen ? DisplayArea{0,0,desktop.width,desktop.height}
                               : windowArea(desktop.width,desktop.height);
    // Borderless fullscreen keeps the monitor's current resolution and refresh rate.
    const sf::Uint32 style=fullscreen ? sf::Style::None : sf::Style::Default;
    if (fullscreen!=fullscreen_ || !window_.isOpen())
        window_.create(sf::VideoMode(area.width,area.height,desktop.bitsPerPixel),title,style);
    if (!window_.isOpen()) {
        if (fullscreen) return openDisplay(false);
        throw std::runtime_error("Cannot open display");
    }
    window_.resetGLStates();
    window_.setPosition({static_cast<int>(area.left),static_cast<int>(area.top)});
    window_.setMouseCursorVisible(!fullscreen);
    window_.setVerticalSyncEnabled(true);
    window_.setKeyRepeatEnabled(false);
    fullscreen_=fullscreen;
    visuals_.setFullscreen(fullscreen);
    // Drop stale key edges and elapsed window-creation time, never reset the mission.
    input_.reset();
    input_.gainFocus();
    resetClock_=true;
}

bool Game::displayShortcut(const sf::Event::KeyEvent& key) {
    const auto state=session_.state();
    const bool settings=state==MissionState::Menu || state==MissionState::Instructions ||
                        state==MissionState::Paused;
    if ((key.alt && key.code==sf::Keyboard::Return) || (settings && key.code==sf::Keyboard::V)) {
        openDisplay(!fullscreen_);
        return true;
    }
    return false;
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
        } else if (event.type == sf::Event::Resized) {
            // SFML updates the target size. Drop time spent in the native resize loop.
            resetClock_=true;
        } else if (event.type == sf::Event::LostFocus) {
            resetClock_=true;
            input_.loseFocus();
        } else if (event.type == sf::Event::GainedFocus) {
            resetClock_=true;
            input_.gainFocus();
        } else if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased) {
            const bool pressed = event.type == sf::Event::KeyPressed;
            if (pressed && displayShortcut(event.key)) return;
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
    auto draw=[&](const std::string& path) {
        std::cout<<"Capture "<<path<<std::endl;
        const auto size=window_.getSize();
        sf::Texture capture;
        if (!window_.setActive() || !capture.create(size.x,size.y))
            throw std::runtime_error("Cannot allocate native-size SFML capture");
        visuals_.render(window_,session_,false);
        capture.update(window_);
        const auto image=capture.copyToImage();
        window_.display();
        if (!image.saveToFile(path)) throw std::runtime_error("Frame capture failed");
        std::cout<<path<<" shader="<<visuals_.compositing()<<" "
                 <<size.x<<"x"<<size.y<<std::endl;
    };
    auto toggle=[&](bool altEnter) {
        sf::Event::KeyEvent key{};
        key.code=altEnter ? sf::Keyboard::Return : sf::Keyboard::V;
        key.alt=altEnter;
        const bool old=fullscreen_;
        const auto state=session_.state();
        const auto stats=session_.totals();
        const auto player=session_.world().player();
        std::cout<<"Switching display"<<std::endl;
        if (!displayShortcut(key) || old==fullscreen_ || session_.state()!=state ||
            stats.ticks!=session_.totals().ticks || stats.score()!=session_.totals().score() ||
            player.x()!=session_.world().player().x() || player.y()!=session_.world().player().y() ||
            player.velocityY()!=session_.world().player().velocityY())
            throw std::runtime_error("Display switch changed game state");
    };
    auto advance=[&](int ticks) {
        for(int i=0;i<ticks;++i) {
            const auto& w=session_.world();
            const auto before=w.stats();
            const auto grounded=w.player().grounded();
            const auto terminals=w.online();
            const auto core=w.coreState();
            session_.step(input_,config::fixedStepSeconds);
            audio_.update(w,before,grounded,terminals,core);
            visuals_.step(w,false,false,config::fixedStepSeconds);
        }
    };
    // A bounded, single-tick rendering sample. Exclude screenshots and display creation.
    auto sampleJump=[&]() {
        if (session_.practice()) return;
        FrameStats timing;
        float landing=0;
        const float startY=session_.world().player().y();
        for (int i=0;i<60;++i) {
            input_.setJump(i==0);
            const bool wasGrounded=session_.world().player().grounded();
            sf::Clock timer;
            advance(1);
            visuals_.render(window_,session_,false);
            window_.display();
            FrameSample sample;
            sample.ms=timer.getElapsedTime().asSeconds()*1000.f;
            timing.add(sample);
            if (!wasGrounded && session_.world().player().grounded()) landing=sample.ms;
        }
        if (!landing || session_.world().player().y()!=startY)
            throw std::runtime_error("Incomplete jump sample");
        std::cout<<"Jump sample "<<(fullscreen_?"full":"window")<<" frames="<<timing.size()
                 <<" p95_ms="<<timing.tails()[0]<<" peak_ms="<<timing.peak()
                 <<" landing_ms="<<landing<<std::endl;
    };
    const std::string prefix=session_.practice() ? "drill-" : "";
    draw(prefix+"window-menu.png");
    toggle(false);
    draw(prefix+"full-menu.png");
    toggle(true);
    session_.start(input_);
    resetView();
    advance(300);
    draw(prefix+"window.png");
    sampleJump();
    input_.setJump(true);
    advance(18);
    if (session_.world().player().velocityY()>=0) throw std::runtime_error("Jump failed");
    draw(prefix+"window-jump.png");
    toggle(true);
    draw(prefix+"full-jump.png");
    advance(35);
    if (!session_.world().player().grounded()) throw std::runtime_error("Landing failed");
    draw(prefix+"full.png");
    sampleJump();
    visuals_.nextQuality();
    visuals_.nextQuality();
    draw(prefix+"full-low.png");
    session_.pause(input_);
    draw(prefix+"full-pause.png");
    toggle(false);
    session_.resume(input_);
    draw(prefix+"window-low.png");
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
