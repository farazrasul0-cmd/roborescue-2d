#include "roborescue/Interaction.hpp"
#include "roborescue/Config.hpp"
#include <cmath>
#include <limits>

namespace roborescue {
// Walk cell crossings in ray order so even a thin corner blocks sight.
bool unobstructed(const TileMap& map,Point from,Point to) noexcept {
    constexpr float tile=config::tileSize;
    auto cell=[](float v) { return static_cast<int>(std::floor(v/config::tileSize)); };
    int x=cell(from.x),y=cell(from.y);
    const int endX=cell(to.x),endY=cell(to.y);
    const int sx=to.x>from.x?1:-1, sy=to.y>from.y?1:-1;
    const float inf=std::numeric_limits<float>::infinity();
    const float dx=to.x==from.x?inf:tile/std::abs(to.x-from.x);
    const float dy=to.y==from.y?inf:tile/std::abs(to.y-from.y);
    float tx=x==endX?inf:std::abs((x+(sx>0))-from.x/tile)*dx;
    float ty=y==endY?inf:std::abs((y+(sy>0))-from.y/tile)*dy;
    while (!map.solid(x,y)) {
        if (x==endX && y==endY) return true;
        if (tx<ty) { x+=sx; tx=x==endX?inf:tx+dx; }
        else { y+=sy; ty=y==endY?inf:ty+dy; }
    }
    return false;
}
}
