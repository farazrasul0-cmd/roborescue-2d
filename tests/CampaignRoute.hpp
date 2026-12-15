#pragma once
#include "roborescue/World.hpp"
#include <cmath>

namespace roborescue {
// Drive the same buttons as a player. Observe the lift, gate and scanner signals.
inline void routeInput(const World& w,InputState& in,bool tactical,bool waitForDeck=false) {
    const auto& map=w.map();
    const auto& p=w.player();
    const float x=p.x(),feet=p.y()+72;
    bool wait=false,jump=false,pulse=false;
    // At the far wall, ride up, go left for the captive and take the second lift.
    const float middle=map.exit()->y+32+192;
    const bool returning=feet<=middle && feet>middle-192;
    if (feet<=middle) {
        bool hop=false;
        for (auto h:map.hazards()) {
            if (std::abs(h.y+32-feet)>1) continue;
            const float gap=returning ? x-h.x-32 : h.x-x-56;
            hop |= gap>18 && gap<=24;
        }
        for (const auto& l:w.machines().lifts)
            if (returning && x==l.box.x && feet==l.bottom+32)
                hop |= l.box.y==l.bottom && l.wait>25;
        for (const auto& arc:w.machines().arcs) {
            if (std::abs(arc.y+arc.height-feet)>1) continue;
            const float gap=returning ? x-arc.x-arc.width : arc.x-x-56;
            const auto phase=w.machines().arcPhase(arc);
            if (gap>=18 && gap<=24 && (phase==Phase::Warning || phase==Phase::Active))
                wait=true;
        }
        in.set(MoveKey::D,!returning && !wait);
        in.set(MoveKey::A,returning && !wait);
        in.setJump(!waitForDeck && hop && p.grounded());
        return;
    }
    const auto near=[&](float left) {return x>=left-82 && x<left-60;};
    for(auto h:map.hazards()) jump |= h.y>=middle && near(h.x);
    if(map.platform()) jump |= near(map.platform()->x+16);
    for(const auto& l:w.machines().lifts) {
        if(l.bottom>middle && x>=l.box.x+36 && x<l.box.x+96 && feet>l.bottom+1)
            jump |= l.box.y==l.bottom && l.wait>25;
    }
    for(auto e:w.enemies()) {
        if (e.kind=='A' && e.direction<0 && e.x-x<103 && e.x-x>60) jump=true;
        if (e.kind=='A' && e.direction>0 && e.x-x<79 && e.x-x>55) jump=true;
        if (e.kind=='U' && x>e.x-133 && x<e.x-94 &&
            (e.state==HoundState::Suspicious || e.state==HoundState::Pursue)) wait=true;
        if ((e.kind=='A'||e.kind=='U') && e.x-x>65 && e.x-x<120 && !w.stats().pulses) pulse=true;
    }
    if (map.steam() && x>=map.steam()->x-80 && x<map.steam()->x-56)
        wait |= (w.machines().cycle+90)%240>=100 && (w.machines().cycle+90)%240<220;
    if(map.core() && x>=w.coreField().x-82 && x<w.coreField().x-56)
        wait |= w.coreState()!=CoreState::Cooling;
    if(map.core()) jump |= x==25*32-56 || x==36*32-56;
    else jump |= x==69*32-56 || x==79*32-56;
    if (map.core() && x>=1365 && x<1370 && w.stats().ticks<(tactical?690u:686u)) wait=true;
    in.set(MoveKey::D,!wait);
    in.setJump(!waitForDeck && jump && p.grounded());
    in.setTerminal(w.nearbyTerminal().has_value());
    in.setPulse(tactical && pulse);
    in.setDash(tactical && w.stats().ticks==2);
}
}
