#include "roborescue/VisualDynamics.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
void DisplaySettings::adjustBrightness(int direction) noexcept {
    brightness=std::clamp(brightness+direction*0.05f,0.80f,1.20f);
}
void DisplaySettings::adjustAmbient(int direction) noexcept {
    ambient=std::clamp(ambient+direction*0.05f,0.55f,1.0f);
}
float backgroundGain(const DisplaySettings& settings,GraphicsQuality quality,
                     bool shaderReady) noexcept {
    if (!shaderReady || quality==GraphicsQuality::Low) return 1.0f;
    return std::min(1.0f,settings.ambient+
                    (quality==GraphicsQuality::Medium ? 0.07f : 0.0f));
}
void CameraController::followHeight(float target, float maximum, float dt, bool grounded) noexcept {
    if (dt <= 0) return;
    // Keep the last floor steady through a normal 74 px arc. Follow long drops.
    constexpr float margin = 80.0f;
    anchor_ = grounded ? target : std::clamp(anchor_, target-margin, target+margin);
    step(anchor_, maximum, dt);
}
void CameraController::step(float target, float maximum, float dt) noexcept {
    if (dt <= 0) return;
    target = std::clamp(target, 0.0f, std::max(0.0f, maximum));
    // Continuous-time smoothing gives the same response at different render rates.
    const float response = 1.0f - std::exp(-8.0f * dt);
    position_ = std::clamp(position_ + (target - position_) * response,
                           0.0f, std::max(0.0f, maximum));
}
void VisualAnimation::reset() noexcept {
    state_=VisualState::Idle; elapsed_=0; previousGrounded_=true;
}
void VisualAnimation::step(float dt, bool grounded, float velocityY, bool moving,
                           bool damaged, bool rescued, bool failed) noexcept {
    if (dt <= 0) return;
    VisualState next=VisualState::Idle;
    if (failed) next=VisualState::Failure;
    else if (damaged) next=VisualState::Damage;
    else if (rescued) next=VisualState::Rescue;
    else if (!grounded && previousGrounded_) next=VisualState::Takeoff;
    else if (!grounded && state_==VisualState::Takeoff && elapsed_+dt<0.033f)
        next=VisualState::Takeoff;
    else if (!grounded) next=velocityY<0 ? VisualState::Rise : VisualState::Fall;
    else if (!previousGrounded_) next=VisualState::Land;
    else if (grounded && state_==VisualState::Land && elapsed_+dt<0.033f)
        next=VisualState::Land;
    else if (moving) next=VisualState::Run;
    if (next!=state_) { state_=next; elapsed_=0; }
    else elapsed_+=dt;
    previousGrounded_=grounded;
}
unsigned VisualAnimation::frame() const noexcept {
    switch (state_) {
    case VisualState::Run: return 1 + static_cast<unsigned>(elapsed_/0.11f)%2;
    case VisualState::Takeoff: case VisualState::Land: return 3;
    case VisualState::Rise: case VisualState::Rescue: return 4;
    case VisualState::Fall: case VisualState::Damage: case VisualState::Failure: return 5;
    default: return 0;
    }
}
void ParticleSystem::emit(float x,float y,unsigned count,std::uint32_t seed,
                          std::uint8_t red,std::uint8_t green,std::uint8_t blue) noexcept {
    for (unsigned i=0;i<count && size_<capacity;++i) {
        seed=1664525u*seed+1013904223u;
        const float angle=static_cast<float>(seed%6283u)*0.001f;
        seed=1664525u*seed+1013904223u;
        const float speed=30.0f+static_cast<float>(seed%85u);
        Particle& p=particles_[size_++];
        p={x,y,std::cos(angle)*speed,std::sin(angle)*speed-18.0f,
           0.25f+static_cast<float>(seed%35u)*0.01f,0,red,green,blue};
        p.maximumLife=p.life;
    }
}
void ParticleSystem::step(float dt) noexcept {
    if (dt<=0) return;
    for (std::size_t i=0;i<size_;) {
        Particle& p=particles_[i];
        p.x+=p.vx*dt; p.y+=p.vy*dt; p.vy+=120.0f*dt; p.life-=dt;
        if (p.life<=0) particles_[i]=particles_[--size_];
        else ++i;
    }
}
}
