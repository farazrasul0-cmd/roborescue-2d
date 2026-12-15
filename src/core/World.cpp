#include "roborescue/World.hpp"
#include "roborescue/Interaction.hpp"
#include "roborescue/EnemyPerception.hpp"
#include <algorithm>
#include <cmath>
#include <utility>
#include <stdexcept>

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
    map_.unlock(map_.terminals().empty());
    switches_.assign(map_.terminals().size(),false);
    coreTick_=-1;
    machines_=Machinery(map_);
    repairs_.assign(map_.repairs().size(),true);
    player_.reset(map_.spawn().x, map_.spawn().y);
    std::fill(active_.begin(), active_.end(), true);
    std::fill(rescueActive_.begin(), rescueActive_.end(), true);
    for(Survivor& survivor:survivors_) survivor.reset();
    stats_={};
    entrySide_=0;
    motorHit_=false;
    detected_=false;
    scanEvent_=ScanEvent::None;
    repairFlash_=0;
    complete_ = false;
    patrols_.clear();
    for (const Point& marker : map_.enemies()) {
        const int row = static_cast<int>(marker.y / config::tileSize) + 1;
        const int column = static_cast<int>(marker.x / config::tileSize);
        const char kind=map_.at(column,row-1);
        const float width=kind=='A'?32.f:24.f;
        int first = column, last = column;
        while (first > 0 && map_.solid(first - 1, row) && !map_.solid(first-1,row-1)) --first;
        while (last + 1 < map_.width() && map_.solid(last + 1, row) && !map_.solid(last+1,row-1)) ++last;
        patrols_.push_back({marker.x, marker.y + 4.0f,
                            smartHounds_ ? std::max(first*config::tileSize*1.0f,
                                                          marker.x-2*config::tileSize) :
                                                 first*config::tileSize*1.0f,
                            smartHounds_ ? std::min((last+1)*config::tileSize-width,
                                                          marker.x+2*config::tileSize) :
                                                 (last+1)*config::tileSize-width, 1.0f,
                            marker.x,marker.x,0.0f,HoundState::Patrol,kind,marker.y});
        auto& enemy=patrols_.back();
        if(kind=='A') enemy.y=marker.y-4;
        if(kind=='D') enemy.y=marker.y-108;
        if(kind=='U') enemy.direction=-1;
        if(map_.intersectsSolid(enemy.body())) throw std::runtime_error("Invalid enemy clearance");
    }
    health_ = config::initialHealth;
    energy_ = startingEnergy_;
    abilities_={};
    invulnerability_ = 0.0f;
}

