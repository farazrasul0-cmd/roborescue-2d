#include "roborescue/Art.hpp"
#include <SFML/Graphics/Image.hpp>
#include <initializer_list>
#include <stdexcept>

namespace roborescue {
namespace {
constexpr int width = 16, height = 24;
void fill(sf::Image& image, int frame, int x, int y, int w, int h, sf::Color color) {
    for (int py = y; py < y + h; ++py)
        for (int px = x; px < x + w; ++px)
            if (px >= 0 && px < width && py >= 0 && py < height)
                image.setPixel(static_cast<unsigned>(frame * width + px),
                               static_cast<unsigned>(py), color);
}
void robot(sf::Image& image, int frame) {
    const bool rescue = frame == Art::Rescue;
    const bool enemy = frame == Art::Patrol;
    const sf::Color armor = enemy ? sf::Color(155, 55, 70) :
                             rescue ? sf::Color(176, 229, 202) : sf::Color(226, 236, 240);
    const sf::Color core = enemy ? sf::Color(103, 33, 52) :
                            rescue ? sf::Color(63, 151, 122) : sf::Color(39, 112, 166);
    const sf::Color eye = enemy ? sf::Color(255, 183, 83) : sf::Color(72, 224, 236);
    fill(image,frame,7,0,2,3,core);                 // antenna
    fill(image,frame,3,2,10,7,armor);
    fill(image,frame,4,5,8,3,sf::Color(30, 47, 65));
    fill(image,frame,5,6,2,1,eye);
    fill(image,frame,9,6,2,1,eye);
    fill(image,frame,4,9,8,8,core);
    fill(image,frame,6,11,4,3,armor);
    fill(image,frame,7,12,2,1,enemy ? eye : sf::Color(216, 58, 72));
    int arm = frame == Art::RunA ? 1 : frame == Art::RunB ? -1 : 0;
    fill(image,frame,1,10 + arm,3,7,armor);
    fill(image,frame,12,10 - arm,3,7,armor);
    int leftLeg = frame == Art::RunA ? -2 : frame == Art::Jump ? -2 : 0;
    int rightLeg = frame == Art::RunB ? -2 : frame == Art::Jump ? -2 : 0;
    fill(image,frame,4,17 + leftLeg,3,6,armor);
    fill(image,frame,9,17 + rightLeg,3,6,armor);
    if (frame == Art::Fall) {
        fill(image,frame,1,17,3,2,core);
        fill(image,frame,12,17,3,2,core);
    }
    if (frame == Art::Damage) fill(image,frame,3,2,10,2,sf::Color(240, 83, 92));
}
}

Art::Art() {
    sf::Image image;
    image.create(width * 12, height, sf::Color::Transparent);
    for (int frame = Idle; frame <= Patrol; ++frame) robot(image, frame);
    for (int y=5; y<19; ++y) {
        const int half = y <= 11 ? y - 4 : 18 - y;
        fill(image, Energy, 8 - half, y, half * 2, 1, sf::Color(252, 215, 78));
    }
    for (int y=5; y<23; ++y) {
        const int half = (y - 5) / 2;
        fill(image, Hazard, 8 - half, y, half * 2, 1, sf::Color(233, 65, 70));
    }
    for (int frame : {DoorLocked, DoorOpen}) {
        const sf::Color metal(91, 106, 123);
        fill(image,frame,2,2,12,22,metal);
        fill(image,frame,4,4,8,18,frame == DoorOpen ? sf::Color(44, 160, 143) : sf::Color(95, 37, 53));
        fill(image,frame,10,13,2,2,frame == DoorOpen ? sf::Color(151, 255, 214) : sf::Color(255, 107, 102));
    }
    if (!atlas_.loadFromImage(image)) throw std::runtime_error("Cannot create original sprite atlas");
    atlas_.setSmooth(false);
}

sf::Sprite Art::sprite(Frame frame, float x, float y, float scale, bool faceLeft) const {
    sf::Sprite result(atlas_, sf::IntRect(static_cast<int>(frame)*width, 0, width, height));
    result.setScale(faceLeft ? -scale : scale, scale);
    result.setPosition(faceLeft ? x + width*scale : x, y);
    return result;
}
} // namespace roborescue
