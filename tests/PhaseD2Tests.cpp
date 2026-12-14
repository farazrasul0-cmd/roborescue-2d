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
    if (name=="statistics") {
        MissionSession s(std::vector<LevelDefinition>{{"LAB",map,2,true}});
        s.step(in,dt);require(s.totals().ticks==0,"menu");
        s.start(in);in.set(MoveKey::D,true);
        for(int i=0;i<50;++i)s.step(in,dt);
        require(s.totals().damage==1 && s.totals().score()==50,"damage and cell");
        s.pause(in);s.step(in,dt);require(s.totals().ticks==50,"paused time");
        s.restart(in);require(!s.totals().score() && !s.totals().ticks,"restart");return;
    }
    if (name=="no_farming") {
        World b(TileMap::fromText("..........\n..........\nP.ERH...X.\n##########\n"));
        for (int pass=0;pass<4;++pass) {
            in.reset();in.set(pass%2 ? MoveKey::A : MoveKey::D,true);run(b,in,42);
            require(b.stats().score()==575 && b.health()==3,"one payment per object");
        }
        in.reset();in.set(MoveKey::D,true);run(b,in,150);
        require(b.stats().score()==1575 && b.complete(),"single exit payment");return;
    }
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
    if (name=="dash" || name=="cooldown" || name=="insufficient") {
        World b(TileMap::fromText("........\n........\nP.......\n########\n"),true);
        in.setDash(true);run(b,in,9);
        require(b.energy()==30 && std::abs(b.player().x()-67.5f)<0.001f,"9 dash ticks");
        run(b,in,1);require(std::abs(b.player().x()-67.5f)<0.001f,"dash ends");
        if (name=="dash") {
            run(b,in,50);require(b.energy()==30,"held key");return;
        }
        in.setDash(false);in.setDash(true);run(b,in,39);
        require(b.energy()==30,"cooldown rejects press");
        in.setDash(false);in.setDash(true);run(b,in,1);
        require(b.energy()==10,"fresh dash after cooldown");
        if (name=="insufficient") {
            run(b,in,50);in.setDash(false);in.setDash(true);in.setPulse(true);run(b,in,1);
            require(b.energy()==10 && b.abilities().denied && !b.abilities().dashTicks &&
                    !b.abilities().pulseCooldown,"both abilities rejected");
        }
        return;
    }
    if (name=="dash_wall") {
        World b(TileMap::fromText("........\n........\nP.!#....\n########\n"),true);
        in.setDash(true);run(b,in,9);
        require(b.player().x()==40 && b.health()==2,"wall stops dash, no immunity");return;
    }
    if (name=="emp" || name=="emp_wall" || name=="enemy_edges") {
        const auto level=TileMap::fromText(name=="emp_wall" ?
            "................\n................\nP.#M.......M....\n################\n" :
            "................\n................\nP..M.......M....\n#####....#####..\n");
        World b(level,true);
        in.setPulse(true);run(b,in,1);
        if(name=="emp_wall") {
            require(b.enemies()[0].state!=HoundState::Disabled,"blocked pulse");return;
        }
        require(b.enemies()[0].state==HoundState::Disabled &&
                b.enemies()[1].state==HoundState::Patrol && b.energy()==25,"pulse radius");
        in.setPulse(false);in.setPulse(true);
        in.set(MoveKey::D,true);run(b,in,25);in.reset();run(b,in,154);
        require(b.enemies()[0].x==96 && b.health()==3 && b.energy()==25,"safe inactive contact");
        run(b,in,1);require(b.enemies()[0].state!=HoundState::Disabled && b.health()==2,"recovery");
        if(name=="enemy_edges") {
            b.restart(in);
            for(int i=0;i<480;++i) {
                run(b,in,1);
                for(const auto e:b.enemies())
                    require(level.solid(int(e.x)/32,3) && level.solid(int(e.x+23.99f)/32,3),"supported");
            }
        }
        return;
    }
    if (name=="pause_skills") {
        MissionSession s(std::vector<LevelDefinition>{{"LAB",map,2,true}});
        s.start(in);in.setDash(true);in.setPulse(true);s.step(in,dt);
        const auto& b=s.world();
        s.pause(in);s.step(in,dt);
        require(b.abilities().dashTicks==9 && b.abilities().pulseCooldown==300 && b.energy()==5,"paused");
        s.restart(in);s.step(in,dt);
        require(!b.abilities().dashTicks && !b.abilities().pulseCooldown && b.energy()==50,"reset");return;
    }
    if (name=="basic_route" || name=="tactical_route") {
        const bool tactical=name=="tactical_route";
        World b(map,true,tactical?50:0);
        const float jumps[]={142,315,555,903,1188,1326,1793,2038,2190,2380,2700};
        int j=0;
        in.set(MoveKey::D,true);
        bool disabled=false;
        for(int f=0;f<1400&&!b.complete()&&!b.failed();++f) {
            const float x=b.player().x();
            const bool jump=j<11 && b.player().grounded() && x>=jumps[j];
            if(jump)++j;
            in.setJump(jump);
            in.setPulse(tactical && x>=540);
            in.setDash(tactical && x>=750);
            run(b,in,1);
            disabled |= b.enemies()[1].state==HoundState::Disabled;
            require(!map.intersectsSolid(b.player().bounds()),"route penetration");
            if(!tactical)require(b.health()==3,"avoidable damage");
        }
        require(b.complete() && b.rescued()==2 && !b.repairActive(0),"exit with both rescues");
        for(std::size_t i=0;i<map.energy().size();++i)require(!b.pickupActive(i),"missed cell");
        require(disabled==tactical && b.stats().dashes==unsigned(tactical) &&
                b.stats().pulses==unsigned(tactical),"ability route");
        require(b.stats().score()==2275 && b.stats().levels==1,"all rewards");
        std::cout<<"ticks "<<b.stats().ticks<<" damage "<<b.stats().damage<<" score "<<b.stats().score()<<'\n';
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
