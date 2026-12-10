#include "roborescue/World.hpp"
#include <algorithm>
#include <cmath>
#include <utility>

namespace roborescue {
World::World(TileMap map) : map_(std::move(map)), active_(map_.energy().size(), true),
                            rescueActive_(map_.rescues().size(), true) {
    InputState initial;
    restart(initial);
}

void World::restart(InputState& input) {
    input.reset();
    player_.reset(map_.spawn().x, map_.spawn().y);
    std::fill(active_.begin(), active_.end(), true);
    std::fill(rescueActive_.begin(), rescueActive_.end(), true);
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
                            first * config::tileSize * 1.0f,
                            (last + 1) * config::tileSize - 24.0f, 1.0f});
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

    for (const Point& hazard : map_.hazards()) {
        if (intersects(bounds, {hazard.x, hazard.y, config::tileSize * 1.0f,
                                config::tileSize * 1.0f}) && invulnerability_ <= 0.0f) {
            --health_;
            invulnerability_ = config::invulnerabilitySeconds;
            break;
        }
    }
    for (Patrol& enemy : patrols_) {
        enemy.x += enemy.direction * 70.0f * dt;
        if (enemy.x >= enemy.right) { enemy.x = enemy.right; enemy.direction = -1.0f; }
        if (enemy.x <= enemy.left) { enemy.x = enemy.left; enemy.direction = 1.0f; }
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
    for (std::size_t i = 0; i < rescueActive_.size(); ++i) {
        const Point target = map_.rescues()[i];
        if (rescueActive_[i] && intersects(bounds, {target.x, target.y, 32.0f, 32.0f})) {
            rescueActive_[i] = false;
            ++rescued_;
        }
    }
    if (map_.exit() && rescued_ == rescueActive_.size() &&
        intersects(bounds, {map_.exit()->x, map_.exit()->y, 32.0f, 32.0f})) complete_ = true;
}

std::vector<World::EnemyView> World::enemies() const {
    std::vector<EnemyView> result;
    result.reserve(patrols_.size());
    for (const Patrol& patrol : patrols_)
        result.push_back({patrol.x, patrol.y, patrol.direction});
    return result;
}

float cameraX(float center, float worldWidth, float viewportWidth) noexcept {
    return std::clamp(center - viewportWidth / 2.0f, 0.0f,
                      std::max(0.0f, worldWidth - viewportWidth));
}
} // namespace roborescue
