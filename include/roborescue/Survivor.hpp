#pragma once

namespace roborescue {
enum class SurvivorState { Captive, BeingRescued, Recovering, Rescued };

// Contact awards the rescue once. The remaining states only animate extraction.
class Survivor {
public:
    void reset() noexcept { state_=SurvivorState::Captive; elapsed_=0.0f; }
    bool begin() noexcept;
    void step(float dt) noexcept;
    [[nodiscard]] SurvivorState state() const noexcept { return state_; }
    [[nodiscard]] float elapsed() const noexcept { return elapsed_; }
private:
    SurvivorState state_=SurvivorState::Captive;
    float elapsed_=0.0f;
};
}
