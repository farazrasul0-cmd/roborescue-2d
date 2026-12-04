#include "roborescue/LaboratoryVisuals.hpp"
#include "roborescue/Config.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

namespace roborescue {
namespace {
void load(sf::Texture& texture, const std::filesystem::path& path) {
    if (!texture.loadFromFile(path.string()))
        throw std::runtime_error("Missing visual asset: " + path.string());
    texture.setSmooth(true);
}
void rect(sf::RenderWindow& window, sf::FloatRect box, sf::Color color) {
    sf::RectangleShape shape({box.width,box.height});
    shape.setPosition(box.left,box.top); shape.setFillColor(color); window.draw(shape);
}
void sprite(sf::RenderWindow& window, const sf::Texture& texture, sf::IntRect section,
            float x, float y, float scale, bool flipped = false) {
    sf::Sprite image(texture,section);
    image.setScale(flipped ? -scale : scale,scale);
    image.setPosition(flipped ? x + section.width*scale : x,y);
    window.draw(image);
}
}
LaboratoryVisuals::LaboratoryVisuals(const std::filesystem::path& root) {
    load(plate_,root/"backgrounds/laboratory_plate.png");
    load(far_,root/"backgrounds/laboratory_far.png");
    load(middle_,root/"backgrounds/laboratory_middle.png");
    load(near_,root/"backgrounds/laboratory_near.png");
    load(tiles_,root/"tilesets/laboratory_steel.png");
    load(player_,root/"sprites/player/rescue_unit.png");
    load(rescue_,root/"sprites/rescue/survivor.png");
    load(enemy_,root/"sprites/enemies/sentry.png");
    load(objects_,root/"sprites/objects/mission_objects.png");
    load(glow_,root/"effects/emergency_glow.png");
    if (!font_.loadFromFile((root/"fonts/LiberationSans-Regular.ttf").string()))
        throw std::runtime_error("Missing laboratory UI font");
}
void LaboratoryVisuals::background(sf::RenderWindow& window, float camera) const {
    window.setView(window.getDefaultView());
    window.clear(sf::Color(13,19,25));
    sf::Sprite plate(plate_);
    plate.setScale(0.85f,0.85f);
    plate.setPosition(-camera*0.24f,-39.0f);
    window.draw(plate);
    for (const auto& layer : {std::pair<const sf::Texture*,float>{&far_,0.13f},
                              {&middle_,0.31f},{&near_,0.62f}}) {
        sf::Sprite image(*layer.first);
        image.setPosition(-camera*layer.second,0.0f);
        window.draw(image);
    }
    // Dark lower vignette keeps collision surfaces and HUD legible.
    rect(window,{0,610,1280,110},sf::Color(7,12,17,75));
}
void LaboratoryVisuals::tile(sf::RenderWindow& window, int column, int row) const {
    const int variation = (column*13+row*7) % 8;
    sprite(window,tiles_,{variation*32,0,32,32},column*32.0f,row*32.0f,1.0f);
}
void LaboratoryVisuals::player(sf::RenderWindow& window, const Player& player,
                               AnimationFrame frame, bool faceLeft) const {
    int pose = 0;
    switch (frame) {
    case AnimationFrame::RunA: pose=1; break;
    case AnimationFrame::RunB: pose=2; break;
    case AnimationFrame::Jump: pose=3; break;
    case AnimationFrame::Fall: pose=4; break;
    case AnimationFrame::Damage: pose=8; break;
    default: break;
    }
    sprite(window,player_,{pose*96,0,96,128},player.x()-7.0f,player.y()-6.0f,0.70f,faceLeft);
}
void LaboratoryVisuals::object(sf::RenderWindow& window, int kind, float x, float y, bool open) const {
    if (kind==0) sprite(window,rescue_,{0,0,96,128},x-12,y-34,0.52f);
    if (kind==1) sprite(window,enemy_,{0,0,96,128},x-12,y-34,0.52f);
    if (kind==2) sprite(window,objects_,{0,0,80,128},x-5,y-15,0.48f);
    if (kind==3) sprite(window,objects_,{80,0,80,128},x-4,y-16,0.47f);
    if (kind==4) sprite(window,objects_,{open ? 240 : 160,0,80,128},x-12,y-35,0.70f);
}
void LaboratoryVisuals::ambience(sf::RenderWindow& window, const World& world, float seconds) const {
    // Bounded decorative sparks; their positions never enter simulation.
    sf::CircleShape spark(2.0f,6);
    for (std::size_t i=0; i<world.map().energy().size(); ++i) {
        if (!world.pickupActive(i)) continue;
        const Point& p=world.map().energy()[i];
        for (int n=0;n<3;++n) {
            const float phase=seconds*1.8f+static_cast<float>(i*3+n)*2.1f;
            spark.setPosition(p.x+12+std::sin(phase)*13,p.y-7-std::fmod(seconds*17+n*11.0f,27.0f));
            spark.setFillColor(sf::Color(245,198,127,190));
            window.draw(spark);
        }
    }
    const auto exit=world.map().exit();
    if (exit) {
        sf::Sprite light(glow_);
        light.setOrigin(64,64);
        light.setScale(0.8f,1.3f);
        light.setPosition(exit->x+16,exit->y+22);
        light.setColor(world.rescued()==world.map().rescues().size() ?
                       sf::Color(75,195,163,120) : sf::Color(225,62,66,120));
        window.draw(light,sf::BlendAdd);
    }
}
void LaboratoryVisuals::exitLabel(sf::RenderWindow& window, float x, float y, bool open) const {
    label(window,open ? "EVAC READY" : "SEALED",x-26,y-63,14,
          open ? sf::Color(135,231,186) : sf::Color(241,151,143),true);
}
void LaboratoryVisuals::label(sf::RenderWindow& window, const std::string& value,
                              float x,float y,unsigned size,sf::Color color,bool bold) const {
    sf::Text text(value,font_,size);
    text.setPosition(x,y);text.setFillColor(color);
    if (bold) text.setStyle(sf::Text::Bold);
    window.draw(text);
}
void LaboratoryVisuals::hud(sf::RenderWindow& window, const MissionSession& session) const {
    window.setView(window.getDefaultView());
    rect(window,{0,0,1280,100},sf::Color(11,19,25,225));
    rect(window,{0,98,1280,2},sf::Color(147,58,63,220));
    label(window,"ROBORESCUE  /  LABORATORY",28,10,22,sf::Color(223,228,222),true);
    label(window,"SECTOR 01   -   RECOVER SURVIVOR",30,48,16,sf::Color(152,169,171));
    const World& world=session.world();
    label(window,"HULL",575,14,16,sf::Color(175,185,184));
    for (int i=0;i<3;++i) rect(window,{570.0f+i*29.0f,50,22,24},i<world.health() ?
                                sf::Color(190,72,77) : sf::Color(52,60,66));
    label(window,"ENERGY",704,14,16,sf::Color(175,185,184));
    rect(window,{704,52,168,16},sf::Color(50,59,62));
    rect(window,{704,52,168.0f*world.energy()/100.0f,16},sf::Color(169,157,107));
    label(window,std::to_string(world.energy())+" / 100",704,72,13,sf::Color(226,224,204));
    label(window,"RESCUE",916,14,16,sf::Color(175,185,184));
    label(window,std::to_string(world.rescued())+" / 1",916,47,25,sf::Color(226,231,218),true);
    label(window,world.rescued()==1 ? "EVACUATE  >" : "FIND THE SURVIVOR",1070,49,16,
          world.rescued()==1 ? sf::Color(117,205,166) : sf::Color(224,165,152));
}
void LaboratoryVisuals::screen(sf::RenderWindow& window, const MissionSession& session) const {
    window.setView(window.getDefaultView());
    const MissionState state=session.state();
    if (state==MissionState::Playing) return;
    rect(window,{0,0,1280,720},sf::Color(6,12,18,145));
    rect(window,{245,180,790,375},sf::Color(16,25,31,236));
    rect(window,{245,180,790,5},sf::Color(178,64,71));
    if (state==MissionState::Menu) {
        label(window,"ROBORESCUE",300,215,60,sf::Color(228,232,225),true);
        label(window,"LABORATORY RESPONSE  /  EMERGENCY PROTOCOL",303,297,21,sf::Color(173,183,180));
        label(window,"ENTER  -  DEPLOY",303,380,28,sf::Color(233,185,178));
        label(window,"I  -  CONTROLS       Q  -  EXIT",303,440,19,sf::Color(178,194,190));
    } else if (state==MissionState::Instructions) {
        label(window,"MISSION BRIEFING",300,215,44,sf::Color(228,232,225),true);
        label(window,"A / D  MOVE      SPACE  JUMP      P  PAUSE",303,315,20,sf::Color(191,207,203));
        label(window,"RESCUE ALL UNITS. REACH THE EXIT.",303,360,20,sf::Color(191,207,203));
        label(window,"ENTER  -  DEPLOY      BACKSPACE  -  MENU",303,435,19,sf::Color(233,185,178));
    } else {
        const std::string headline=state==MissionState::Paused ? "MISSION PAUSED" :
                state==MissionState::Failed ? "SIGNAL LOST" : "SECTOR SECURED";
        label(window,headline,300,224,45,sf::Color(228,232,225),true);
        label(window,state==MissionState::Paused ? "P  RESUME      R  RESTART      M  MENU" :
              state==MissionState::Failed ? "R  RESTART      M  MENU" :
              "ENTER  -  NEXT SECTOR      R  RESTART",303,390,21,sf::Color(231,180,171));
    }
}
}
