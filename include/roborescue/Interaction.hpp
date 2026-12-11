#pragma once
#include "roborescue/Survivor.hpp"
#include "roborescue/TileMap.hpp"
#include <optional>
#include <vector>

namespace roborescue {
inline constexpr float rescueInteractionRange=76.0f;
[[nodiscard]] bool unobstructed(const TileMap& map, Point from, Point to) noexcept;
[[nodiscard]] std::optional<std::size_t> nearestCaptive(
    const TileMap& map,Rect player,const std::vector<Survivor>& survivors) noexcept;
[[nodiscard]] bool survivorInRange(const TileMap& map,Rect player,
                                   Point target) noexcept;
}
