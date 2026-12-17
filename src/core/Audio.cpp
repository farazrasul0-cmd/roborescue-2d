#include "roborescue/Audio.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
Audio::Audio(const std::filesystem::path& root) {
    const char* names[Count]={"jump","land","energy","rescue","damage","warning",
                              "dash","emp","complete","repair","terminal","shutdown","dock","victory","sweep","lock","discharge","alert","barrier","core","laboratory","factory","control"};
    for (int i=0;i<Count;++i) {
        const auto path=root/"audio"/(std::string(names[i])+".wav");
        std::error_code error;
        if (std::filesystem::is_regular_file(path,error) && buffers_[i].loadFromFile(path.string()))
            sounds_[i].setBuffer(buffers_[i]);
    }
    for(int i=Lab;i<Count;++i) sounds_[i].setLoop(true);
    applyVolume();
}
void Audio::adjust(int change) {
    if (!change) muted_=!muted_;
    else volume_=std::clamp(volume_+change,0,100);
    applyVolume();
}
void Audio::stopEffects() {
    for (int i=0;i<Lab;++i) if (sounds_[i].getBuffer()) sounds_[i].stop();
}
void Audio::adjustMusic(int change) {
    musicPercent_=std::clamp(musicPercent_+change,0,100);
    applyVolume();
}
void Audio::applyVolume() {
    for (int i=0;i<Count;++i)
        sounds_[i].setVolume(muted_ ? 0.f : volume_*(i>=Lab ? musicPercent_/100.f : 0.72f));
}
void Audio::play(Cue cue) {
    if (!muted_ && volume_>0 && sounds_[cue].getBuffer()) sounds_[cue].play();
}
void Audio::music(bool playing,int sector) {
    const int wanted=playing ? Lab+sector : -1;
    if (wanted==playing_) return;
    if (playing_>=Lab && sounds_[playing_].getBuffer()) sounds_[playing_].pause();
    playing_=wanted;
    if (playing_>=Lab && playing_<Count && sounds_[playing_].getBuffer()) sounds_[playing_].play();
}
void Audio::update(const World& w,Statistics before,bool grounded,unsigned terminals,CoreState core) {
    switch (w.scanEvent()) {
    case ScanEvent::Sweep: play(Sweep); break;
    case ScanEvent::Lock: play(Lock); break;
    case ScanEvent::Discharge: play(Discharge); break;
    case ScanEvent::None: break;
    }
    if (terminals!=w.online()) play(Terminal);
    if (core!=w.coreState() && w.coreState()==CoreState::Disabled) play(Shutdown);
    if (core!=w.coreState() && w.coreState()==CoreState::Warning) play(Core);
    if (w.detected()) play(Alert);
    const auto& m=w.machines();
    const auto near=[&](const Rect& b) {
        return std::abs(w.player().x()-b.x)<360 && std::abs(w.player().y()-b.y)<120;
    };
    bool energize=m.barrier && m.cycle==165 && near(*m.barrier);
    for(const auto& arc:m.arcs)
        energize |= m.arcTick(arc)==150 && near(arc);
    if (energize) play(Barrier);
    if (w.machines().steam && w.machines().cycle==10 &&
        std::abs(w.player().x()-w.machines().steam->x)<450) play(Warning);
    const auto& s=w.stats();
    if (grounded && w.player().velocityY()<0) play(Jump);
    if (!grounded && w.player().grounded() && before.ticks) play(Land);
    if (s.cells>before.cells) play(Energy);
    if (s.rescues>before.rescues) play(Rescue);
    if (s.damage>before.damage) play(Damage);
    if (s.dashes>before.dashes) play(Dash);
    if (s.pulses>before.pulses) play(Pulse);
    if (s.repairs>before.repairs) play(Repair);
    if (s.levels>before.levels) play(w.map().core() ? Victory : Complete);
    for (const auto& lift:w.machines().lifts)
        if (lift.wait==60 && std::abs(w.player().x()-lift.box.x)<180 &&
            std::abs(w.player().y()+72-lift.box.y)<105)
            play(Dock);
    if (w.machines().barrier && w.machines().cycle==120 &&
        std::abs(w.player().x()-w.machines().barrier->x)<500) play(Warning);
}
}
