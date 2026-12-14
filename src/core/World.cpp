#include "roborescue/World.hpp"
#include "roborescue/Interaction.hpp"
#include "roborescue/EnemyPerception.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace roborescue {
World::World(TileMap map,bool smartHounds,int startingEnergy)
    : map_(std::move(map)), machines_(map_),
      startingEnergy_(std::clamp(startingEnergy,0,config::maximumEnergy)), active_(map_.energy().size(), true),
      rescueActive_(map_.rescues().size(), true),
      survivors_(map_.rescues().size()),smartHounds_(smartHounds) {
    InputState initial;
    restart(initial);
}

void World::restart(InputState& input) {
    input.reset();
    machines_=Machinery(map_);
    repairs_.assign(map_.repairs().size(),true);
    player_.reset(map_.spawn().x, map_.spawn().y);
    std::fill(active_.begin(), active_.end(), true);
    std::fill(rescueActive_.begin(), rescueActive_.end(), true);
    for(Survivor& survivor:survivors_) survivor.reset();
    stats_={};
    repairFlash_=0;
    complete_ = false;
    patrols_.clear();
    for (const Point& marker : map_.enemies()) {
        const int row = static_cast<int>(marker.y / config::tileSize) + 1;
        const int column = static_cast<int>(marker.x / config::tileSize);
        int first = column, last = column;
        while (first > 0 && map_.solid(first - 1, row) && !map_.solid(first-1,row-1)) --first;
        while (last + 1 < map_.width() && map_.solid(last + 1, row) && !map_.solid(last+1,row-1)) ++last;
        patrols_.push_back({marker.x, marker.y + 4.0f,
                            smartHounds_ ? std::max(first*config::tileSize*1.0f,
                                                          marker.x-2*config::tileSize) :
                                                 first*config::tileSize*1.0f,
                            smartHounds_ ? std::min((last+1)*config::tileSize-24.0f,
                                                          marker.x+2*config::tileSize) :
                                                 (last+1)*config::tileSize-24.0f, 1.0f,
                            marker.x,marker.x,0.0f,HoundState::Patrol});
    }
    health_ = config::initialHealth;
    energy_ = startingEnergy_;
    abilities_={};
    invulnerability_ = 0.0f;
}

void World::useAbilities(InputState& input) noexcept {
    auto& a=abilities_;
    if (a.dashCooldown) --a.dashCooldown;
    if (a.pulseCooldown) --a.pulseCooldown;
    if (a.dashTicks) --a.dashTicks;
    if (a.denied) --a.denied;
    if (input.horizontalAxis()) a.facing=input.horizontalAxis();
    const bool dash=input.consumeDash(),pulse=input.consumePulse();
    if (!smartHounds_) return;
    if (dash && !a.dashCooldown) {
        if (energy_<20) a.denied=45;
        else {
            energy_-=20;
            ++stats_.dashes;
            a.direction=a.facing;
            a.dashTicks=9;
            a.dashCooldown=48;
        }
    }
    if (pulse && !a.pulseCooldown) {
        if (energy_<25) a.denied=45;
        else {
            energy_-=25;
            ++stats_.pulses;
            a.pulseCooldown=300;
            a.origin={player_.x()+28,player_.y()+36};
            for (auto& enemy:patrols_) {
                const Point center{enemy.x+12,enemy.y+14};
                if (std::hypot(center.x-a.origin.x,center.y-a.origin.y)<=140 &&
                    unobstructed(map_,a.origin,center)) {
                    enemy.state=HoundState::Disabled;
                    enemy.timer=3.0f+config::fixedStepSeconds; // Activation tick also calls advanceHound.
                }
            }
        }
    }
}

void World::step(InputState& input, float dt) noexcept {
    if (dt <= 0.0f || failed() || complete_) return;
    invulnerability_ = std::max(0.0f, invulnerability_ - dt);
    ++stats_.ticks;
    if (repairFlash_) --repairFlash_;
    useAbilities(input);
    const auto& deck=machines_.platform;
    const float previousX=deck ? deck->box.x : 0;
    machines_.advance(dt);
    player_.step(input,map_,dt,deck ? &deck->box : nullptr,deck ? deck->box.x-previousX : 0,
                 abilities_.dashTicks ? abilities_.direction : 0);
    const Rect bounds = player_.bounds();
    if (bounds.y > map_.pixelHeight()) { stats_.damage+=health_; health_ = 0; return; }

    if (invulnerability_<=0 && machines_.dangerous(bounds)) {
        --health_; ++stats_.damage;
        invulnerability_=config::invulnerabilitySeconds;
    }
    for (const Point& hazard : map_.hazards()) {
        if (intersects(bounds, {hazard.x, hazard.y, config::tileSize * 1.0f,
                                config::tileSize * 1.0f}) && invulnerability_ <= 0.0f) {
            --health_; ++stats_.damage;
            invulnerability_ = config::invulnerabilitySeconds;
            break;
        }
    }
    for (Patrol& enemy : patrols_) {
        if (smartHounds_) advanceHound(enemy,dt);
        else {
            enemy.x += enemy.direction * 70.0f * dt;
            if (enemy.x >= enemy.right) { enemy.x = enemy.right; enemy.direction = -1.0f; }
            if (enemy.x <= enemy.left) { enemy.x = enemy.left; enemy.direction = 1.0f; }
        }
        if (enemy.state!=HoundState::Disabled && invulnerability_ <= 0.0f && intersects(bounds, {enemy.x, enemy.y, 24.0f, 28.0f})) {
            --health_; ++stats_.damage;
            invulnerability_ = config::invulnerabilitySeconds;
        }
    }
    if (failed()) return;
    for (std::size_t i=0;i<repairs_.size();++i) {
        const auto p=map_.repairs()[i];
        if (repairs_[i] && intersects(bounds,{p.x,p.y,32,32})) {
            health_=std::min(config::initialHealth,health_+1);
            repairs_[i]=false;
            ++stats_.repairs;
            repairFlash_=50;
        }
    }
    for (std::size_t i = 0; i < active_.size(); ++i) {
        const Point pickup = map_.energy()[i];
        if (active_[i] && intersects(bounds, {pickup.x, pickup.y, config::tileSize * 1.0f,
                                              config::tileSize * 1.0f})) {
            energy_ = std::min(config::maximumEnergy, energy_ + config::pickupEnergy);
            active_[i] = false;
            ++stats_.cells;
        }
    }
    for (std::size_t i = 0; i < survivors_.size(); ++i) {
        Survivor& survivor = survivors_[i];
        survivor.step(dt);
        const Point target = map_.rescues()[i];
        if (intersects(bounds, {target.x, target.y, 32, 32}) && survivor.begin()) {
            rescueActive_[i] = false;
            ++stats_.rescues;
        }
    }
    if (map_.exit() && rescued() == rescueActive_.size() &&
        intersects(bounds, {map_.exit()->x, map_.exit()->y, 32.0f, 32.0f})) {
        complete_=true;
        ++stats_.levels;
    }
}
void World::advanceHound(Patrol& hound,float dt) noexcept {
    if (hound.state==HoundState::Disabled) {
        hound.timer-=dt;
        if (hound.timer<0.00001f) { hound.state=HoundState::Return; hound.timer=0; }
        return;
    }
    const Point sensor{hound.x+12.0f,hound.y+11.0f};
    const Point target{player_.x()+28.0f,player_.y()+36.0f};
    const bool sees=houndCanSee(map_,sensor,hound.direction,target);
    if (sees) hound.lastKnownX=target.x;
    switch(hound.state) {
    case HoundState::Disabled: return;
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
