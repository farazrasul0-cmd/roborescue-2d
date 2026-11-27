#include "roborescue/World.hpp"
#include <cmath>
#include <cstdio>
#include <fstream>
#include <functional>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace roborescue;
namespace cfg = roborescue::config;

namespace {
bool near(float a, float b, float tolerance = 0.03f) { return std::fabs(a-b) < tolerance; }
std::string mapText(bool gap = false, bool wall = false, char object = '.') {
    std::vector<std::string> rows(10, std::string(20, '.'));
    rows[7][2] = 'P';
    if (object != '.') rows[7][4] = object;
    rows[5].replace(10, 3, "###");
    if (wall) { rows[6][8] = '#'; rows[7][8] = '#'; }
    rows[8] = std::string(gap ? 8 : 20, '#') + std::string(gap ? 12 : 0, '.');
    rows[9] = rows[8];
    std::string result;
    for (const auto& row : rows) result += row + "\n";
    return result;
}
World world(bool gap = false, bool wall = false, char object = '.') {
    return World(TileMap::fromText(mapText(gap, wall, object)));
}
void advance(World& w, InputState& input, int count) {
    for (int i = 0; i < count; ++i) w.step(input, cfg::fixedStepSeconds);
}
bool rejected(const std::string& text) {
    try { (void)TileMap::fromText(text); return false; }
    catch (const std::runtime_error&) { return true; }
}

// Each trigger is approached on foot; a jump is only pressed while grounded.
bool traverseLaboratory(World& actual, InputState& input, bool& penetrated) {
    const std::vector<float> jumpPoints{120, 200, 355, 520, 745, 965, 1175, 1390, 1630, 1800};
    std::size_t next = 0;
    input.set(MoveKey::D, true);
    for (int frame = 0; frame < 1600; ++frame) {
        const bool jump = next < jumpPoints.size() && actual.player().grounded() &&
                          actual.player().x() >= jumpPoints[next];
        input.setJump(jump);
        if (jump) ++next;
        actual.step(input, cfg::fixedStepSeconds);
        penetrated = penetrated || actual.map().intersectsSolid(actual.player().bounds());
        if (actual.failed() || penetrated) return false;
        if (near(actual.player().x(), actual.map().pixelWidth() - cfg::playerWidth)) return true;
    }
    return false;
}

bool allCollected(const World& actual) {
    for (std::size_t i = 0; i < actual.map().energy().size(); ++i)
        if (actual.pickupActive(i)) return false;
    return true;
}

bool test(const std::string& name, const std::string& mapPath) {
    InputState input;
    if (name == "map_real" || name == "reachable_platform" || name == "map_route" ||
        name == "intro_platform" || name == "intro_walk_off" ||
        name == "map_pickup_coordinates" || name == "map_clearance" ||
        name == "map_pickups_all" || name == "map_no_penetration" ||
        name == "map_energy_clamp" || name == "map_pickups_disappear" ||
        name == "map_restart_pickups" || name.rfind("map_pickup_", 0) == 0) {
        auto actual = World(TileMap::fromFile(mapPath));
        if (name == "map_real")
            return actual.map().width() == 64 && actual.map().height() == 23 &&
                   !actual.map().intersectsSolid(actual.player().bounds());
        if (name == "map_pickup_coordinates") {
            const std::vector<Point> expected{{21*32.0f,16*32.0f},{31*32.0f,17*32.0f},
                                              {41*32.0f,17*32.0f},{60*32.0f,17*32.0f},
                                              {5*32.0f,19*32.0f}};
            const auto& pickups = actual.map().energy();
            if (pickups.size() != expected.size()) return false;
            for (std::size_t i = 0; i < expected.size(); ++i)
                if (!near(pickups[i].x, expected[i].x) || !near(pickups[i].y, expected[i].y)) return false;
            return true;
        }
        if (name == "map_clearance") {
            return actual.map().solid(6,19) && actual.map().solid(21,14) &&
                   !actual.map().solid(21,15) && !actual.map().solid(21,17) &&
                   actual.map().solid(21,18) && actual.map().solid(21,19) &&
                   actual.map().solid(46,16) && !actual.map().solid(46,17) &&
                   !actual.map().solid(46,19) && actual.map().solid(46,20);
        }
        if (name == "map_route" || name == "map_pickups_all" ||
            name == "map_no_penetration" || name == "map_energy_clamp" ||
            name == "map_pickups_disappear" || name == "map_restart_pickups" ||
            name.rfind("map_pickup_", 0) == 0) {
            bool penetrated = false;
            const bool reached = traverseLaboratory(actual, input, penetrated);
            if (name == "map_no_penetration") return reached && !penetrated;
            if (!reached) return false;
            if (name == "map_route") return actual.health() > 0;
            if (name.rfind("map_pickup_", 0) == 0) {
                const auto index = static_cast<std::size_t>(name.back() - '1');
                return index < actual.map().energy().size() && !actual.pickupActive(index);
            }
            if (name == "map_energy_clamp") return actual.energy() == cfg::maximumEnergy;
            if (name == "map_pickups_all" || name == "map_pickups_disappear")
                return allCollected(actual) && actual.energy() == cfg::maximumEnergy;
            if (!allCollected(actual)) return false;
            actual.restart(input);
            if (actual.energy() != cfg::initialEnergy || input.horizontalAxis() != 0 ||
                !near(actual.player().x(), actual.map().spawn().x)) return false;
            for (std::size_t i = 0; i < actual.map().energy().size(); ++i)
                if (!actual.pickupActive(i)) return false;
            return true;
        }
        advance(actual,input,1);
        input.set(MoveKey::D,true);
        advance(actual,input,9);
        input.setJump(true);
        advance(actual,input,20);
        input.set(MoveKey::D,false);
        advance(actual,input,70);
        if (name == "intro_walk_off") {
            if (!actual.player().grounded() || !near(actual.player().y()+cfg::playerHeight,19*32.0f))
                return false;
            input.set(MoveKey::A,true);
            advance(actual,input,18);
            return !actual.player().grounded() && actual.player().y() > 19*32.0f-cfg::playerHeight &&
                   !actual.map().intersectsSolid(actual.player().bounds());
        }
        if (name == "intro_platform") return actual.player().grounded() &&
            near(actual.player().y()+cfg::playerHeight,19*32.0f) &&
            actual.player().x() >= 6*32.0f-cfg::playerWidth;
        // The original 64-pixel-high platform remains reachable beyond the introductory step.
        input.setJump(false);
        input.set(MoveKey::D,true);
        input.setJump(true);
        advance(actual,input,50);
        return actual.player().grounded() &&
               near(actual.player().y()+cfg::playerHeight,18*32.0f) &&
               actual.player().x() >= 8*32.0f;
    }
    if (name == "map_valid") {
        auto map = TileMap::fromText(mapText());
        return map.width() == 20 && map.height() == 10 && near(map.spawn().x, 64.0f);
    }
    if (name == "map_file") {
        const std::string path = "phase2_test_map.txt";
        { std::ofstream file(path); file << mapText(); }
        const bool valid = TileMap::fromFile(path).width() == 20;
        std::remove(path.c_str());
        return valid;
    }
    if (name == "map_missing_file") {
        try { (void)TileMap::fromFile("this_map_does_not_exist_987654.txt"); return false; }
        catch (const std::runtime_error&) { return true; }
    }
    if (name == "map_empty") return rejected("");
    if (name == "map_invalid_character") { auto t=mapText(); t[0]='?'; return rejected(t); }
    if (name == "map_width") { auto t=mapText(); t.insert(0,"."); return rejected(t); }
    if (name == "map_missing_spawn") { auto t=mapText(); t.replace(t.find('P'),1,"."); return rejected(t); }
    if (name == "map_duplicate_spawn") { auto t=mapText(); t.replace(t.find('P')+3,1,"P"); return rejected(t); }
    if (name == "map_bad_spawn") {
        auto t=mapText(); t[6*21+3]='#'; return rejected(t); // tile overlaps the player at spawn
    }
    auto w = world(false, false, (name.find("energy") != std::string::npos || name == "restart") ? 'E' :
                   (name.find("hazard") != std::string::npos || name == "failure") ? '!' : '.');
    if (name == "gravity") {
        advance(w,input,1);
        input.setJump(true);
        w.step(input,cfg::fixedStepSeconds);
        const float upward=w.player().velocityY();
        w.step(input,cfg::fixedStepSeconds);
        return upward < 0 && w.player().velocityY() > upward;
    }
    if (name == "jump" || name == "air_jump" || name == "held_jump" || name == "landing" || name == "deterministic") {
        advance(w,input,1);
        input.setJump(true);
        w.step(input,cfg::fixedStepSeconds);
        if (name == "jump") return w.player().velocityY() < 0 && !w.player().grounded();
        if (name == "air_jump") {
            input.setJump(false); input.setJump(true);
            const float before=w.player().velocityY();
            w.step(input,cfg::fixedStepSeconds);
            return w.player().velocityY() > before;
        }
        if (name == "held_jump") {
            advance(w,input,100);
            return w.player().grounded() && near(w.player().velocityY(),0.0f);
        }
        if (name == "landing") {
            advance(w,input,100);
            return w.player().grounded() && near(w.player().y()+cfg::playerHeight,256.0f);
        }
        auto second=world(); InputState other; advance(second,other,1);
        other.setJump(true); advance(second,other,101);
        advance(w,input,100);
        return near(w.player().x(),second.player().x()) && near(w.player().y(),second.player().y());
    }
    if (name == "walk_off") {
        auto edge=world(true); InputState keys; advance(edge,keys,1);
        keys.set(MoveKey::D,true); advance(edge,keys,90);
        return !edge.player().grounded() && edge.player().velocityY() > 0;
    }
    if (name == "floor_collision" || name == "no_penetration") {
        advance(w,input,240);
        return w.player().grounded() && near(w.player().y(),256.0f-cfg::playerHeight) &&
               !w.map().intersectsSolid(w.player().bounds());
    }
    if (name == "right_wall" || name == "adjacent_tiles") {
        auto barrier=world(false,true); InputState keys; keys.set(MoveKey::D,true);
        advance(barrier,keys,120);
        return near(barrier.player().x(),8*32-cfg::playerWidth) &&
               !barrier.map().intersectsSolid(barrier.player().bounds());
    }
    if (name == "left_wall") {
        input.set(MoveKey::A,true); advance(w,input,120);
        return near(w.player().x(),0.0f) && !w.map().intersectsSolid(w.player().bounds());
    }
    if (name == "ceiling") {
        auto t=mapText();
        for (int x=2;x<=5;++x) t[4*21+x]='#'; // ceiling bottom 160, player top 184
        World c(TileMap::fromText(t)); InputState keys; advance(c,keys,1);
        keys.setJump(true); advance(c,keys,8);
        return c.player().y() >= 160.0f && c.player().velocityY() >= 0.0f;
    }
    if (name == "platform_landing") {
        auto t=mapText(); t[6*21+6]='#'; t[6*21+7]='#';
        World p(TileMap::fromText(t)); InputState keys; advance(p,keys,1);
        keys.setJump(true); keys.set(MoveKey::D,true);
        advance(p,keys,44);
        return p.player().grounded() && near(p.player().y()+cfg::playerHeight,192.0f);
    }
    if (name == "hazard_damage" || name == "hazard_invulnerability" || name == "failure" || name == "restart") {
        if (name == "restart") { w=world(false,false,'!'); }
        input.set(MoveKey::D,true); advance(w,input,4); input.set(MoveKey::D,false);
        if (name == "hazard_damage") return w.health()==2;
        if (name == "hazard_invulnerability") { advance(w,input,20); return w.health()==2; }
        advance(w,input,130);
        if (name == "failure") { advance(w,input,130); return w.failed() && w.health()==0; }
        w.restart(input);
        return w.health()==3 && w.energy()==50 && near(w.player().x(),64.0f) &&
               near(w.player().velocityY(),0.0f) && input.horizontalAxis()==0;
    }
    if (name == "energy_pickup" || name == "energy_once" || name == "energy_clamp") {
        input.set(MoveKey::D,true); advance(w,input,4);
        if (name == "energy_pickup") return w.energy()==75 && !w.pickupActive(0);
        if (name == "energy_once") { advance(w,input,30); return w.energy()==75; }
        auto t=mapText();
        t[7*21+6]='E'; t[7*21+8]='E';
        World many(TileMap::fromText(t)); InputState keys; keys.set(MoveKey::D,true);
        advance(many,keys,65);
        return many.energy()==100;
    }
    if (name == "camera_follow") return near(cameraX(900,2000,1280),260);
    if (name == "camera_left") return near(cameraX(100,2000,1280),0);
    if (name == "camera_right") return near(cameraX(1900,2000,1280),720);
    if (name == "camera_small") return near(cameraX(100,500,1280),0);
    if (name == "restart_pickup") {
        auto pickup=world(false,false,'E'); InputState keys;
        keys.set(MoveKey::D,true); advance(pickup,keys,4);
        if (pickup.pickupActive(0)) return false;
        pickup.restart(keys);
        return pickup.pickupActive(0) && pickup.energy()==50 && keys.horizontalAxis()==0;
    }
    return false;
}
} // namespace

int main(int argc, char** argv) {
    try {
        if ((argc != 2 && argc != 3) || !test(argv[1], argc == 3 ? argv[2] : "")) {
            std::cerr << "FAIL " << (argc == 2 ? argv[1] : "no case") << '\n';
            return 1;
        }
        std::cout << "PASS " << argv[1] << '\n';
    } catch (const std::exception& error) {
        std::cerr << "FAIL " << error.what() << '\n';
        return 1;
    }
}
