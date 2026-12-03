#include "roborescue/MissionSession.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace roborescue;
namespace {
constexpr float dt = config::fixedStepSeconds;
std::string smallMap(bool exit = true, bool rescue = true, bool enemy = true) {
    std::vector<std::string> rows(10, std::string(20, '.'));
    rows[7][2] = 'P';
    if (exit) rows[7][5] = 'X';
    if (rescue) rows[7][12] = 'R';
    if (enemy) rows[7][16] = 'M';
    rows[8] = rows[9] = std::string(20, '#');
    std::string text;
    for (const auto& row : rows) text += row + '\n';
    return text;
}
bool near(float a, float b) { return std::fabs(a-b) < 0.03f; }
void advance(MissionSession& session, InputState& input, int steps) {
    for (int n=0; n<steps; ++n) session.step(input, dt);
}
bool route(MissionSession& session, InputState& input, bool& penetrated, bool& sawRescue) {
    const std::vector<float> jumps{120,200,355,500,700,850,1080,1170};
    std::size_t next=0;
    session.start(input);
    input.set(MoveKey::D,true);
    for (int frame=0; frame<900; ++frame) {
        const World& w=session.world();
        const bool jump=next<jumps.size() && w.player().grounded() && w.player().x()>=jumps[next];
        input.setJump(jump);
        if (jump) ++next;
        session.step(input,dt);
        penetrated |= w.map().intersectsSolid(w.player().bounds());
        sawRescue |= w.rescued()==1;
        if (session.state()!=MissionState::Playing) break;
    }
    return session.state()==MissionState::Complete;
}
bool check(const std::string& name, const std::string& path) {
    InputState input;
    if (name=="mission_map" || name=="rescue_once" || name=="complete_route" ||
        name=="complete_once" ||
        name=="route_pickups") {
        auto map=TileMap::fromFile(path);
        if (name=="mission_map") return map.width()==48 && map.height()==23 && map.rescues().size()==1 &&
            map.enemies().size()==1 && map.energy().size()==3 && map.exit().has_value() &&
            !map.intersectsSolid({map.spawn().x,map.spawn().y,config::playerWidth,config::playerHeight});
        MissionSession session(std::move(map)); bool penetration=false,rescued=false;
        if (!route(session,input,penetration,rescued) || penetration || !rescued) return false;
        if (name=="rescue_once") return session.world().rescued()==1 &&
            !session.world().rescueActive(0) && session.world().energy()==100;
        if (name=="route_pickups") {
            for (std::size_t i=0;i<session.world().map().energy().size();++i)
                if (session.world().pickupActive(i)) return false;
            return session.world().energy()==100;
        }
        if (name=="complete_once") {
            const float x=session.world().player().x();
            advance(session,input,200);
            if (session.state()!=MissionState::Complete || !near(x,session.world().player().x()) ||
                session.world().rescued()!=1) return false;
            session.start(input);
            return session.state()==MissionState::Playing && session.world().rescued()==0 &&
                session.world().rescueActive(0);
        }
        return session.world().complete() && session.world().health()>0 &&
            session.world().player().x()>1300;
    }
    if (name=="mission_start" || name=="instructions" || name=="locked_exit" ||
        name=="patrol_bounds" || name=="enemy_damage" || name=="enemy_invulnerability" ||
        name=="pause_freezes" ||
        name=="restart_state" || name=="menu_reset" || name=="gameover") {
        std::string text=smallMap();
        if (name=="enemy_damage" || name=="enemy_invulnerability" || name=="gameover") {
            text[7*21+16]='.';
            text[7*21+4]=name=="gameover" ? '!' : 'M';
            if (name=="gameover") text[7*21+15]='M';
        }
        MissionSession session(TileMap::fromText(text));
        if (name=="instructions") {
            session.showInstructions();
            if (session.state()!=MissionState::Instructions) return false;
            session.returnToMenu(input);
            return session.state()==MissionState::Menu;
        }
        session.start(input);
        if (name=="mission_start") return session.state()==MissionState::Playing &&
            session.world().rescued()==0 && session.world().health()==config::initialHealth;
        if (name=="locked_exit") {
            input.set(MoveKey::D,true); advance(session,input,35);
            return session.world().rescued()==0 && !session.world().complete() &&
                session.state()==MissionState::Playing && session.world().player().x()>5*32;
        }
        if (name=="patrol_bounds") {
            for (int n=0;n<300;++n) {
                session.step(input,dt);
                float x=session.world().enemies()[0].x;
                if (x<0 || x>20*32-24 || session.world().map().intersectsSolid(
                    {x,session.world().enemies()[0].y,24,28})) return false;
            }
            return true;
        }
        if (name=="enemy_damage" || name=="enemy_invulnerability") {
            input.set(MoveKey::D,true);advance(session,input,30);
            if (name=="enemy_invulnerability") {
                const int health=session.world().health();
                advance(session,input,10);
                return health==2 && session.world().health()==health;
            }
            return session.world().health()<config::initialHealth;
        }
        if (name=="gameover") {
            input.set(MoveKey::D,true);advance(session,input,10);input.set(MoveKey::D,false);
            advance(session,input,150);
            return session.state()==MissionState::Failed && session.world().health()==0;
        }
        if (name=="pause_freezes") {
            input.set(MoveKey::D,true);advance(session,input,3);
            session.pause(input);
            const float x=session.world().player().x(), enemy=session.world().enemies()[0].x;
            advance(session,input,240);
            if (!near(x,session.world().player().x()) || !near(enemy,session.world().enemies()[0].x)) return false;
            session.resume(input);input.set(MoveKey::D,true);advance(session,input,3);
            return session.world().player().x()>x;
        }
        input.set(MoveKey::D,true);advance(session,input,12);
        if (name=="restart_state") {
            session.restart(input);
            return near(session.world().player().x(),2*32.0f) && session.world().health()==3 &&
                session.world().rescued()==0 && input.horizontalAxis()==0 &&
                session.state()==MissionState::Playing;
        }
        session.returnToMenu(input);
        return session.state()==MissionState::Menu && near(session.world().player().x(),2*32.0f) &&
            session.world().rescued()==0 && input.horizontalAxis()==0;
    }
    if (name=="missing_resources") {
        try { (void)MissionSession(TileMap::fromText(smallMap(false)));return false; }
        catch (const std::runtime_error&) { return true; }
    }
    return false;
}
}
int main(int argc,char** argv) {
    try {
        if (argc!=3 || !check(argv[1],argv[2])) { std::cerr<<"FAIL "<<(argc>1?argv[1]:"no case")<<'\n';return 1; }
        std::cout<<"PASS "<<argv[1]<<'\n';return 0;
    } catch (const std::exception& e) {std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
