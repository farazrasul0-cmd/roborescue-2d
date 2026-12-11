#include "roborescue/Survivor.hpp"

namespace roborescue {
bool Survivor::begin() noexcept {
    if (state_!=SurvivorState::Captive) return false;
    state_=SurvivorState::BeingRescued;elapsed_=0.0f;return true;
}
void Survivor::interrupt() noexcept {
    if (state_==SurvivorState::BeingRescued) reset();
}
bool Survivor::step(float dt) noexcept {
    if (dt<=0.0f) return false;
    if (state_!=SurvivorState::BeingRescued && state_!=SurvivorState::Recovering) return false;
    elapsed_+=dt;
    if (state_==SurvivorState::BeingRescued && elapsed_>=1.0f) {
        state_=SurvivorState::Recovering;elapsed_=0.0f;
    } else if (state_==SurvivorState::Recovering && elapsed_>=0.8f) {
        state_=SurvivorState::Rescued;elapsed_=0.0f;return true;
    }
    return false;
}
}
