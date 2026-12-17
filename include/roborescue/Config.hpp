#pragma once

namespace roborescue::config {
inline constexpr unsigned windowWidth = 1280;
inline constexpr unsigned windowHeight = 720;
inline constexpr float laboratoryCameraZoom = 1.17f;
inline constexpr float fixedStepSeconds = 1.0f / 60.0f;
inline constexpr float maxFrameSeconds = 5 * fixedStepSeconds;
inline constexpr float playerSpeed = 180.0f;
inline constexpr float playerWidth = 56.0f;
inline constexpr float playerHeight = 72.0f;
inline constexpr float groundTop = 590.0f;
inline constexpr float leftEdge = 32.0f;
inline constexpr float rightEdge = static_cast<float>(windowWidth) - 32.0f;
inline constexpr float playerStartX = (static_cast<float>(windowWidth) - playerWidth) / 2.0f;
inline constexpr float playerTop = groundTop - playerHeight;
inline constexpr int tileSize = 32;
inline constexpr float jumpVelocity = -390.0f;
inline constexpr float gravity = 980.0f;
inline constexpr float maxFallSpeed = 900.0f;
inline constexpr int initialHealth = 3;
inline constexpr int initialEnergy = 50;
inline constexpr int maximumEnergy = 100;
inline constexpr int pickupEnergy = 25;
inline constexpr float invulnerabilitySeconds = 1.0f;
} // namespace roborescue::config
