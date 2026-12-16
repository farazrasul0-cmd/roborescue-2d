#pragma once
#include "roborescue/Config.hpp"
#include <algorithm>
#include <cmath>

namespace roborescue {
struct DisplayArea { unsigned left, top, width, height; };

// Round once in physical pixels so every layer shares exactly the same edges.
inline DisplayArea displayArea(unsigned width,unsigned height) {
    if (!width || !height) return {};
    const double scale=std::min(double(width)/config::windowWidth,double(height)/config::windowHeight);
    const auto w=static_cast<unsigned>(std::lround(config::windowWidth*scale));
    const auto h=static_cast<unsigned>(std::lround(config::windowHeight*scale));
    return {(width-w)/2,(height-h)/2,w,h};
}

inline DisplayArea windowArea(unsigned width,unsigned height) {
    const auto w=std::min(config::windowWidth,width>32 ? width-32 : width);
    const auto h=std::min(config::windowHeight,height>96 ? height-96 : height);
    const auto fit=displayArea(w,h);
    return {(width-fit.width)/2,(height-fit.height)/2,fit.width,fit.height};
}
}
