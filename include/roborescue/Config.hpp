#pragma once

namespace roborescue::config {
inline constexpr unsigned windowWidth = 1280;
inline constexpr unsigned windowHeight = 720;
inline constexpr float fixedStepSeconds = 1.0f / 60.0f;
inline constexpr float maxFrameSeconds = 0.25f;
inline constexpr float playerSpeed = 180.0f;
inline constexpr float playerWidth = 56.0f;
inline constexpr float playerHeight = 72.0f;
inline constexpr float groundTop = 590.0f;
inline constexpr float leftEdge = 32.0f;
inline constexpr float rightEdge = static_cast<float>(windowWidth) - 32.0f;
inline constexpr float playerStartX = (static_cast<float>(windowWidth) - playerWidth) / 2.0f;
inline constexpr float playerTop = groundTop - playerHeight;
} // namespace roborescue::config
