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
MissionSession laboratory(const char* mapPath) {
    return MissionSession(std::vector<LevelDefinition>{{"LAB",TileMap::fromFile(mapPath),1,true}});
}
void approach(MissionSession& mission,InputState& input) {
    mission.start(input);input.set(MoveKey::D,true);
    const float jumps[]{135,420,1025,1270,1500};std::size_t next=0;
    for(int frame=0;frame<900;++frame) {
        const World& world=mission.world();
        if(world.nearbyCaptive()) {input.set(MoveKey::D,false);return;}
        const bool jump=next<5 && world.player().grounded() && world.player().x()>=jumps[next];
        input.setJump(jump);if(jump)++next;
        mission.step(input,config::fixedStepSeconds);
        check(!world.map().intersectsSolid(world.player().bounds()),"route penetration");
        check(mission.state()==MissionState::Playing,"route failed");
    }
    throw std::runtime_error("No legitimate route to captive");
}
void begin(MissionSession& mission,InputState& input) {
    input.setInteract(true);mission.step(input,config::fixedStepSeconds);
    input.setInteract(false);
}
void run(MissionSession& mission,InputState& input,int frames) {
    for(int i=0;i<frames;++i)mission.step(input,config::fixedStepSeconds);
}
void test(const std::string& name,const char* mapPath) {
    if(name=="state_machine") {
        Survivor s;check(s.state()==SurvivorState::Captive,"captive");
        check(s.begin()&&!s.begin(),"one start");
        for(int i=0;i<61;++i)check(!s.step(config::fixedStepSeconds),"no early count");
        check(s.state()==SurvivorState::Recovering,"locks release");
        bool finished=false;for(int i=0;i<50;++i)finished|=s.step(config::fixedStepSeconds);
        check(finished&&s.state()==SurvivorState::Rescued,"recovery completes");
        check(!s.step(10)&&!s.begin(),"no duplicate completion");
        s.reset();check(s.state()==SurvivorState::Captive,"restart");return;
    }
    if(name=="nearest_and_blocked") {
        const TileMap map=TileMap::fromText("........\n........\nP..#R...\n########\n");
        check(!unobstructed(map,{80,80},{144,80}),"wall blocks ray");
        check(!survivorInRange(map,{40,44,56,72},map.rescues()[0]),"no through-wall rescue");
        const TileMap multiple=TileMap::fromText("........\n........\nR.R...P.\n########\n");
        const std::vector<Survivor> candidates(multiple.rescues().size());
        check(nearestCaptive(multiple,{0,24,56,72},candidates)==0,"deterministic first nearest");
        return;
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
    MissionSession mission=laboratory(mapPath);InputState input;
    if(name=="outside_range") {
        mission.start(input);input.setInteract(true);run(mission,input,180);
        check(mission.world().rescued()==0 &&
              mission.world().survivorState(0)==SurvivorState::Captive,"remote E ignored");return;
    }
    approach(mission,input);
    check(mission.world().rescued()==0,"contact must not rescue");
    if(name=="contact_not_rescue") return;
    if(name=="rescue_sequence" || name=="duplicate_count") {
        begin(mission,input);
        check(mission.world().survivorState(0)==SurvivorState::BeingRescued,"release started");
        run(mission,input,65);
        check(mission.world().survivorState(0)==SurvivorState::Recovering &&
              mission.world().rescued()==0,"recovery before count");
        run(mission,input,55);
        check(mission.world().survivorState(0)==SurvivorState::Rescued &&
              mission.world().rescued()==1,"one confirmed rescue");
        if(name=="duplicate_count") {input.setInteract(true);run(mission,input,120);
            check(mission.world().rescued()==1,"repeat E cannot duplicate");}
        return;
    }
    if(name=="interruption") {
        begin(mission,input);run(mission,input,15);
        input.set(MoveKey::A,true);run(mission,input,20);
        check(mission.world().survivorState(0)==SurvivorState::Captive &&
              mission.world().rescued()==0,"move away cancels release");return;
    }
    if(name=="pause_timer") {
        begin(mission,input);const float elapsed=mission.world().survivorElapsed(0);
        mission.pause(input);run(mission,input,180);
        check(mission.world().survivorElapsed(0)==elapsed &&
              mission.world().survivorState(0)==SurvivorState::BeingRescued,"pause freezes");
        mission.resume(input);run(mission,input,120);
        check(mission.world().rescued()==1,"resume completes");return;
    }
    if(name=="restart_captive") {
        begin(mission,input);run(mission,input,80);mission.restart(input);
        check(mission.world().survivorState(0)==SurvivorState::Captive &&
              mission.world().rescued()==0 && !mission.world().nearbyCaptive(),"restart restores");return;
    }
    throw std::runtime_error("unknown case");
}
}
int main(int argc,char** argv) {
    try {check(argc==3,"case and map required");test(argv[1],argv[2]);
         std::cout<<"PASS "<<argv[1]<<'\n';return 0;}
    catch(const std::exception& error) {std::cerr<<"FAIL "<<error.what()<<'\n';return 1;}
}
