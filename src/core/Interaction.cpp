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
bool survivorInRange(const TileMap& map,Rect player,Point target) noexcept {
    const Point origin{player.x+player.width*0.5f,player.y+player.height*0.5f};
    const Point center{target.x+16.0f,target.y+16.0f};
    const float dx=center.x-origin.x,dy=center.y-origin.y;
    return dx*dx+dy*dy<=rescueInteractionRange*rescueInteractionRange &&
           unobstructed(map,origin,center);
}
std::optional<std::size_t> nearestCaptive(const TileMap& map,Rect player,
                                          const std::vector<Survivor>& survivors) noexcept {
    std::optional<std::size_t> nearest;
    float distanceSquared=rescueInteractionRange*rescueInteractionRange+1.0f;
    const Point from{player.x+player.width*0.5f,player.y+player.height*0.5f};
    for(std::size_t i=0;i<survivors.size();++i) {
        if(survivors[i].state()!=SurvivorState::Captive) continue;
        const Point item=map.rescues()[i],to{item.x+16.0f,item.y+16.0f};
        const float dx=to.x-from.x,dy=to.y-from.y,d2=dx*dx+dy*dy;
        if(d2<distanceSquared && unobstructed(map,from,to)) {
            nearest=i;distanceSquared=d2;
        }
    }
    return nearest;
}
}
