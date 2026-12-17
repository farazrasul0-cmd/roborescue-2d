#pragma once
#include "roborescue/World.hpp"
#include <SFML/Audio.hpp>
#include <array>
#include <filesystem>

namespace roborescue {
class Audio {
public:
    explicit Audio(const std::filesystem::path& root);
    void update(const World& world, Statistics before, bool grounded,unsigned terminals,CoreState core);
    void music(bool playing,int sector);
    void adjust(int change);
    void adjustMusic(int change);
    void stopEffects();
private:
    enum Cue { Jump, Land, Energy, Rescue, Damage, Warning, Dash, Pulse, Complete, Repair, Terminal, Shutdown, Dock, Victory, Sweep, Lock, Discharge, Alert, Barrier, Core, Lab, Factory, Control, Count };
    std::array<sf::SoundBuffer,Count> buffers_;
    std::array<sf::Sound,Count> sounds_;
    void applyVolume();
    int volume_=60, musicPercent_=24, playing_=-1;
    bool muted_=false;
    void play(Cue cue);
};
}
