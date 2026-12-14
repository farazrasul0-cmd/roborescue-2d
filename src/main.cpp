#include "roborescue/Game.hpp"
#include <filesystem>
#include <exception>
#include <iostream>
#include <utility>
#include <vector>

int main(int argc, char** argv) {
    try {
        if (argc < 1 || !argv[0]) return 1;
        const auto executable = std::filesystem::absolute(argv[0]);
        const auto maps = executable.parent_path() / "assets/maps";
        std::vector<roborescue::LevelDefinition> levels;
        levels.push_back({"LABORATORY", roborescue::TileMap::fromFile((maps / "level1_laboratory.txt").string()), 0, true});
        levels.push_back({"FACTORY", roborescue::TileMap::fromFile((maps / "level2_factory.txt").string()), 0, true, roborescue::Sector::Factory});
        levels.push_back({"CONTROL CENTER", roborescue::TileMap::fromFile((maps / "level3_control.txt").string()), 0, true, roborescue::Sector::Control});
        roborescue::Game game(std::move(levels), executable.parent_path() / "assets");
        game.run();
    } catch (const std::exception& error) {
        std::cerr << "RoboRescue failed: " << error.what() << '\n';
        return 1;
    }
}
