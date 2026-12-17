#include "roborescue/Practice.hpp"
#include "roborescue/World.hpp"
#include <random>
#include <stdexcept>

namespace roborescue {
namespace {
TileMap build(const std::vector<Board>& boards) {
    const auto last=boards.back();
    std::vector<std::string> rows(24,std::string(last.column+last.width,'.'));
    for (auto b:boards)
        for (int x=b.column;x<b.column+b.width;++x) rows[b.row][x]='#';
    rows[boards.front().row-1][1]='P';
    // One optional cell on a supported interior tile of the middle board.
    const auto mid=boards[3];
    rows[mid.row-1][mid.column+mid.width/2]='E';
    rows[last.row-1][last.column+2]='R';
    rows[last.row-1][last.column+last.width-1]='X';
    std::string text;
    for (const auto& row:rows) text+=row+"\n";
    return TileMap::fromText(text);
}
}

bool validBoards(const std::vector<Board>& boards) {
    if (boards.size()!=7 || boards.front().column!=0) return false;
    int end=0, row=boards.front().row;
    for (auto b:boards) {
        if (b.width<6 || b.width>8 || b.row<7 || b.row>20 ||
            b.column<0 || b.column>80 || std::abs(b.row-row)>1) return false;
        if (end && (b.column-end<2 || b.column-end>3)) return false;
        end=b.column+b.width;
        row=b.row;
    }
    // A 32 px rise is below the 74 px apex. Prove each landing with real input.
    World world(build(boards));
    InputState input;
    input.set(MoveKey::D,true);
    std::size_t landed=0;
    bool airborne=false;
    for (int tick=0;tick<900 && !world.failed();++tick) {
        const auto& player=world.player();
        if (world.map().intersectsSolid(player.bounds())) return false;
        if (player.grounded() && airborne) {
            const auto b=boards[++landed];
            if (player.y()+config::playerHeight!=32*b.row ||
                player.x()+config::playerWidth<=32*b.column || player.x()>=32*(b.column+b.width))
                return false;
            airborne=false;
        }
        if (world.complete()) return landed+1==boards.size() && world.rescued()==1;
        const auto b=boards[landed];
        const bool jump=player.grounded() && landed+1<boards.size() &&
                        player.x()+config::playerWidth>=32*(b.column+b.width)-10;
        input.setJump(jump);
        airborne|=jump;
        world.step(input,config::fixedStepSeconds);
    }
    return false;
}

TileMap practiceMap(std::uint32_t seed,unsigned attempts) {
    std::mt19937 rng(seed);
    for (unsigned trial=0;trial<attempts && trial<8;++trial) {
        std::vector<Board> boards{{0,14,7}};
        while (boards.size()<7) {
            const auto prev=boards.back();
            boards.push_back({prev.column+prev.width+2+int(rng()%2),
                              prev.row+int(rng()%3)-1,6+int(rng()%3)});
        }
        if (validBoards(boards)) return build(boards);
    }
    std::vector<Board> fallback;
    for (int i=0;i<7;++i) fallback.push_back({9*i,14,7});
    if (!validBoards(fallback)) throw std::runtime_error("Practice route unavailable");
    return build(fallback);
}
}
