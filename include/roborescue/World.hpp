#pragma once
#include "roborescue/Player.hpp"
#include "roborescue/Machinery.hpp"
#include "roborescue/TileMap.hpp"
#include "roborescue/Survivor.hpp"
#include <optional>
#include <vector>

namespace roborescue {
enum class ScanEvent { None, Sweep, Lock, Discharge };
enum class CoreState { Dormant, Warning, Active, Cooling, Disabled };
enum class HoundState { Patrol, Suspicious, Pursue, Search, Return, Disabled };
struct Statistics {
    unsigned ticks=0, rescues=0, cells=0, repairs=0, damage=0, dashes=0, pulses=0, levels=0, cleared=0;
    unsigned score() const noexcept { return 500*rescues+50*cells+25*repairs+1000*levels; }
    Statistics operator+(const Statistics& s) const noexcept {
        return {ticks+s.ticks,rescues+s.rescues,cells+s.cells,repairs+s.repairs,
                damage+s.damage,dashes+s.dashes,pulses+s.pulses,levels+s.levels,cleared+s.cleared};
    }
};
struct Abilities {
    int dashTicks=0, dashCooldown=0, pulseCooldown=0, denied=0;
    int facing=1, direction=1;
    Point origin{};
};
class World {
public:
    explicit World(TileMap map,bool smartHounds=false, int startingEnergy=config::initialEnergy);
    void step(InputState& input, float dt) noexcept;
    const Machinery& machines() const noexcept { return machines_; }
    bool repairActive(std::size_t i) const noexcept { return repairs_[i]; }
    const Statistics& stats() const noexcept { return stats_; }
    bool detected() const noexcept { return detected_; }
    ScanEvent scanEvent() const noexcept { return scanEvent_; }
    int repairFlash() const noexcept { return repairFlash_; }
    const Abilities& abilities() const noexcept { return abilities_; }
    void restart(InputState& input);
    [[nodiscard]] const TileMap& map() const noexcept { return map_; }
    [[nodiscard]] const Player& player() const noexcept { return player_; }
    [[nodiscard]] int health() const noexcept { return health_; }
    [[nodiscard]] int energy() const noexcept { return energy_; }
    [[nodiscard]] bool failed() const noexcept { return health_ == 0; }
    [[nodiscard]] bool pickupActive(std::size_t index) const noexcept { return active_[index]; }
    [[nodiscard]] bool rescueActive(std::size_t index) const noexcept { return rescueActive_[index]; }
    [[nodiscard]] SurvivorState survivorState(std::size_t index) const noexcept {
        return survivors_[index].state();
    }
    [[nodiscard]] float survivorElapsed(std::size_t index) const noexcept {
        return survivors_[index].elapsed();
    }
    [[nodiscard]] std::size_t rescued() const noexcept { return stats_.rescues; }
    [[nodiscard]] bool complete() const noexcept { return complete_; }
    struct EnemyView {
        float x, y, direction;
        HoundState state;
        char kind;
        Rect body, field;
    };
    std::optional<std::size_t> nearbyTerminal() const noexcept;
    bool activated(std::size_t i) const noexcept { return switches_[i]; }
    unsigned online() const noexcept;
    CoreState coreState() const noexcept;
    Rect coreField() const noexcept;
    bool ready() const noexcept { return rescued()==map_.rescues().size() && map_.unlocked(); }
    void snapshotEnemies(std::vector<EnemyView>& out) const;
    [[nodiscard]] std::vector<EnemyView> enemies() const;
    [[nodiscard]] float invulnerability() const noexcept { return invulnerability_; }

private:
    TileMap map_;
    std::vector<bool> switches_;
    int coreTick_=-1;
    void security(InputState& input) noexcept;
    Machinery machines_;
    std::vector<bool> repairs_;
    int startingEnergy_;
    Statistics stats_;
    // TileMap allows one motor per sector. Its sweep, not its changing x, defines entry.
    int entrySide_=0;
    bool motorHit_=false;
    bool detected_=false;
    ScanEvent scanEvent_=ScanEvent::None;
    int repairFlash_=0;
    Abilities abilities_;
    void useAbilities(InputState& input) noexcept;
    Player player_;
    std::vector<bool> active_;
    std::vector<bool> rescueActive_;
    std::vector<Survivor> survivors_;
    bool smartHounds_ = false;
    struct Patrol {
        float x, y, left, right, direction;
        float home=0.0f, lastKnownX=0.0f, timer=0.0f;
        HoundState state=HoundState::Patrol;
        char kind='M';
        float baseY=0;
        Rect body() const noexcept {
            if(kind=='A') return {x,y,30,36};
            return {x,y,24,28};
        }
        Rect field() const noexcept { return {x-36,y-36,96,64}; }
    };
    std::vector<Patrol> patrols_;
    bool complete_ = false;
    int health_ = config::initialHealth;
    int energy_ = config::initialEnergy;
    float invulnerability_ = 0.0f;
    void advanceHound(Patrol& hound,float dt) noexcept;
};

[[nodiscard]] float cameraX(float playerCenter, float worldWidth, float viewportWidth) noexcept;
} // namespace roborescue
