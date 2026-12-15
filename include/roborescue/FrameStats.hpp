#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <ostream>

namespace roborescue {
struct FrameSample {
    float ms=0, simulation=0, audio=0, submission=0, present=0;
    unsigned updates=0, particles=0;
    float y=0, vy=0;
    bool grounded=false;
};

// One row per displayed gameplay frame. Export is explicit and never runs in step().
class FrameStats {
public:
    static constexpr std::size_t capacity=240;
    void clear() noexcept { count_=next_=0; peak_=0; sum_=0; }
    void add(FrameSample s) noexcept {
        if (!(s.ms>0) || !std::isfinite(s.ms)) return;
        if(count_==capacity) sum_-=samples_[next_].ms;
        else ++count_;
        samples_[next_]=s;
        next_=(next_+1)%capacity;
        sum_+=s.ms;
        peak_=std::max(peak_,s.ms);
    }
    std::size_t size() const noexcept { return count_; }
    FrameSample last() const noexcept {
        return count_ ? samples_[(next_+capacity-1)%capacity] : FrameSample{};
    }
    double averageFps() const noexcept { return count_ ? 1000.0*count_/sum_ : 0; }
    float peak() const noexcept { return peak_; }
    std::array<float,2> tails() const {
        if (!count_) return {};
        std::array<float,capacity> sorted{};
        for(std::size_t i=0;i<count_;++i) sorted[i]=samples_[i].ms;
        std::sort(sorted.begin(),sorted.begin()+count_);
        return {sorted[(95*count_-1)/100],sorted[(99*count_-1)/100]};
    }
    void write(std::ostream& out) const {
        out<<"frame_ms,sim_ms,audio_ms,submit_ms,present_ms,steps,particles,y,vy,grounded\n";
        for(std::size_t i=0;i<count_;++i) {
            const auto& s=samples_[(next_+capacity-count_+i)%capacity];
            out<<s.ms<<','<<s.simulation<<','<<s.audio<<','<<s.submission<<','<<s.present
               <<','<<s.updates<<','<<s.particles<<','<<s.y<<','<<s.vy<<','<<s.grounded<<'\n';
        }
    }
private:
    std::array<FrameSample,capacity> samples_{};
    std::size_t next_=0,count_=0;
    float peak_=0;
    double sum_=0;
};
}
