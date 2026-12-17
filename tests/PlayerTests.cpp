#include "roborescue/Player.hpp"
#include <cmath>
#include <iostream>
#include <string>

using roborescue::InputState;
using roborescue::MoveKey;
using roborescue::Player;
namespace cfg = roborescue::config;

namespace {
bool near(float actual, float expected) {
    return std::fabs(actual - expected) < 0.01f;
}

bool run(const std::string& name) {
    Player player;
    InputState input;
    const float start = player.x();
    if (name == "left") {
        input.set(MoveKey::A, true);
        player.update(input, cfg::fixedStepSeconds);
        return near(player.x(), start - 3.0f);
    }
    if (name == "right") {
        input.set(MoveKey::Right, true);
        player.update(input, cfg::fixedStepSeconds);
        return near(player.x(), start + 3.0f);
    }
    if (name == "idle") {
        input.set(MoveKey::D, true);
        player.update(input, cfg::fixedStepSeconds);
        input.set(MoveKey::D, false);
        const float stopped = player.x();
        for (int i = 0; i < 60; ++i) player.update(input, cfg::fixedStepSeconds);
        return near(player.x(), stopped);
    }
    if (name == "opposing") {
        input.set(MoveKey::A, true);
        input.set(MoveKey::Right, true);
        player.update(input, cfg::fixedStepSeconds);
        return near(player.x(), start) && input.horizontalAxis() == 0;
    }
    if (name == "left_boundary") {
        Player atEdge(cfg::leftEdge);
        input.set(MoveKey::Left, true);
        atEdge.update(input, 10.0f);
        return near(atEdge.x(), cfg::leftEdge);
    }
    if (name == "right_boundary") {
        Player atEdge(cfg::rightEdge - cfg::playerWidth);
        input.set(MoveKey::D, true);
        atEdge.update(input, 10.0f);
        return near(atEdge.x(), cfg::rightEdge - cfg::playerWidth);
    }
    if (name == "equivalent_steps") {
        Player a(300.0f), b(300.0f);
        input.set(MoveKey::D, true);
        for (int i = 0; i < 60; ++i) a.update(input, cfg::fixedStepSeconds);
        for (int i = 0; i < 120; ++i) b.update(input, cfg::fixedStepSeconds / 2.0f);
        return near(a.x(), 480.0f) && near(a.x(), b.x());
    }
    if (name == "focus_loss") {
        input.set(MoveKey::D, true);
        input.loseFocus();
        player.update(input, cfg::fixedStepSeconds);
        input.gainFocus();
        player.update(input, cfg::fixedStepSeconds);
        if (!near(player.x(), start)) return false;
        input.set(MoveKey::D, true);
        player.update(input, cfg::fixedStepSeconds);
        return near(player.x(), start + 3.0f);
    }
    return false;
}
} // namespace

int main(int argc, char** argv) {
    if (argc != 2 || !run(argv[1])) {
        std::cerr << "FAIL: " << (argc == 2 ? argv[1] : "missing test name") << '\n';
        return 1;
    }
    std::cout << "PASS: " << argv[1] << '\n';
}
