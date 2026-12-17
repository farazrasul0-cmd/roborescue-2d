#include "roborescue/EnemyPerception.hpp"
#include "roborescue/Interaction.hpp"
#include <cmath>

namespace roborescue {
bool houndCanSee(const TileMap& map,Point sensor,float direction,Point player) noexcept {
    const float dx=player.x-sensor.x,dy=player.y-sensor.y;
    if(dx*direction<0.0f || std::abs(dx)>185.0f || std::abs(dy)>78.0f) return false;
    return unobstructed(map,sensor,player);
}
}
