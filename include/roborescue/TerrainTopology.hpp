#pragma once
#include "roborescue/TileMap.hpp"
#include <cstdint>

namespace roborescue {
enum class TerrainShape {
    TopIsolated, TopLeft, TopMiddle, TopRight,
    InnerLeft, InnerRight, SideLeft, SideRight,
    Interior, Bottom, BottomLeft, BottomRight, IsolatedBlock
};
// Reads only map geometry; never changes collision or gameplay state.
[[nodiscard]] TerrainShape terrainShape(const TileMap& map, int column, int row) noexcept;
[[nodiscard]] std::uint8_t terrainNeighbors(const TileMap& map, int column, int row) noexcept;
}
