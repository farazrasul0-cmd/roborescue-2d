#pragma once
#include "roborescue/TileMap.hpp"
#include <cstdint>

namespace roborescue {
enum class Phase { Inactive, Warning, Active, Cooling };

struct Rail {
    Rect box;
    float left, right, speed;
    float advance(float dt) noexcept;
};

struct Machinery {
    static constexpr std::uint32_t defaultSeed = 4102;
    explicit Machinery(const TileMap& map, std::uint32_t seed=defaultSeed);
    void advance(float dt) noexcept;
    Phase phase() const noexcept;
    bool dangerous(Rect bounds) const noexcept;
    std::optional<Rect> barrier;
    std::optional<Rail> obstacle, platform;
    int cycle = 0;
    std::uint32_t seed;
};
}
