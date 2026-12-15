#include "CampaignRoute.hpp"
#include "roborescue/MissionSession.hpp"
#include <iostream>
#include <set>
using namespace roborescue;
namespace {
constexpr float dt=config::fixedStepSeconds;
void check(bool condition,const char* why) {
    if(!condition) throw std::runtime_error(why);
}
void test(std::string name,const std::string& root) {
    const bool factory=name.find("factory")==0 || name=="lift_pause" || name=="seed_replay";
    const bool skill=name.find("skills")!=std::string::npos;
    const auto map=TileMap::fromFile(root+(factory?"/level2_factory.txt":"/level3_control.txt"));
    InputState input;
    if(name=="factory_walk" || name=="factory_skills" || name=="control_walk" ||
       name=="control_skills" || name=="guardian") {
        World w(map,true,skill?50:0);
        std::set<int> floors;
        std::set<CoreState> states;
        std::set<int> ridden;
        bool partial=false,disabled=false;
        for(int n=0;n<5200 && !w.complete() && !w.failed();++n) {
            routeInput(w,input,skill);
            w.step(input,dt);
            const auto p=w.player().bounds();
            check(!w.map().intersectsSolid(p),"player penetration");
            for(auto e:w.enemies()) {
                check(!w.map().intersectsSolid(e.body),"enemy penetration");
                disabled |= e.state==HoundState::Disabled;
            }
            if(w.player().grounded()) floors.insert(int(p.y+72));
            for(const auto& l:w.machines().lifts)
                if (l.box.y>l.top && l.box.y<l.bottom && p.y+72==l.box.y &&
                    p.x<l.box.x+96 && p.x+56>l.box.x)
                    ridden.insert(int(l.box.x));
            states.insert(w.coreState());
            if(!factory && w.online()==1) {
                partial=true;
                check(!w.machines().barrier && !w.map().unlocked() && w.map().solid(134,19),"first subsystem");
            }
        }
        const auto s=w.stats();
        check(w.complete() && w.ready() && w.online()==map.terminals().size(),"objectives");
        check(s.rescues==map.rescues().size() && s.cells==map.energy().size() &&
              s.repairs==2 && s.damage==0 && s.score()==(factory?2900u:3500u),"totals");
        check(s.dashes==unsigned(skill) && s.pulses==unsigned(skill) && disabled==skill,"skills");
        check(floors.count(factory?576:448) && floors.count(factory?384:256),"stacked floors");
        check(ridden.size()==map.lifts().size() && floors.count(1024) && floors.count(896) && floors.count(768) &&
              floors.count(factory?832:640),"floor route");
        if(name=="guardian") {
            check(partial && states.size()==5 && !w.map().solid(134,19),"guardian cycle");
            w.restart(input);
            check(!w.online() && w.map().solid(134,19) && w.coreState()==CoreState::Dormant,"reset");
        }
        std::cout<<name<<" ticks="<<s.ticks<<" score="<<s.score()<<" damage="<<s.damage<<'\n';
        return;
    }
    if(name=="arc_cycle" || name=="arc_damage") {
        World zone(TileMap::fromText("...........\n...........\n...........\nP...Z......\n###########\n"),true);
        const auto& m=zone.machines();
        check(m.arcs.size()==1,"one field");
        const auto box=m.arcs.front();
        std::set<Phase> phases;
        for(int i=0;i<240;++i) {
            input.set(MoveKey::D,name=="arc_damage" && i<42);
            zone.step(input,dt);
            const auto phase=m.arcPhase(box);
            phases.insert(phase);
            check(m.dangerous(box)==(phase==Phase::Active),"arc live interval");
            check(!m.dangerous({box.x-32,box.y,32,32}),"safe edge");
        }
        check(phases.size()==4,"complete cycle");
        check(zone.stats().damage==(name=="arc_damage"?1u:0u),"contact damage");
        zone.restart(input);
        check(zone.machines().cycle==0 && zone.health()==3,"reset arc");
        return;
    }
    if(name=="scanner_audio" || name=="scanner_sweep") {
        const bool sweep=name=="scanner_sweep";
        World zone(TileMap::fromText(std::string("............\n............\n............\n")+
            (sweep?"P.......U...":"P..U........")+"\n############\n"),true);
        int locks=0,shots=0,sweeps=0;
        for(int i=0;i<140;++i) {
            zone.step(input,dt);
            locks+=zone.scanEvent()==ScanEvent::Lock;
            shots+=zone.scanEvent()==ScanEvent::Discharge;
            sweeps+=zone.scanEvent()==ScanEvent::Sweep;
        }
        check(locks==int(!sweep) && shots==int(!sweep) && sweeps==int(sweep),"one event per change");
        zone.restart(input);
        check(zone.scanEvent()==ScanEvent::None,"reset cue");
        return;
    }
    if(name=="seed_replay") {
        Machinery a(map),b(map);
        for(int i=0;i<1000;++i) {
            a.advance(dt);b.advance(dt);
            check(a.obstacle->box.x==b.obstacle->box.x && a.phase()==b.phase(),"repeatable");
        }
        return;
    }
    if(name=="lift_pause") {
        MissionSession session(std::vector<LevelDefinition>{{"Factory",map,3,true,Sector::Factory}});
        session.start(input);
        for(int i=0;i<92;++i)session.step(input,dt);
        const auto& w=session.world();
        const float y=w.machines().lifts[0].box.y;
        session.pause(input);
        for(int i=0;i<60;++i)session.step(input,dt);
        check(w.machines().lifts[0].box.y==y,"lift pause");
        session.restart(input);
        check(w.machines().lifts[0].box.y==y+32,"lift reset");return;
    }
    if(name=="lift_ceiling" || name=="lift_cycle") {
        const auto shaft=TileMap::fromText(".........\n...###...\n.........\n.........\n.........\n.........\n.........\nP........\n#########\n");
        Lift lift{{96,224,96,12},name=="lift_ceiling"?96.f:160.f,224};
        bool reversed=false;
        for(int i=0;i<250;++i) {
            const float before=lift.box.y;
            lift.step(dt,shaft,{96,before-72,56,72},true);
            check(std::abs(lift.box.y-before)<=1 && lift.box.y>=136,"safe travel");
            if(lift.speed>0 && !reversed) {
                check(lift.box.y==(name=="lift_ceiling"?136:160),"correct stop");reversed=true;
            }
        }
        check(reversed && lift.box.y>160,"lowering");return;
    }
    if(name=="door" || name=="terminal_wall") {
        World w(TileMap::fromText(name=="door" ?
            "..........\n..........\n..........\nP...T.|.X.\n##########\n":
            "..........\n..........\n..........\nP.#T..|.X.\n##########\n"),true);
        input.setTerminal(true);w.step(input,dt);check(!w.online(),"remote input");
        input.set(MoveKey::D,true);
        for(int i=0;i<70;++i)w.step(input,dt);
        check(!w.complete() && !w.online() && w.map().solid(6,3),"locked wall");
        input.setTerminal(false);input.setTerminal(true);w.step(input,dt);
        if(name=="terminal_wall") {check(!w.online(),"wall blocks terminal");return;}
        check(w.online()==1 && !w.map().solid(6,3),"door opens");
        for(int i=0;i<60;++i)w.step(input,dt);
        check(w.complete() && w.online()==1,"single activation");return;
    }
    const bool drone=name=="drone",guard=name=="guard";
    check(drone || guard || name=="scanner" || name=="scanner_emp","unknown test");
    World w(TileMap::fromText(std::string("............\n............\n............\n............\n............\n")+
          (drone?"P...D.......":guard?"..A.P.......":"P..U........")+"\n############\n"),true);
    const auto initial=w.enemies()[0];
    std::set<HoundState> seen;
    bool moved=false;
    for(int i=0;i<240;++i) {
        input.setPulse(name=="scanner_emp" && i==2);
        w.step(input,dt);
        const auto e=w.enemies()[0];
        seen.insert(e.state);
        moved |= e.x!=initial.x && e.y!=initial.y;
        check(!w.map().intersectsSolid(e.body),"enemy clearance");
        if(name=="scanner_emp" && i==100) check(e.state==HoundState::Disabled,"offline");
    }
    check(seen.count(HoundState::Suspicious),"warning");
    if(name=="scanner_emp") check(w.enemies()[0].state!=HoundState::Disabled,"restart scanner");
    else check(seen.count(HoundState::Pursue),"pursuit or discharge");
    if(name=="scanner") check(seen.count(HoundState::Search) && w.health()==3,"safe cooldown");
    if(drone) check(moved,"two-axis flight");
    if(guard) check(w.stats().damage>0,"guard contact");
}
}
int main(int argc,char** argv) {
    try { check(argc==3,"case and maps");test(argv[1],argv[2]);return 0; }
    catch(const std::exception& e) { std::cerr<<e.what()<<'\n';return 1; }
}
