#pragma once
#include "roborescue/TileMap.hpp"
#include <cstdint>

namespace roborescue {
struct Board { int column, row, width; };
bool validBoards(const std::vector<Board>& boards);
TileMap practiceMap(std::uint32_t seed, unsigned attempts=8);
}
