#include "roborescue/Game.hpp"
#include <filesystem>
#include "roborescue/Practice.hpp"
#include <SFML/Graphics/Image.hpp>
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
        const std::string option=argc>1 ? argv[1] : "";
        if (option=="--practice") {
            const unsigned seed=argc>2 ? static_cast<unsigned>(std::stoul(argv[2])) : 4102u;
            levels.clear();
            levels.push_back({"DRILL / "+std::to_string(seed),roborescue::practiceMap(seed),
                              1,false,roborescue::Sector::Laboratory,true});
        }
        if (option=="--check-assets") {
            for(const auto& file:std::filesystem::recursive_directory_iterator(maps.parent_path())) {
                if (file.path().extension()==".png") {
                    sf::Image image;
                    if (!image.loadFromFile(file.path().string()))
                        throw std::runtime_error("Invalid PNG "+file.path().string());
                }
            }
            roborescue::MissionSession check(std::move(levels));
#ifdef ROBORESCUE_COURSE
            std::cout<<"Course SFML renderer (custom GLSL excluded)"<<std::endl;
#endif
            std::cout<<"Map and image check passed"<<std::endl;
            return 0;
        }
        if (option=="--smoke-test") std::cout<<"Initializing SFML"<<std::endl;
        roborescue::Game game(std::move(levels), executable.parent_path() / "assets");
        if (option=="--smoke-test" || (option=="--practice" && argc==4 && std::string(argv[3])=="--smoke-test")) game.smokeTest();
        else game.run();
    } catch (const std::exception& error) {
        std::cerr << "RoboRescue failed: " << error.what() << '\n';
        return 1;
    }
}