unsigned World::online() const noexcept {
    return static_cast<unsigned>(std::count(switches_.begin(),switches_.end(),true));
}
std::optional<std::size_t> World::nearbyTerminal() const noexcept {
    const Point center{player_.x()+28,player_.y()+36};
    for(std::size_t i=0;i<switches_.size();++i) {
        const auto p=map_.terminals()[i];
        const Point key{p.x+16,p.y};
        if (!switches_[i] && std::hypot(center.x-key.x,center.y-key.y)<=74 &&
            unobstructed(map_,center,key)) return i;
    }
    return std::nullopt;
}
CoreState World::coreState() const noexcept {
    if (!map_.core() || coreTick_<0) return CoreState::Dormant;
    if (map_.unlocked()) return CoreState::Disabled;
    if (coreTick_<75) return CoreState::Warning;
    if (coreTick_<135) return CoreState::Active;
    return CoreState::Cooling;
}
Rect World::coreField() const noexcept {
    if (!map_.core()) return {};
    const auto p=*map_.core();
    return {p.x-16,p.y-64,64,96};
}
void World::security(InputState& input) noexcept {
    if (map_.core() && !map_.unlocked() &&
        (coreTick_>=0 || player_.x()>map_.core()->x-350))
        coreTick_=(coreTick_+1)%300;
    if (input.consumeTerminal()) {
        if (const auto index=nearbyTerminal()) {
            switches_[*index]=true;
            machines_.barrier.reset();
            map_.unlock(online()==switches_.size());
        }
    }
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
    detected_=false;
    scanEvent_=ScanEvent::None;
    if (dt <= 0.0f || failed() || complete_) return;
    invulnerability_ = std::max(0.0f, invulnerability_ - dt);
    ++stats_.ticks;
    if (repairFlash_) --repairFlash_;
    useAbilities(input);
    const auto& deck=machines_.platform;
    const float previousX=deck ? deck->box.x : 0;
    machines_.advance(dt);
    const Rect* support=deck ? &deck->box : nullptr;
    float dx=deck ? deck->box.x-previousX : 0, dy=0;
    const Rect rider=player_.bounds();
    for(auto& lift:machines_.lifts) {
        const float old=lift.box.y;
        const bool riding=player_.grounded() && std::abs(rider.y+rider.height-old)<0.001f &&
            rider.x<lift.box.x+lift.box.width && rider.x+rider.width>lift.box.x;
        lift.step(dt,map_,rider,riding);
        if (rider.x+64>lift.box.x && rider.x<lift.box.x+lift.box.width+8) {
            support=&lift.box;
            dx=0;
            dy=lift.box.y-old;
        }
    }
    player_.step(input,map_,dt,support,dx,abilities_.dashTicks ? abilities_.direction : 0,dy);
    security(input);
    const Rect bounds = player_.bounds();
    if (bounds.y > map_.pixelHeight()) { stats_.damage+=health_; health_ = 0; return; }

    if (machines_.obstacle && !stats_.cleared) {
        const auto& rail=*machines_.obstacle;
        const auto side=[&](Rect r) {
            return r.x+r.width<=rail.left ? -1 : r.x>=rail.right+rail.box.width ? 1 : 0;
        };
        const float feet=bounds.y+bounds.height;
        const float floor=rail.box.y+rail.box.height;
        if (feet<floor-160 || bounds.y>=floor) {
            entrySide_=0; // A different floor cannot clear this motor.
        } else if (!side(bounds)) {
            if (!entrySide_) {
                entrySide_=side(rider);
                motorHit_=false;
            }
            motorHit_ |= invulnerability_<=0 && intersects(bounds,rail.box);
        } else if (entrySide_) {
            if (entrySide_!=side(bounds) && !motorHit_) ++stats_.cleared;
            entrySide_=0;
        }
    }
    if (invulnerability_<=0 && (machines_.dangerous(bounds) ||
        (coreState()==CoreState::Active && intersects(bounds,coreField())))) {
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
        const auto previous=enemy.state;
        const float direction=enemy.direction;
        if (smartHounds_) advanceHound(enemy,dt);
        else {
            enemy.x += enemy.direction * 70.0f * dt;
            if (enemy.x >= enemy.right) { enemy.x = enemy.right; enemy.direction = -1.0f; }
            if (enemy.x <= enemy.left) { enemy.x = enemy.left; enemy.direction = 1.0f; }
        }
        // Emit a single cue at the transition, never a retrigger each frame.
        if (enemy.kind=='U' && std::abs(enemy.x-bounds.x)<360 && std::abs(enemy.y-bounds.y)<110) {
            if (previous!=enemy.state && enemy.state==HoundState::Suspicious)
                scanEvent_=std::max(scanEvent_,ScanEvent::Lock);
            if (previous!=enemy.state && enemy.state==HoundState::Pursue)
                scanEvent_=ScanEvent::Discharge;
            if (direction!=enemy.direction)
                scanEvent_=std::max(scanEvent_,ScanEvent::Sweep);
        }
        if (enemy.kind!='U' && enemy.state==HoundState::Pursue && previous!=enemy.state)
            detected_=true;
        const bool hit=enemy.kind=='U' ?
            enemy.state==HoundState::Pursue && intersects(bounds,enemy.field()) :
            enemy.state!=HoundState::Disabled && intersects(bounds,enemy.body());
        if (hit && invulnerability_<=0) {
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
    if (map_.exit() && ready() &&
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
    const bool aerial=hound.kind=='D';
    const bool sees=aerial ?
        std::abs(sensor.x-target.x)<=215 && std::abs(sensor.y-target.y)<=158 &&
        unobstructed(map_,sensor,target) : houndCanSee(map_,sensor,hound.direction,target);
    if (hound.kind=='U') {
        // Turret uses suspicion as its warning, pursuit as discharge and search as cooldown.
        hound.timer+=dt;
        if (hound.state==HoundState::Return) hound.state=HoundState::Patrol;
        if (hound.state==HoundState::Patrol) {
            if (sees) { hound.state=HoundState::Suspicious; hound.timer=0; }
            else if (hound.timer>=2) { hound.direction=-hound.direction; hound.timer=0; }
        } else if (hound.state==HoundState::Suspicious && hound.timer>=1.25f) {
            hound.state=HoundState::Pursue; hound.timer=0;
        } else if (hound.state==HoundState::Pursue && hound.timer>=0.75f) {
            hound.state=HoundState::Search; hound.timer=0;
        } else if (hound.state==HoundState::Search && hound.timer>=3) {
            hound.state=HoundState::Patrol; hound.timer=0;
        }
        return;
    }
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
    if (hound.kind=='A') speed*=0.72f;
    const float oldX=hound.x;
    hound.x=std::clamp(hound.x+hound.direction*speed*dt,hound.left,hound.right);
    if (map_.intersectsSolid(hound.body())) { hound.x=oldX; hound.direction=-hound.direction; }
    if (aerial) {
        const float oldY=hound.y;
        const float destination=hound.baseY+(hound.state==HoundState::Pursue ?
            -76.f : -108.f+14.f*std::sin(stats_.ticks*0.04f));
        hound.y+=std::clamp(destination-hound.y,-48*dt,48*dt);
        if (map_.intersectsSolid(hound.body())) hound.y=oldY;
    }
    if (hound.x>=hound.right && hound.direction>0) hound.direction=-1.0f;
    if (hound.x<=hound.left && hound.direction<0) hound.direction=1.0f;
}
std::vector<World::EnemyView> World::enemies() const {
    std::vector<EnemyView> result;
    snapshotEnemies(result);
    return result;
}
void World::snapshotEnemies(std::vector<EnemyView>& result) const {
    result.clear();
    result.reserve(patrols_.size());
    for (const Patrol& patrol : patrols_)
        result.push_back({patrol.x, patrol.y, patrol.direction,patrol.state,patrol.kind,patrol.body(),patrol.field()});
}

float cameraX(float center, float worldWidth, float viewportWidth) noexcept {
    return std::clamp(center - viewportWidth / 2.0f, 0.0f,
                      std::max(0.0f, worldWidth - viewportWidth));
}
} // namespace roborescue
