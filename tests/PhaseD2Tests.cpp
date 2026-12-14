#include "roborescue/MissionSession.hpp"
#include <cmath>
#include <iostream>
using namespace roborescue;
namespace {
constexpr float dt=config::fixedStepSeconds;
void require(bool ok,const char* reason) {
    if (!ok) throw std::runtime_error(reason);
}
void run(World& w,InputState& in,int ticks) {
    for (int i=0;i<ticks;++i) w.step(in,dt);
}
void test(std::string name,const TileMap& map) {
    InputState in;
    World w(map,true);
    if (name=="barrier") {
        Machinery m(map);
        for (int i=0;i<240;++i) {
            require(m.phase()==(i<120?Phase::Inactive:i<165?Phase::Warning:i<225?Phase::Active:Phase::Cooling),"phase");
            require(m.dangerous(*m.barrier)==(i>=165 && i<225),"only active damages");
            m.advance(dt);
        }
        require(m.phase()==Phase::Inactive,"wrap");
        World b(TileMap::fromText("........\n........\nP..B....\n########\n"));
        in.set(MoveKey::D,true);run(b,in,20);in.reset();run(b,in,144);
        require(b.health()==3,"safe warning");run(b,in,60);
        require(b.health()==2,"one hit per active window");return;
    }
    if (name=="rail") {
        Machinery m(map);
        int turns=0;
        for(int i=0;i<500;++i) {
            const auto before=m.obstacle->speed;
            m.advance(dt);
            const auto& rail=*m.obstacle;
            turns+=rail.speed*before<0;
            require(rail.box.x>=rail.left && rail.box.x<=rail.right && m.dangerous(rail.box),"rail sweep");
        }
        require(turns>=5,"reversals");return;
    }
    if (name=="seed") {
        bool varied=false;
        for(unsigned seed=0;seed<64;++seed) {
            Machinery a(map,seed),b(map,seed);
            const float v=a.obstacle->speed;
            varied |= v!=w.machines().obstacle->speed;
            require(v==b.obstacle->speed && v>=36 && v<=48,"bounded deterministic speed");
        }
        require(varied,"speed variation");return;
    }
    if (name=="invalid_path") {
        try {World bad(TileMap::fromText("........\n........\nP...O#..\n########\n"));}
        catch(const std::runtime_error&) {return;}
        throw std::runtime_error("sweep inside wall");
    }
    if (name=="repair") {
        World b(TileMap::fromText("........\n........\nP.!..H..\n########\n"));
        in.set(MoveKey::D,true);run(b,in,10);require(b.health()==2,"hit");
        run(b,in,30);require(b.health()==3 && !b.repairActive(0),"repair");
        b.restart(in);require(b.repairActive(0),"repair reset");return;
    }
    if (name=="carry" || name=="reset_routes") {
        MissionSession s(std::vector<LevelDefinition>{{"LAB",map,2,true}});s.start(in);
        in.set(MoveKey::D,true);
        for(int f=0;f<117;++f) {
            in.setJump(f==26 || f==84);s.step(in,dt);
        }
        const auto& a=s.world();
        require(a.player().grounded() && a.player().y()+72==896,"land on shuttle");
        in.reset();
        const float x=a.player().x(),deck=a.machines().platform->box.x;
        s.pause(in);s.step(in,dt);
        require(a.machines().cycle==117,"pause machinery");s.resume(in);
        for(int i=0;i<180;++i) {
            s.step(in,dt);
            require(!map.intersectsSolid(a.player().bounds()) &&
                    std::abs(a.player().x()-x-(a.machines().platform->box.x-deck))<0.01f,"carrying");
        }
        if(name=="reset_routes") {
            s.restart(in);
            require(a.machines().cycle==0 && a.machines().platform->box.x==map.platform()->x &&
                    a.machines().obstacle->box.x==map.obstacle()->x,"machine reset");
        }
        return;
    }
    throw std::runtime_error("unknown case");
}
}
int main(int argc,char** argv) {
    try {
        require(argc==3,"case and map required");
        test(argv[1],TileMap::fromFile(argv[2]));
        return 0;
    } catch(const std::exception& e) { std::cerr<<e.what()<<'\n';return 1; }
}
