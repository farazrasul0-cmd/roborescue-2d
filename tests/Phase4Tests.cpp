#include "roborescue/Animation.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/VisualDynamics.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "CampaignRoute.hpp"
using namespace roborescue;
namespace {
bool near(float a,float b) { return std::fabs(a-b)<0.04f; }
MissionSession session(const char* const* paths) {
    std::vector<LevelDefinition> levels;
    levels.push_back({"LABORATORY",TileMap::fromFile(paths[0]),2,true});
    levels.push_back({"FACTORY",TileMap::fromFile(paths[1]),3,true,Sector::Factory});
    levels.push_back({"CONTROL CENTER",TileMap::fromFile(paths[2]),4,true,Sector::Control});
    return MissionSession(std::move(levels));
}
const std::vector<float>& jumps(std::size_t level) {
    static const std::vector<float> routes[] = {
        {142,315,555,903,1188,1326,1793,2038,2190,2380,2700},
        {}, {}
    };
    return routes[level];
}
struct RouteResult {
    bool reached=false, penetrated=false, unsafeEnemy=false;
    bool ground=false, middle=false, upper=false;
    bool framed=true;
};
RouteResult traverse(MissionSession& mission,InputState& input) {
    RouteResult result;
    input.set(MoveKey::D,true);
    const auto& points=jumps(mission.levelIndex());
    std::size_t next=0;
    constexpr float viewWidth=config::windowWidth/config::laboratoryCameraZoom;
    constexpr float viewHeight=config::windowHeight/config::laboratoryCameraZoom;
    CameraController horizontal,vertical;
    vertical.reset(std::clamp(mission.world().player().y()+36.0f-viewHeight*0.55f,
                   0.0f,std::max(0.0f,mission.world().map().pixelHeight()-viewHeight)));
    for (int frame=0;frame<5200;++frame) {
        const World& world=mission.world();
        const bool jump=mission.levelIndex()==0 && next<points.size() && world.player().grounded() &&
                        world.player().x()>=points[next];
        if (!mission.levelIndex()) input.setJump(jump);
        if (jump) ++next;
        if (mission.levelIndex()>0) routeInput(world,input,false);
        mission.step(input,config::fixedStepSeconds);
        {
            const Player& player=world.player();
            horizontal.step(player.x()+28+75-viewWidth/2,
                            world.map().pixelWidth()-viewWidth,config::fixedStepSeconds);
            vertical.followHeight(player.y()+36-viewHeight*0.55f,
                          world.map().pixelHeight()-viewHeight,config::fixedStepSeconds,player.grounded());
            result.framed &= player.x()>=horizontal.position()-0.01f &&
                player.x()+config::playerWidth<=horizontal.position()+viewWidth+0.01f &&
                player.y()>=vertical.position()-0.01f &&
                player.y()+config::playerHeight<=vertical.position()+viewHeight+0.01f;
        }
        result.penetrated |= world.map().intersectsSolid(world.player().bounds());
        if (world.player().grounded()) {
            const float feet=world.player().y()+config::playerHeight;
            result.ground |= near(feet,960.0f);
            result.middle |= near(feet,832.0f);
            result.upper |= near(feet,704.0f);
        }
        for (const auto enemy:world.enemies())
            result.unsafeEnemy |= world.map().intersectsSolid(enemy.body);
        if (mission.state()!=MissionState::Playing) break;
    }
    result.reached=mission.state()==MissionState::Complete || mission.state()==MissionState::Victory;
    return result;
}
bool allCollected(const World& world) {
    for (std::size_t i=0;i<world.map().energy().size();++i)
        if (world.pickupActive(i)) return false;
    return true;
}
bool test(const std::string& name,const char* const* paths) {
    if (name.rfind("animation_",0)==0) {
        Animation a;
        if (name=="animation_idle") return a.frame()==AnimationFrame::Idle;
        if (name=="animation_run") {
            a.update(0.02f,true,0,true,false);
            if (a.frame()!=AnimationFrame::RunA) return false;
            a.update(0.12f,true,0,true,false);
            return a.frame()==AnimationFrame::RunB;
        }
        if (name=="animation_air") {
            a.update(0.02f,false,-100,true,false);
            if (a.frame()!=AnimationFrame::Jump) return false;
            a.update(0.02f,false,90,true,false);
            return a.frame()==AnimationFrame::Fall;
        }
        if (name=="animation_damage") {
            a.update(0.02f,true,0,false,true);
            return a.frame()==AnimationFrame::Damage;
        }
        a.update(0.2f,true,0,true,false);a.reset();
        return a.frame()==AnimationFrame::Idle;
    }
    auto mission=session(paths);
    InputState input;
    if (name=="level_maps") {
        return mission.levelCount()==3 && mission.levelIndex()==0 &&
            mission.world().map().rescues().size()==2 &&
            TileMap::fromFile(paths[1]).rescues().size()==3 &&
            TileMap::fromFile(paths[2]).rescues().size()==4 &&
            TileMap::fromFile(paths[2]).exit().has_value();
    }
    if (name=="invalid_counts") {
        try {
            std::vector<LevelDefinition> invalid{{"BAD",TileMap::fromFile(paths[1]),2}};
            (void)MissionSession(std::move(invalid));return false;
        } catch (const std::runtime_error&) {return true;}
    }
    if (name=="missing_map") {
        try {(void)TileMap::fromFile("nonexistent_level_9483.txt");return false;}
        catch (const std::runtime_error&) {return true;}
    }
    if (name=="no_skip") {
        mission.start(input);mission.advance(input);mission.advance(input);
        return mission.levelIndex()==0 && mission.state()==MissionState::Playing;
    }
    if (name=="multifloor_geometry") {
        const TileMap& map=mission.world().map();
        if (map.width()!=104 || map.height()!=32 || map.energy().size()!=5 ||
            map.rescues().size()!=2 || !map.exit()) return false;
        for (int col=40;col<58;++col) if (!map.solid(col,26)) return false;
        for (int col=67;col<91;++col) if (!map.solid(col,22)) return false;
        if (map.rescues()[0].y!=21*32 || map.exit()->y!=25*32) return false;
        const int floors[]{21,23,25,27};
        for (int row:floors) {
            bool found=false;
            for (const Point& item:map.energy()) found |= item.y==row*32;
            if (!found) return false;
        }
        return true;
    }
    if (name=="multifloor_route") {
        mission.start(input);
        const auto result=traverse(mission,input);
        return result.reached && result.ground && result.middle && result.upper && result.framed &&
            !result.penetrated && !result.unsafeEnemy && allCollected(mission.world()) &&
            mission.world().rescued()==2 && mission.world().health()>0;
    }
    if (name=="multifloor_jump_budget") {
        mission.start(input);
        for (int i=0;i<3;++i)mission.step(input,config::fixedStepSeconds);
        const float startFeet=mission.world().player().y()+config::playerHeight;
        input.setJump(true);
        float highest=startFeet;
        for (int i=0;i<50;++i) {
            mission.step(input,config::fixedStepSeconds);
            highest=std::min(highest,mission.world().player().y()+config::playerHeight);
        }
        const float rise=startFeet-highest;
        return rise>=64.0f && rise<96.0f;
    }
    if (name=="repeat_campaign") {
        mission.start(input);
        for(int run=0;run<20;++run) {
            for(int sector=0;sector<3;++sector) {
                const auto route=traverse(mission,input);
                if(!route.reached || route.penetrated || !allCollected(mission.world())) return false;
                if(sector<2) mission.start(input);
            }
            if(mission.state()!=MissionState::Victory || mission.totals().score()!=8675) return false;
            mission.start(input);
            if(mission.totals().score() || mission.levelIndex()!=0) return false;
        }
        return true;
    }
    if (name=="level1_route" || name=="level2_route" || name=="level3_route" ||
        name=="all_pickups" || name=="all_rescues" || name=="no_penetration" ||
        name=="enemy_support" || name=="transitions" || name=="health_policy" ||
        name=="finish_once" || name=="victory_replay" || name=="restart_level" ||
        name=="menu_reset" || name=="pause_level") {
        mission.start(input);
        for (std::size_t level=0;level<3;++level) {
            if ((name=="restart_level" || name=="menu_reset" || name=="pause_level") && level==1) {
                const auto first=mission.world().enemies();
                input.set(MoveKey::D,true);
                for (int n=0;n<10;++n)mission.step(input,config::fixedStepSeconds);
                if (name=="pause_level") {
                    mission.pause(input);
                    const float x=mission.world().player().x(),enemy=mission.world().enemies()[0].x;
                    for (int n=0;n<300;++n)mission.step(input,config::fixedStepSeconds);
                    return mission.state()==MissionState::Paused && near(x,mission.world().player().x()) &&
                        near(enemy,mission.world().enemies()[0].x);
                }
                if (name=="restart_level") {
                    mission.restart(input);
                    return mission.levelIndex()==1 && mission.world().health()==3 &&
                        mission.world().energy()==50 && mission.world().rescued()==0 &&
                        near(mission.world().enemies()[0].x,first[0].x) && input.horizontalAxis()==0;
                }
                mission.returnToMenu(input);
                return mission.levelIndex()==0 && mission.state()==MissionState::Menu &&
                    mission.world().rescued()==0 && mission.world().energy()==50;
            }
            const auto result=traverse(mission,input);
            if (mission.totals().levels!=level+1 || mission.totals().rescues!=
                (level==0 ? 2u : level==1 ? 5u : 9u)) return false;
            if (!result.framed || !result.reached || result.penetrated || result.unsafeEnemy ||
                mission.world().rescued()!=mission.world().map().rescues().size() || !allCollected(mission.world()) ||
                mission.world().health()<=0) return false;
            if (name=="level1_route" && level==0) return mission.state()==MissionState::Complete;
            if (name=="level2_route" && level==1) return mission.state()==MissionState::Complete;
            if (name=="level3_route" && level==2) return mission.state()==MissionState::Victory;
            if (name=="finish_once" && level==0) {
                mission.advance(input);mission.advance(input);
                return mission.levelIndex()==1 && mission.state()==MissionState::Playing;
            }
            if (level<2) {
                mission.advance(input);
                if (mission.levelIndex()!=level+1 || mission.state()!=MissionState::Playing ||
                    mission.world().health()!=3 || mission.world().energy()!=50 ||
                    mission.world().rescued()!=0) return false;
            }
        }
        if (mission.totals().score()!=8675 || mission.totals().repairs!=5 ||
            mission.totals().cells!=21 || mission.totals().damage!=0) return false;
        if (name=="victory_replay") {
            mission.start(input);
            return mission.levelIndex()==0 && mission.state()==MissionState::Playing &&
                mission.world().rescued()==0 && mission.totals().score()==0;
        }
        return mission.state()==MissionState::Victory && mission.levelIndex()==2;
    }
    return false;
}
}
int main(int argc,char**argv) {
    try {
        const char* paths[3] = {argc>2?argv[2]:"", argc>3?argv[3]:"", argc>4?argv[4]:""};
        if (argc!=5 || !test(argv[1],paths)) {
            std::cerr<<"FAIL "<<(argc>1?argv[1]:"no case")<<'\n';return 1;
        }
        std::cout<<"PASS "<<argv[1]<<'\n';return 0;
    } catch(const std::exception& e) {std::cerr<<"FAIL "<<e.what()<<'\n';return 1;}
}
