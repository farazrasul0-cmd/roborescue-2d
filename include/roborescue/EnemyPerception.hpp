#pragma once
#include "roborescue/TileMap.hpp"

namespace roborescue {
// Limited forward-facing sight; tile occlusion uses the same 8 px sampled ray
// as contextual interaction. The hound does not pathfind around barriers.
[[nodiscard]] bool houndCanSee(const TileMap& map,Point sensor,float direction,
                               Point player) noexcept;
}
