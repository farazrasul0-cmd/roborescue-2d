#include "roborescue/Game.hpp"
#include <filesystem>
#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    try {
        if (argc < 1 || !argv[0]) return 1;
        const auto executable = std::filesystem::absolute(argv[0]);
        const auto map = executable.parent_path() / "assets/maps/mission_lab.txt";
        roborescue::Game game(map.string());
        game.run();
    } catch (const std::exception& error) {
        std::cerr << "RoboRescue failed: " << error.what() << '\n';
        return 1;
    }
}
