#include "roborescue/MissionSession.hpp"
#include "roborescue/Practice.hpp"
#include <set>
#include <stdexcept>

using namespace roborescue;
void check(bool ok) { if (!ok) throw std::runtime_error("Course regression"); }

std::string layout(const TileMap& map) {
    std::string result;
    for (int y=0;y<map.height();++y)
        for (int x=0;x<map.width();++x) result+=map.at(x,y);
    return result;
}

int main(int argc,char** argv) {
    check(argc==2);
    const std::string name=argv[1];
    if (name=="boards") {
        std::set<std::string> seen;
        for (unsigned i=0;i<256;++i) {
            const auto a=layout(practiceMap(i));
            check(a==layout(practiceMap(i)));
            seen.insert(a);
        }
        check(seen.size()>240);
        return 0;
    }
    if (name=="invalid" || name=="fallback") {
        std::vector<Board> b;
        for(int i=0;i<7;++i) b.push_back({9*i,14,7});
        check(validBoards(b));
        if (name=="fallback") {
            auto m=practiceMap(123,0);
            check(m.width()==61 && layout(m)==layout(practiceMap(42,0)));
        } else {
            for(auto bad:{Board{9,10,7},Board{9,14,1},Board{16,14,7},Board{6,14,7},Board{9,1,6}}) {
                b[1]=bad;
                check(!validBoards(b));
            }
        }
        return 0;
    }
    const auto map=TileMap::fromText(
        "..............................\n..............................\n"
        "..............................\n..............................\n"
        ".P.....O........R...X.........\n#########################....M\n"
        ".............................#\n");
    if (name=="motor") {
        std::set<int> heights;
        for(unsigned i=0;i<128;++i) {
            Machinery a(map,i),b(map,i);
            auto r=a.obstacle->box;
            check(r.height>=24 && r.height<=32 && r.y+r.height==160 &&
                  r.y==b.obstacle->box.y && a.obstacle->speed==b.obstacle->speed);
            heights.insert(int(r.height));
        }
        check(heights.size()==9);
        return 0;
    }
    MissionSession session(std::vector<LevelDefinition>{{"A",map,1},{"B",map,1}});
    InputState input;
    session.start(input);
    auto walk=[&](bool right,int count,int jump) {
        input.set(MoveKey::D,right);
        input.set(MoveKey::A,!right);
        for(int i=0;i<count;++i) {
            input.setJump(i==jump);
            session.step(input,config::fixedStepSeconds);
        }
    };
    if(name=="hit") {
        walk(true,112,-1);
        check(session.totals().damage && !session.totals().cleared);
        walk(false,90,12);
        check(session.totals().cleared==1);
        return 0;
    }
    walk(true,60,48);
    if (name=="pause") {
        session.pause(input);
        walk(true,150,-1);
        check(session.totals().ticks==60 && !session.totals().cleared);
        session.resume(input);
    }
    walk(true,52,-1);
    check(session.totals().cleared==1 && !session.totals().damage && !session.totals().score());
    if (name=="duplicate") {
        walk(false,90,12);
        check(session.totals().cleared==1 && !session.totals().damage);
    } else if (name=="restart") {
        session.restart(input);
        check(!session.totals().cleared);
    } else if (name=="bank") {
        walk(true,110,-1);
        session.advance(input);
        check(session.levelIndex()==1 && session.totals().cleared==1);
        walk(true,112,48);
        check(session.totals().cleared==2);
        session.restart(input);
        check(session.totals().cleared==1);
    } else check(name=="pause" || name=="clean");
}
