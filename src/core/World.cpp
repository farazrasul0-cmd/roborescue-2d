#include "roborescue/World.hpp"
#include "roborescue/Interaction.hpp"
#include "roborescue/EnemyPerception.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace roborescue {
World::World(TileMap map,bool interactiveRescue)
    : map_(std::move(map)), active_(map_.energy().size(), true),
      rescueActive_(map_.rescues().size(), true),
      survivors_(map_.rescues().size()),interactiveRescue_(interactiveRescue) {
    InputState initial;
    restart(initial);
}

void World::restart(InputState& input) {
    input.reset();
    player_.reset(map_.spawn().x, map_.spawn().y);
    std::fill(active_.begin(), active_.end(), true);
    std::fill(rescueActive_.begin(), rescueActive_.end(), true);
    for(Survivor& survivor:survivors_) survivor.reset();
    rescued_ = 0;
    complete_ = false;
    patrols_.clear();
    for (const Point& marker : map_.enemies()) {
        const int row = static_cast<int>(marker.y / config::tileSize) + 1;
        const int column = static_cast<int>(marker.x / config::tileSize);
        int first = column, last = column;
        while (first > 0 && map_.solid(first - 1, row)) --first;
        while (last + 1 < map_.width() && map_.solid(last + 1, row)) ++last;
        patrols_.push_back({marker.x, marker.y + 4.0f,
                            interactiveRescue_ ? std::max(first*config::tileSize*1.0f,
                                                          marker.x-5*config::tileSize) :
                                                 first*config::tileSize*1.0f,
                            interactiveRescue_ ? std::min((last+1)*config::tileSize-24.0f,
                                                          marker.x+5*config::tileSize) :
                                                 (last+1)*config::tileSize-24.0f, 1.0f,
                            marker.x,marker.x,0.0f,HoundState::Patrol});
    }
    health_ = config::initialHealth;
    energy_ = config::initialEnergy;
    invulnerability_ = 0.0f;
}

