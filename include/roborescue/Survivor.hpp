#pragma once

namespace roborescue {
enum class SurvivorState { Captive, BeingRescued, Recovering, Rescued };

// Simulation-only, fixed-step rescue sequence. Interruption during release
// restarts from Captive; once locks open, recovery finishes without the player.
class Survivor {
public:
    void reset() noexcept { state_=SurvivorState::Captive; elapsed_=0.0f; }
    bool begin() noexcept;
    void interrupt() noexcept;
    bool step(float dt) noexcept;
    [[nodiscard]] SurvivorState state() const noexcept { return state_; }
    [[nodiscard]] float elapsed() const noexcept { return elapsed_; }
private:
    SurvivorState state_=SurvivorState::Captive;
    float elapsed_=0.0f;
};
}
