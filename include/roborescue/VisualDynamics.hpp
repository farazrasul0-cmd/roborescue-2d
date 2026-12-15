#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace roborescue {
struct SpriteFrame { int left, top, width, height; };
enum class GraphicsQuality { Low, Medium, High };
[[nodiscard]] constexpr GraphicsQuality nextGraphicsQuality(GraphicsQuality value) noexcept {
    return value==GraphicsQuality::High ? GraphicsQuality::Medium :
           value==GraphicsQuality::Medium ? GraphicsQuality::Low : GraphicsQuality::High;
}
struct DisplaySettings {
    float brightness = 1.0f, ambient = 0.86f;
    bool bloom = true;
    void adjustBrightness(int direction) noexcept;
    void adjustAmbient(int direction) noexcept;
    void toggleBloom() noexcept { bloom = !bloom; }
};
[[nodiscard]] float backgroundGain(const DisplaySettings& settings,
                                   GraphicsQuality quality, bool shaderReady) noexcept;
inline constexpr std::array<SpriteFrame,6> laboratoryPlayerFrames{{
    {160,8,235,458}, {568,37,382,475}, {1065,37,418,427},
    {65,654,352,347}, {590,512,342,442}, {1088,513,375,445}
}};
class CameraController {
public:
    void reset(float target = 0.0f) noexcept { position_ = anchor_ = target; }
    void followHeight(float target, float maximum, float dt, bool grounded) noexcept;
    void step(float target, float maximum, float dt) noexcept;
    [[nodiscard]] float position() const noexcept { return position_; }
private:
    float position_ = 0.0f, anchor_ = 0.0f;
};

enum class VisualState { Idle, Run, Takeoff, Rise, Fall, Land, Damage, Rescue, Failure };
class VisualAnimation {
public:
    void reset() noexcept;
    void step(float dt, bool grounded, float velocityY, bool moving,
              bool damaged, bool rescued, bool failed) noexcept;
    [[nodiscard]] VisualState state() const noexcept { return state_; }
    [[nodiscard]] unsigned frame() const noexcept;
    [[nodiscard]] float elapsed() const noexcept { return elapsed_; }
private:
    VisualState state_ = VisualState::Idle;
    float elapsed_ = 0.0f;
    bool previousGrounded_ = true;
};

struct Particle {
    float x=0, y=0, vx=0, vy=0, life=0, maximumLife=0;
    std::uint8_t red=255, green=255, blue=255;
};
class ParticleSystem {
public:
    static constexpr std::size_t capacity = 96;
    void clear() noexcept { size_ = 0; }
    void emit(float x, float y, unsigned count, std::uint32_t seed,
              std::uint8_t red, std::uint8_t green, std::uint8_t blue) noexcept;
    void step(float dt) noexcept;
    [[nodiscard]] std::size_t size() const noexcept { return size_; }
    [[nodiscard]] const Particle& at(std::size_t index) const noexcept { return particles_[index]; }
private:
    std::array<Particle, capacity> particles_{};
    std::size_t size_ = 0;
};
}
