#include "roborescue/Survivor.hpp"

namespace roborescue {
bool Survivor::begin() noexcept {
    if (state_!=SurvivorState::Captive) return false;
    state_=SurvivorState::BeingRescued;elapsed_=0.0f;return true;
}
void Survivor::step(float dt) noexcept {
    if (dt<=0 || state_==SurvivorState::Captive || state_==SurvivorState::Rescued) return;
    elapsed_+=dt;
    if (elapsed_ >= 1.0f - 0.00001f) state_=SurvivorState::Rescued;
    else if (elapsed_ >= 0.4f) state_=SurvivorState::Recovering;
}
}
