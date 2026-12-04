#pragma once
#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Texture.hpp>

namespace roborescue {
// Runtime-generated original pixel art; one texture owns every sprite frame.
class Art {
public:
    enum Frame { Idle, RunA, RunB, Jump, Fall, Damage, Rescue, Patrol, Energy,
                 Hazard, DoorLocked, DoorOpen };
    Art();
    [[nodiscard]] sf::Sprite sprite(Frame frame, float x, float y,
                                    float scale = 3.0f, bool faceLeft = false) const;

private:
    sf::Texture atlas_;
};
} // namespace roborescue
