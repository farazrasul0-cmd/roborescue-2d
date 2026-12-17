#include "roborescue/Display.hpp"
#include <string>

using namespace roborescue;
bool matches(DisplayArea a,unsigned x,unsigned y,unsigned w,unsigned h) {
    return a.left==x && a.top==y && a.width==w && a.height==h;
}

int main(int argc,char** argv) {
    if (argc!=2) return 1;
    const std::string name=argv[1];
    if (name=="native")
        return !(matches(displayArea(1920,1080),0,0,1920,1080) &&
                 matches(displayArea(3840,2160),0,0,3840,2160));
    if (name=="ultrawide")
        return !matches(displayArea(3440,1440),440,0,2560,1440);
    if (name=="tall")
        return !(matches(displayArea(1024,768),0,96,1024,576) &&
                 matches(displayArea(1920,1200),0,60,1920,1080));
    if (name=="windowed")
        return !(matches(windowArea(1920,1080),320,180,1280,720) &&
                 matches(windowArea(1024,768),16,105,992,558));
    if (name=="rounding") {
        for (unsigned w=320;w<=3840;w+=7) {
            for (unsigned h=240;h<=2160;h+=13) {
                const auto a=displayArea(w,h);
                if (a.left*2+a.width>w || a.top*2+a.height>h ||
                    w-a.left*2-a.width>1 || h-a.top*2-a.height>1 ||
                    (a.width!=w && a.height!=h) ||
                    std::abs(int(a.width*9)-int(a.height*16))>8) return 1;
            }
        }
        return !matches(displayArea(0,0),0,0,0,0);
    }
    return 1;
}
