#include "roborescue/Machinery.hpp"
#include <random>
#include <algorithm>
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
    for (const Point p:map.lifts()) {
        const float travel=map.at(int(p.x/32),int(p.y/32))=='W' ? 160.f : 128.f;
        validate(map,{p.x,p.y-travel,96,travel+12});
        lifts.push_back({{p.x,p.y,96,12},p.y-travel,p.y});
    }
    for (const auto point:map.arcs()) {
        const Rect field{point.x,point.y-64,32,96};
        validate(map,field);
        arcs.push_back(field);
    }
    if (map.steam()) {
        steam=Rect{map.steam()->x,map.steam()->y-64,32,96};
        validate(map,*steam);
    }
    if (map.barrier()) {
        barrier = Rect{map.barrier()->x,map.barrier()->y-64,32,96};
        validate(map,*barrier);
    }
    if (map.obstacle()) {
        // Validate the full RC1 sweep first. A shorter motor stays inside it.
        const float speed = 36.0f + static_cast<float>(random()%13);
        obstacle = makeRail(map,*map.obstacle(),24,32,48,speed);
        const float trim=static_cast<float>((random()+unsigned(obstacle->left/32))%9);
        obstacle->box.y+=trim;
        obstacle->box.height-=trim;
    }
    if (map.platform()) platform = makeRail(map,*map.platform(),96,12,64,48);
}

void Lift::step(float dt,const TileMap& map,Rect rider,bool standing) noexcept {
    if (wait>0) { --wait; return; }
    const float next=std::clamp(box.y+speed*dt,top,bottom);
    rider.y+=next-box.y;
    // Reverse before a carried player could enter a ceiling or wall.
    if (standing && map.intersectsSolid(rider)) {
        speed=-speed;
        wait=30;
        return;
    }
    box.y=next;
    if (next==top || next==bottom) { speed=-speed; wait=60; }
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
Phase Machinery::steamPhase() const noexcept {
    const int tick=(cycle+90)%240;
    return tick<100 ? Phase::Inactive : tick<160 ? Phase::Warning :
           tick<220 ? Phase::Active : Phase::Cooling;
}
int Machinery::arcTick(const Rect& arc) const noexcept {
    return (cycle+int(arc.x/32)*37)%240;
}
Phase Machinery::arcPhase(const Rect& arc) const noexcept {
    // Stagger adjacent emitters. The warning alone allows a full walking crossing.
    const int tick=arcTick(arc);
    return tick<90 ? Phase::Inactive : tick<150 ? Phase::Warning :
           tick<220 ? Phase::Active : Phase::Cooling;
}
bool Machinery::dangerous(Rect bounds) const noexcept {
    for (const auto& arc:arcs)
        if (arcPhase(arc)==Phase::Active && intersects(bounds,arc)) return true;
    return (steam && steamPhase()==Phase::Active && intersects(bounds,*steam)) ||
           (barrier && phase()==Phase::Active && intersects(bounds,*barrier)) ||
           (obstacle && intersects(bounds,obstacle->box));
}
}