void World::step(InputState& input, float dt) noexcept {
    if (dt <= 0.0f || failed() || complete_) return;
    invulnerability_ = std::max(0.0f, invulnerability_ - dt);
    player_.step(input, map_, dt);
    const Rect bounds = player_.bounds();
    if (bounds.y > map_.pixelHeight()) { health_ = 0; return; }

    const int previousHealth=health_;
    for (const Point& hazard : map_.hazards()) {
        if (intersects(bounds, {hazard.x, hazard.y, config::tileSize * 1.0f,
                                config::tileSize * 1.0f}) && invulnerability_ <= 0.0f) {
            --health_;
            invulnerability_ = config::invulnerabilitySeconds;
            break;
        }
    }
    for (Patrol& enemy : patrols_) {
        if (interactiveRescue_) advanceHound(enemy,dt);
        else {
            enemy.x += enemy.direction * 70.0f * dt;
            if (enemy.x >= enemy.right) { enemy.x = enemy.right; enemy.direction = -1.0f; }
            if (enemy.x <= enemy.left) { enemy.x = enemy.left; enemy.direction = 1.0f; }
        }
        if (invulnerability_ <= 0.0f && intersects(bounds, {enemy.x, enemy.y, 24.0f, 28.0f})) {
            --health_;
            invulnerability_ = config::invulnerabilitySeconds;
        }
    }
    if (failed()) return;
    for (std::size_t i = 0; i < active_.size(); ++i) {
        const Point pickup = map_.energy()[i];
        if (active_[i] && intersects(bounds, {pickup.x, pickup.y, config::tileSize * 1.0f,
                                              config::tileSize * 1.0f})) {
            energy_ = std::min(config::maximumEnergy, energy_ + config::pickupEnergy);
            active_[i] = false;
        }
    }
    if (interactiveRescue_) {
        if (input.consumeInteract()) {
            const auto nearest=nearbyCaptive();
            if (nearest) survivors_[*nearest].begin();
        }
        for(std::size_t i=0;i<survivors_.size();++i) {
            if(survivors_[i].state()==SurvivorState::BeingRescued &&
               (health_<previousHealth ||
                !survivorInRange(map_,bounds,map_.rescues()[i])))
                survivors_[i].interrupt();
            if(survivors_[i].step(dt)) {
                rescueActive_[i]=false;++rescued_;
            }
        }
    } else {
        (void)input.consumeInteract();
        for (std::size_t i = 0; i < rescueActive_.size(); ++i) {
            const Point target = map_.rescues()[i];
            if (rescueActive_[i] && intersects(bounds, {target.x, target.y, 32.0f, 32.0f})) {
                rescueActive_[i] = false;
                ++rescued_;
            }
        }
    }
    if (map_.exit() && rescued_ == rescueActive_.size() &&
        intersects(bounds, {map_.exit()->x, map_.exit()->y, 32.0f, 32.0f})) complete_ = true;
}
void World::advanceHound(Patrol& hound,float dt) noexcept {
    const Point sensor{hound.x+12.0f,hound.y+11.0f};
    const Point target{player_.x()+28.0f,player_.y()+36.0f};
    const bool sees=houndCanSee(map_,sensor,hound.direction,target);
    if (sees) hound.lastKnownX=target.x;
    switch(hound.state) {
    case HoundState::Patrol:
        if (sees) { hound.state=HoundState::Suspicious;hound.timer=0.0f; }
        break;
    case HoundState::Suspicious:
        if (!sees) { hound.state=HoundState::Return;hound.timer=0.0f; }
        else if ((hound.timer+=dt)>=0.3f) { hound.state=HoundState::Pursue;hound.timer=0.0f; }
        break;
    case HoundState::Pursue:
        if (!sees && (hound.timer+=dt)>=0.5f) {
            hound.state=HoundState::Search;hound.timer=0.0f;
        }
        if (sees) hound.timer=0.0f;
        break;
    case HoundState::Search:
        if (sees) { hound.state=HoundState::Pursue;hound.timer=0.0f; }
        else if ((hound.timer+=dt)>=0.8f) {
            hound.state=HoundState::Return;hound.timer=0.0f;
        }
        break;
    case HoundState::Return:
        if (sees) { hound.state=HoundState::Suspicious;hound.timer=0.0f; }
        else if (std::abs(hound.x-hound.home)<3.0f) hound.state=HoundState::Patrol;
        break;
    }
    float speed=70.0f;
    if (hound.state==HoundState::Suspicious || hound.state==HoundState::Search) speed=0.0f;
    if (hound.state==HoundState::Pursue) {
        speed=95.0f;hound.direction=hound.lastKnownX>=hound.x ? 1.0f:-1.0f;
    }
    if (hound.state==HoundState::Return)
        hound.direction=hound.home>=hound.x ? 1.0f:-1.0f;
    hound.x=std::clamp(hound.x+hound.direction*speed*dt,hound.left,hound.right);
    if (hound.x>=hound.right && hound.direction>0) hound.direction=-1.0f;
    if (hound.x<=hound.left && hound.direction<0) hound.direction=1.0f;
}
std::optional<std::size_t> World::nearbyCaptive() const noexcept {
    if (!interactiveRescue_) return std::nullopt;
    return nearestCaptive(map_,player_.bounds(),survivors_);
}

std::vector<World::EnemyView> World::enemies() const {
    std::vector<EnemyView> result;
    result.reserve(patrols_.size());
    for (const Patrol& patrol : patrols_)
        result.push_back({patrol.x, patrol.y, patrol.direction,patrol.state});
    return result;
}

float cameraX(float center, float worldWidth, float viewportWidth) noexcept {
    return std::clamp(center - viewportWidth / 2.0f, 0.0f,
                      std::max(0.0f, worldWidth - viewportWidth));
}
} // namespace roborescue
