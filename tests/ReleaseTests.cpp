#include "CampaignRoute.hpp"
#include "roborescue/FrameStats.hpp"
#include "roborescue/MissionSession.hpp"
#include "roborescue/VisualDynamics.hpp"
#include <iostream>
#include <sstream>

using namespace roborescue;
namespace {
constexpr float dt=config::fixedStepSeconds;
void require(bool condition,const char* message) {
    if(!condition) throw std::runtime_error(message);
}

void boarding(const std::string& root) {
    for (const auto* name:{"level2_factory","level3_control"}) {
        const auto map=TileMap::fromFile(root+"/"+name+".txt");
        for (int delay=0;delay<240;++delay) {
            InputState in;
            World world(map,true,0);
            int waits[2]={delay,delay};
            for(int i=0;i<7500 && !world.complete() && !world.failed();++i) {
                bool waiting=false;
                for(const auto& lift:world.machines().lifts) {
                    const int side=lift.box.x+96>=map.pixelWidth() ? 1 : 0;
                    if(lift.bottom-lift.top==160 && world.player().y()+72==lift.bottom+32 &&
                       (side ? world.player().x()>=lift.box.x+36 : world.player().x()==lift.box.x) && waits[side]>0) {
                        --waits[side];
                        waiting=true;
                    }
                }
                routeInput(world,in,false,waiting);
                world.step(in,dt);
                require(!world.map().intersectsSolid(world.player().bounds()),"deck penetration");
            }
            require(!waits[0] && !waits[1],"both boarding delays exercised");
            require(world.complete() && !world.stats().damage &&
                    world.stats().score()==(map.core()?3500u:2900u),"delayed evacuation");
        }
    }
}

void test(const std::string& name,const std::string& root) {
    InputState in;
    if(name=="boarding") { boarding(root); return; }
    if(name=="metrics") {
        FrameStats stats;
        stats.add({500});
        for(int i=1;i<=240;++i) stats.add({static_cast<float>(i)});
        require(stats.peak()==500 && stats.tails()[0]==228 && stats.tails()[1]==238,"nearest rank");
        require(std::abs(stats.averageFps()-1000.0/120.5)<0.001,"rolling mean");
        std::ostringstream csv;
        stats.write(csv);
        const auto text=csv.str();
        require(std::count(text.begin(),text.end(),'\n')==241 && text.find("\n1,")!=std::string::npos &&
                text.find("\n500,")==std::string::npos,"bounded export");
        stats.clear();
        require(!stats.size() && !stats.last().ms && !stats.peak(),"clear");
    } else if(name=="edges") {
        for(int i=0;i<1000;++i) {
            in.setDash(true); in.setPulse(true); in.setTerminal(true); in.setJump(true);
            const bool edge=i==0;
            require(in.consumeDash()==edge && in.consumePulse()==edge &&
                    in.consumeTerminal()==edge && in.consumeJump()==edge,"held action");
        }
        in.loseFocus();
        in.setJump(true); in.setTerminal(true); in.setPulse(true); in.setDash(true);
        in.gainFocus();
        require(!in.consumeDash() && !in.consumeJump() && !in.consumePulse() &&
                !in.consumeTerminal(),"focus reset");
        for(int i=0;i<250;++i) {
            in.setDash(true);in.setDash(false);
            require(in.consumeDash() && !in.consumeDash(),"short press");
        }
    } else if(name=="detection") {
        World world(TileMap::fromText("............\n............\n............\n....A.P.....\n############\n"),true);
        int alerts=0;
        for(int tick=0;tick<55;++tick) {
            world.step(in,dt);
            if(world.detected()) ++alerts;
        }
        require(alerts==1,"single alert on pursuit");
    } else if(name=="pause_warning" || name=="restart_core") {
        MissionSession s(std::vector<LevelDefinition>{{"Control",TileMap::fromFile(root+"/level3_control.txt"),4,true,Sector::Control}});
        s.start(in);
        for(int i=0;i<5200;++i) {
            routeInput(s.world(),in,false);
            s.step(in,dt);
            if(name=="pause_warning" && s.world().scanEvent()==ScanEvent::Lock) {
                const auto ticks=s.totals().ticks;
                s.pause(in);
                for(int j=0;j<500;++j) s.step(in,dt);
                require(ticks==s.totals().ticks,"scanner advanced in pause");
                s.resume(in);
                s.step(in,dt);
                require(s.world().scanEvent()==ScanEvent::None && s.totals().ticks==ticks+1,"resume");
                return;
            }
            if(name=="restart_core" && s.world().coreState()==CoreState::Active) {
                s.restart(in);
                require(!s.world().online() && !s.totals().score() && !s.world().map().unlocked()
                        && s.world().coreState()==CoreState::Dormant,"guardian reset");
                return;
            }
        }
        throw std::runtime_error("transition never reached");
    } else if(name=="load_stress") {
        World w(TileMap::fromFile(root+"/level3_control.txt"),true);
        ParticleSystem effects;
        std::vector<World::EnemyView> views;
        for(unsigned attempt=0;attempt<500;++attempt) {
            w.restart(in);
            for(unsigned tick=0;tick<300;++tick) {
                in.setDash(tick%60==0);
                in.setPulse(tick%120==0);
                w.step(in,dt);
                w.snapshotEnemies(views);
                effects.emit(0,0,32,tick,100,110,120);
                effects.step(dt);
                require(effects.size()<=effects.capacity && views.size()==5 && w.health()==3 &&
                        w.stats().ticks==tick+1 && w.machines().cycle==int((tick+1)%240),"stress invariant");
            }
            require(w.stats().dashes==2 && w.stats().pulses==1 && w.stats().cells==1 && w.energy()==10,"ability costs");
        }
    } else throw std::runtime_error("unknown test");
}
}
int main(int argc,char** argv) {
    try { require(argc==3,"case and map folder"); test(argv[1],argv[2]); return 0; }
    catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
}
