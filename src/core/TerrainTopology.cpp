#include "roborescue/TerrainTopology.hpp"

namespace roborescue {
std::uint8_t terrainNeighbors(const TileMap& map, int x, int y) noexcept {
    // Out-of-range walls are not decorative neighbors of a visible tile.
    const auto has = [&](int dx, int dy) {
        return map.at(x + dx, y + dy) == '#';
    };
    return static_cast<std::uint8_t>((has(0,-1)?1:0) | (has(1,0)?2:0) |
        (has(0,1)?4:0) | (has(-1,0)?8:0) |
        (has(-1,-1)?16:0) | (has(1,-1)?32:0));
}
TerrainShape terrainShape(const TileMap& map, int x, int y) noexcept {
    const auto mask = terrainNeighbors(map,x,y);
    const bool up = (mask & 1) != 0, right = (mask & 2) != 0;
    const bool down = (mask & 4) != 0, left = (mask & 8) != 0;
    if (!up && !down && !left && !right) return TerrainShape::IsolatedBlock;
    if (!up) {
        if (!left && !right) return TerrainShape::TopIsolated;
        if (!left) return TerrainShape::TopLeft;
        if (!right) return TerrainShape::TopRight;
        return TerrainShape::TopMiddle;
    }
    if (!down) {
        if (!left) return TerrainShape::BottomLeft;
        if (!right) return TerrainShape::BottomRight;
        return TerrainShape::Bottom;
    }
    if (left && !(mask & 16)) return TerrainShape::InnerLeft;
    if (right && !(mask & 32)) return TerrainShape::InnerRight;
    if (!left) return TerrainShape::SideLeft;
    if (!right) return TerrainShape::SideRight;
    return TerrainShape::Interior;
}
}
