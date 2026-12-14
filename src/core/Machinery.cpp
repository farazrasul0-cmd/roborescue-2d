#include "roborescue/Machinery.hpp"
#include <random>
#include <stdexcept>

namespace roborescue {
namespace {
void validate(const TileMap& map, Rect sweep) {
    if (map.intersectsSolid(sweep) || sweep.y+sweep.height>map.pixelHeight() ||
        intersects(sweep,{map.spawn().x,map.spawn().y,56,72}))
        throw std::runtime_error("Machine path overlaps spawn or solid geometry");
}
Rail makeRail(const TileMap& map, Point p, float width, float height, float travel, float speed) {
    validate(map,{p.x,p.y,width+travel,height});
    return {{p.x,p.y,width,height},p.x,p.x+travel,speed};
}
}

Machinery::Machinery(const TileMap& map, std::uint32_t value) : seed(value) {
    std::mt19937 random(seed);
    if (map.barrier()) {
        barrier = Rect{map.barrier()->x,map.barrier()->y-64,32,96};
        validate(map,*barrier);
    }
    if (map.obstacle()) {
        // Only vary the motor speed. Endpoints and safe landing zones stay authored.
        const float speed = 36.0f + static_cast<float>(random()%13);
        obstacle = makeRail(map,*map.obstacle(),24,32,48,speed);
    }
    if (map.platform()) platform = makeRail(map,*map.platform(),96,12,64,48);
}

float Rail::advance(float dt) noexcept {
    const float old = box.x;
    box.x += speed*dt;
    if (box.x >= right) { box.x=right; speed=-speed; }
    else if (box.x <= left) { box.x=left; speed=-speed; }
    return box.x-old;
}

void Machinery::advance(float dt) noexcept {
    cycle=(cycle+1)%240;
    if (obstacle) obstacle->advance(dt);
    if (platform) platform->advance(dt);
}
Phase Machinery::phase() const noexcept {
    if (cycle<120) return Phase::Inactive;
    if (cycle<165) return Phase::Warning;
    if (cycle<225) return Phase::Active;
    return Phase::Cooling;
}
bool Machinery::dangerous(Rect bounds) const noexcept {
    return (barrier && phase()==Phase::Active && intersects(bounds,*barrier)) ||
           (obstacle && intersects(bounds,obstacle->box));
}
}
