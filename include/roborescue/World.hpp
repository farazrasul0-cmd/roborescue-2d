#pragma once
#include "roborescue/Player.hpp"
#include "roborescue/TileMap.hpp"
#include <vector>

namespace roborescue {
class World {
public:
    explicit World(TileMap map);
    void step(InputState& input, float dt) noexcept;
    void restart(InputState& input);
    [[nodiscard]] const TileMap& map() const noexcept { return map_; }
    [[nodiscard]] const Player& player() const noexcept { return player_; }
    [[nodiscard]] int health() const noexcept { return health_; }
    [[nodiscard]] int energy() const noexcept { return energy_; }
    [[nodiscard]] bool failed() const noexcept { return health_ == 0; }
    [[nodiscard]] bool pickupActive(std::size_t index) const noexcept { return active_[index]; }
    [[nodiscard]] bool rescueActive(std::size_t index) const noexcept { return rescueActive_[index]; }
    [[nodiscard]] std::size_t rescued() const noexcept { return rescued_; }
    [[nodiscard]] bool complete() const noexcept { return complete_; }
    struct EnemyView { float x, y, direction; };
    [[nodiscard]] std::vector<EnemyView> enemies() const;
    [[nodiscard]] float invulnerability() const noexcept { return invulnerability_; }

private:
    TileMap map_;
    Player player_;
    std::vector<bool> active_;
    std::vector<bool> rescueActive_;
    struct Patrol { float x, y, left, right, direction; };
    std::vector<Patrol> patrols_;
    std::size_t rescued_ = 0;
    bool complete_ = false;
    int health_ = config::initialHealth;
    int energy_ = config::initialEnergy;
    float invulnerability_ = 0.0f;
};

[[nodiscard]] float cameraX(float playerCenter, float worldWidth, float viewportWidth) noexcept;
} // namespace roborescue
