#include "roborescue/Interaction.hpp"
#include "roborescue/Config.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
bool unobstructed(const TileMap& map,Point from,Point to) noexcept {
    const float dx=to.x-from.x,dy=to.y-from.y;
    const int steps=std::max(1,static_cast<int>(std::ceil(std::hypot(dx,dy)/8.0f)));
    for(int n=1;n<steps;++n) {
        const float t=static_cast<float>(n)/steps;
        const int col=static_cast<int>(std::floor((from.x+dx*t)/config::tileSize));
        const int row=static_cast<int>(std::floor((from.y+dy*t)/config::tileSize));
        if(map.solid(col,row)) return false;
    }
    return true;
}
}
