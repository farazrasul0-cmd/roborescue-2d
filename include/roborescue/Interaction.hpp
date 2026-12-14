#pragma once
#include "roborescue/Survivor.hpp"
#include "roborescue/TileMap.hpp"

namespace roborescue {
[[nodiscard]] bool unobstructed(const TileMap& map, Point from, Point to) noexcept;

}
