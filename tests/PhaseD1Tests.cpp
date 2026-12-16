#include "roborescue/EnemyPerception.hpp"
#include "roborescue/Interaction.hpp"
#include "roborescue/MissionSession.hpp"
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace roborescue;
namespace {
void check(bool condition,const char* message) { if(!condition) throw std::runtime_error(message); }
void run(MissionSession& mission,InputState& input,int frames) {
    for(int i=0;i<frames;++i)mission.step(input,config::fixedStepSeconds);
}
void test(const std::string& name,const char* mapPath) {
    if(name=="state_machine") {
        Survivor s;check(s.state()==SurvivorState::Captive,"captive");
        check(s.begin()&&!s.begin(),"one start");
        for(int i=0;i<30;++i)s.step(config::fixedStepSeconds);
        check(s.state()==SurvivorState::Recovering,"locks release");
        for(int i=0;i<30;++i)s.step(config::fixedStepSeconds);
        check(s.state()==SurvivorState::Rescued&&!s.begin(),"evacuates once");
        s.reset();check(s.state()==SurvivorState::Captive,"restart");return;
    }
    if(name=="blocked_contact") {
        const TileMap map=TileMap::fromText("........\n........\nP..#R...\n########\n");
        World w(map,true);InputState in;in.set(MoveKey::D,true);
        for(int i=0;i<90;++i)w.step(in,config::fixedStepSeconds);
        check(!w.rescued() && w.player().x()==40,"wall blocks contact");return;
    }
    if(name=="hound_sight") {
        const TileMap map=TileMap::fromText("........\n........\nP..#....\n########\n");
        check(!houndCanSee(map,{80,80},1,{144,80}),"hound cannot see through wall");
        check(!houndCanSee(map,{80,40},1,{65,40}),"hound forward field");
        check(!houndCanSee(map,{80,40},1,{280,40}),"hound limited range");
        check(houndCanSee(map,{8,40},1,{85,40}),"clear forward target");return;
    }
    if(name=="hound_fsm" || name=="hound_platform" || name=="hound_reset") {
        const TileMap map=TileMap::fromText(
            "....................\n....................\n....M.P.............\n####################\n");
        World world(map,true);InputState input;
        world.step(input,config::fixedStepSeconds);
        check(world.enemies()[0].state==HoundState::Suspicious,"suspicious warning");
        for(int i=0;i<25;++i)world.step(input,config::fixedStepSeconds);
        check(world.enemies()[0].state==HoundState::Pursue,"pursuit after warning");
        input.set(MoveKey::D,true);
        for(int i=0;i<120;++i)world.step(input,config::fixedStepSeconds);
        input.set(MoveKey::D,false);
        if(name=="hound_platform") {
            const auto enemy=world.enemies()[0];
            check(enemy.x>=0 && enemy.x+24<=map.pixelWidth(),"hound stays supported");return;
        }
        if(name=="hound_reset") {
            world.restart(input);
            check(world.enemies()[0].state==HoundState::Patrol &&
                  world.enemies()[0].x==4*32,"hound restart");return;
        }
        for(int i=0;i<160;++i)world.step(input,config::fixedStepSeconds);
        check(world.enemies()[0].state==HoundState::Patrol ||
              world.enemies()[0].state==HoundState::Return,"lost target return");return;
    }
    MissionSession mission(std::vector<LevelDefinition>{{"LAB",TileMap::fromFile(mapPath),2,true}});
    InputState input;
    mission.start(input);
    if(name=="outside_range") {
        run(mission,input,180);
        check(!mission.world().rescued(),"no remote rescue");return;
    }
    input.set(MoveKey::D,true);
    const auto& w=mission.world();
    const float jumps[]={142,315,555,903,1188,1326,1793,2038,2190,2380,2700};
    int j=0;
    for(int i=0;i<700 && !w.rescued();++i) {
        const bool jump=j<11 && w.player().grounded() && w.player().x()>=jumps[j];
        if(jump)++j;
        input.setJump(jump);
        run(mission,input,1);
    }
    check(w.rescued()==1 && !w.rescueActive(1) && w.rescueActive(0) && !w.complete(),"middle contact");
    if(name=="contact_rescue") {
        check(w.survivorElapsed(1)==0 && w.survivorState(1)==SurvivorState::BeingRescued,"atomic");return;
    }
    if(name=="keep_moving") {
        const float x=w.player().x();run(mission,input,65);
        check(w.player().x()>x+150 && w.survivorState(1)==SurvivorState::Rescued,"free movement");return;
    }
    input.set(MoveKey::D,false);
    if(name=="duplicate_count") {
        run(mission,input,180);check(w.rescued()==1,"contact cannot repeat");return;
    }
    if(name=="restart_captive") {
        mission.restart(input);check(w.rescued()==0 && w.rescueActive(1) && w.rescueActive(0),"reset");return;
    }
    if(name=="pause_timer" || name=="rescue_sequence") {
        run(mission,input,30);
        check(w.survivorState(1)==SurvivorState::Recovering,"recovery");
        if(name=="pause_timer") {
            const float t=w.survivorElapsed(1);
            mission.pause(input);run(mission,input,90);
            check(w.survivorElapsed(1)==t,"paused");mission.resume(input);
        }
        run(mission,input,30);
        check(w.survivorState(1)==SurvivorState::Rescued && !w.rescueActive(1),"removed");return;
    }
    throw std::runtime_error("unknown case");
}
}
int main(int argc,char** argv) {
    try {check(argc==3,"case and map required");test(argv[1],argv[2]);
         std::cout<<"PASS "<<argv[1]<<'\n';return 0;}
    catch(const std::exception& error) {std::cerr<<"FAIL "<<error.what()<<'\n';return 1;}
}
