#include "roborescue/World.hpp"
#include <algorithm>
#include <utility>

namespace roborescue {
World::World(TileMap map) : map_(std::move(map)), active_(map_.energy().size(), true) {
    player_.reset(map_.spawn().x, map_.spawn().y);
}

void World::restart(InputState& input) noexcept {
    input.reset();
    player_.reset(map_.spawn().x, map_.spawn().y);
    std::fill(active_.begin(), active_.end(), true);
    health_ = config::initialHealth;
    energy_ = config::initialEnergy;
    invulnerability_ = 0.0f;
}

void World::step(InputState& input, float dt) noexcept {
    if (dt <= 0.0f || failed()) return;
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
    if (failed()) return;
    for (std::size_t i = 0; i < active_.size(); ++i) {
        const Point pickup = map_.energy()[i];
        if (active_[i] && intersects(bounds, {pickup.x, pickup.y, config::tileSize * 1.0f,
                                              config::tileSize * 1.0f})) {
            energy_ = std::min(config::maximumEnergy, energy_ + config::pickupEnergy);
            active_[i] = false;
        }
    }
}

float cameraX(float center, float worldWidth, float viewportWidth) noexcept {
    return std::clamp(center - viewportWidth / 2.0f, 0.0f,
                      std::max(0.0f, worldWidth - viewportWidth));
}
} // namespace roborescue
