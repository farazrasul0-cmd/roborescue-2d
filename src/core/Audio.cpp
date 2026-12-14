#include "roborescue/Audio.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
Audio::Audio(const std::filesystem::path& root) {
    const char* names[Count]={"jump","land","energy","rescue","damage","warning",
                              "dash","emp","complete","repair","laboratory"};
    for (int i=0;i<Count;++i) {
        const auto path=root/"audio"/(std::string(names[i])+".wav");
        std::error_code error;
        if (std::filesystem::is_regular_file(path,error) && buffers_[i].loadFromFile(path.string()))
            sounds_[i].setBuffer(buffers_[i]);
    }
    sounds_[Lab].setLoop(true);
    applyVolume();
}
void Audio::adjust(int change) {
    if (!change) muted_=!muted_;
    else volume_=std::clamp(volume_+change,0,100);
    applyVolume();
}
void Audio::applyVolume() {
    for (int i=0;i<Count;++i)
        sounds_[i].setVolume(muted_ ? 0.f : volume_*(i==Lab ? 0.24f : 1.f));
}
void Audio::play(Cue cue) {
    if (sounds_[cue].getBuffer()) sounds_[cue].play();
}
void Audio::music(bool playing) {
    if (!sounds_[Lab].getBuffer()) return;
    if (playing && sounds_[Lab].getStatus()!=sf::Sound::Playing) play(Lab);
    if (!playing && sounds_[Lab].getStatus()==sf::Sound::Playing) sounds_[Lab].pause();
}
void Audio::update(const World& w, Statistics before, bool grounded) {
    const auto& s=w.stats();
    if (grounded && w.player().velocityY()<0) play(Jump);
    if (!grounded && w.player().grounded() && before.ticks) play(Land);
    if (s.cells>before.cells) play(Energy);
    if (s.rescues>before.rescues) play(Rescue);
    if (s.damage>before.damage) play(Damage);
    if (s.dashes>before.dashes) play(Dash);
    if (s.pulses>before.pulses) play(Pulse);
    if (s.repairs>before.repairs) play(Repair);
    if (s.levels>before.levels) play(Complete);
    if (w.machines().barrier && w.machines().cycle==120 &&
        std::abs(w.player().x()-w.machines().barrier->x)<500) play(Warning);
}
}
