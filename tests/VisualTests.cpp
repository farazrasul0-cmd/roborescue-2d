#include "roborescue/TerrainTopology.hpp"
#include "roborescue/VisualDynamics.hpp"
#include "roborescue/Config.hpp"
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

using namespace roborescue;
namespace {
void check(bool condition,const char* message) {
    if (!condition) throw std::runtime_error(message);
}
TileMap map(const std::string& row3,const std::string& row4) {
    return TileMap::fromText(".......\n.......\nP......\n"+row3+"\n"+row4+"\n");
}
void assets(const std::filesystem::path& root) {
    const char* files[]={"backgrounds/laboratory_plate.png",
        "backgrounds/laboratory_machinery_v2.png",
        "backgrounds/laboratory_foreground_v2.png",
        "sprites/player/rescue_unit_v2.png","sprites/player/FRAMES.txt",
        "sprites/enemies/sentry_v2.png","sprites/enemies/security.png",
        "backgrounds/factory.png","backgrounds/control.png","sprites/enemies/SECURITY.txt",
        "sprites/rescue/restrained_survivor.png","sprites/rescue/RESTRAINT_FRAMES.txt",
        "sprites/objects/mission_objects_v2.png",
        "tilesets/laboratory_terrain_v2.png",
        "fonts/LiberationSans-Regular.ttf","fonts/OFL-Liberation.txt",
        "shaders/laboratory_composite.frag"};
    for(const char* file:files) check(std::filesystem::is_regular_file(root/file),file);
    for(const char* file:files) {
        const std::filesystem::path path(root/file);
        if(path.extension() != ".png") continue;
        std::ifstream input(path,std::ios::binary);
        char signature[8]{};
        input.read(signature,8);
        check(std::string(signature,8)==std::string("\x89PNG\r\n\x1a\n",8),"Invalid PNG signature");
    }
}
}
int main(int argc,char** argv) {
    try {
        check(argc>=2,"Test case required");
        const std::string name=argv[1];
        if(name=="top_edges") {
            const TileMap m=map(".###...",".###...");
            check(terrainShape(m,1,3)==TerrainShape::TopLeft,"left cap");
            check(terrainShape(m,2,3)==TerrainShape::TopMiddle,"continuous top");
            check(terrainShape(m,3,3)==TerrainShape::TopRight,"right cap");
        } else if(name=="inner_corners") {
            const TileMap m=map(".###...",".###...");
            check(terrainShape(m,3,4)==TerrainShape::BottomRight,"bottom exposed corner");
            check((terrainNeighbors(m,2,4)&16)!=0,"upper-left neighbor present");
            const TileMap n=TileMap::fromText(".......\n.......\n.##..P.\n.###...\n.###...\n");
            check(terrainShape(n,2,3)==TerrainShape::InnerRight,"concave upper-right seam");
            const TileMap left=TileMap::fromText(".......\n.......\n..##.P.\n.###...\n.###...\n");
            check(terrainShape(left,2,3)==TerrainShape::InnerLeft,"concave upper-left seam");
        } else if(name=="walls") {
            const TileMap m=TileMap::fromText(".......\n.......\nP......\n.###...\n.###...\n.###...\n");
            check(terrainShape(m,1,4)==TerrainShape::SideLeft,"left wall");
            check(terrainShape(m,2,4)==TerrainShape::Interior,"interior");
            check(terrainShape(m,3,4)==TerrainShape::SideRight,"right wall");
        } else if(name=="isolated") {
            const TileMap m=map(".#.....",".......");
            check(terrainShape(m,1,3)==TerrainShape::IsolatedBlock,"isolated block");
        } else if(name=="camera_bounds") {
            CameraController c;c.step(1000,256,1);check(c.position()<=256,"right clamp");
            for(int i=0;i<180;++i)c.step(-300,256,1.0f/60);
            check(c.position()>=0 && c.position()<0.1f,"left convergence");
            c.reset(120);c.step(250,256,0);check(c.position()==120,"paused camera");
        } else if(name=="vertical_camera") {
            CameraController camera;
            camera.reset(398);
            for(int i=0;i<120;++i) camera.step(280,398,1.0f/60);
            check(camera.position()>279 && camera.position()<281,"track elevated floor");
            camera.step(1000,398,1);check(camera.position()<=398,"ground clamp");
            camera.step(-100,398,1);check(camera.position()>=0,"upper clamp");
        } else if(name=="jump_camera") {
            CameraController camera;
            camera.reset(200);
            float y=0, v=config::jumpVelocity;
            const float dt=config::fixedStepSeconds;
            do {
                v+=dt*config::gravity;
                y+=dt*v;
                camera.followHeight(y<0 ? 200+y : 200,500,dt,y>=0);
                check(camera.position()==200,"same-floor jump moved camera");
            } while(y<0);
        } else if(name=="drop_camera") {
            CameraController camera;
            camera.reset(200);
            camera.followHeight(350,400,0,false);
            camera.followHeight(200,400,0.1f,false);
            check(camera.position()==200,"pause changed anchor");
            camera.followHeight(350,400,0.1f,false);
            check(camera.position()>200 && camera.position()<270,"follow long fall");
            for(int i=0;i<90;++i) camera.followHeight(136,400,config::fixedStepSeconds,true);
            check(camera.position()<137 && camera.position()>=136,"track new floor");
        } else if(name=="jump_poses") {
            VisualAnimation anim;
            for(int i=0;i<6;++i) {
                anim.step(config::fixedStepSeconds,i>=3,i<3?-300.f:0.f,true,false,false,false);
                const auto expected=i<2 ? VisualState::Takeoff : i==2 ? VisualState::Rise :
                                    i<5 ? VisualState::Land : VisualState::Run;
                check(anim.state()==expected,"jump pose timing");
            }
        } else if(name=="animation_timing") {
            VisualAnimation a;
            a.step(0.01f,true,0,true,false,false,false);
            check(a.state()==VisualState::Run && a.frame()==1,"run A");
            a.step(0.13f,true,0,true,false,false,false);
            check(a.frame()==2,"run B after time");
        } else if(name=="animation_priority") {
            VisualAnimation a;
            a.step(0.016f,false,-200,true,false,false,false);
            check(a.state()==VisualState::Takeoff,"takeoff");
            a.step(0.1f,false,-100,true,false,false,false);
            a.step(0.02f,false,-80,true,false,false,false);
            check(a.state()==VisualState::Rise,"rise");
            a.step(0.02f,false,100,true,false,false,false);
            check(a.state()==VisualState::Fall,"fall");
            a.step(0.02f,false,100,true,true,false,false);
            check(a.state()==VisualState::Damage,"damage priority");
            a.step(0.02f,false,100,true,true,true,true);
            check(a.state()==VisualState::Failure,"failure priority");
        } else if(name=="animation_landing") {
            VisualAnimation a;
            a.step(0.02f,false,30,false,false,false,false);
            a.step(0.02f,true,0,false,false,false,false);
            check(a.state()==VisualState::Land,"landing");
            a.reset();check(a.frame()==0 && a.state()==VisualState::Idle,"reset");
        } else if(name=="particles_cap") {
            ParticleSystem p;
            p.emit(0,0,500,42,255,50,20);
            check(p.size()==ParticleSystem::capacity,"particle pool bound");
            p.step(0);check(p.size()==ParticleSystem::capacity,"paused particles");
        } else if(name=="particles_expire") {
            ParticleSystem p;p.emit(2,3,12,42,255,50,20);
            check(p.size()==12,"emission count");
            p.step(1);check(p.size()==0,"expiration");
            p.emit(1,2,1,42,1,2,3);check(p.size()==1,"reuse pool");
            p.clear();check(p.size()==0,"reset pool");
        } else if(name=="sprite_metadata") {
            for(const SpriteFrame& frame:laboratoryPlayerFrames) {
                check(frame.left>=0 && frame.top>=0 && frame.width>0 && frame.height>0,
                      "positive source rect");
                check(frame.left+frame.width<=1536 && frame.top+frame.height<=1024,
                      "source frame within sheet");
                check(frame.width*0.157f<=70 && frame.height*0.157f<=76,
                      "animation fits visible player range");
            }
            VisualAnimation animation;
            check(animation.frame()<laboratoryPlayerFrames.size(),"idle frame index");
        } else if(name=="quality_cycle") {
            check(nextGraphicsQuality(GraphicsQuality::High)==GraphicsQuality::Medium,"high to medium");
            check(nextGraphicsQuality(GraphicsQuality::Medium)==GraphicsQuality::Low,"medium to low");
            check(nextGraphicsQuality(GraphicsQuality::Low)==GraphicsQuality::High,"low to high");
        } else if(name=="display_settings") {
            DisplaySettings s;
            check(s.brightness==1.0f && s.ambient==0.86f && s.bloom,"readable defaults");
            for(int i=0;i<30;++i) {s.adjustBrightness(1);s.adjustAmbient(-1);}
            check(s.brightness<=1.20f && s.ambient>=0.55f,"upper and lower clamps");
            for(int i=0;i<30;++i) {s.adjustBrightness(-1);s.adjustAmbient(1);}
            check(s.brightness>=0.80f && s.ambient<=1.0f,"reverse clamps");
            s.toggleBloom();check(!s.bloom,"bloom off");
        } else if(name=="shader_fallback") {
            DisplaySettings s;
            check(backgroundGain(s,GraphicsQuality::Low,true)==1.0f,"unlit low");
            check(backgroundGain(s,GraphicsQuality::High,false)==1.0f,"missing shader fallback");
            check(backgroundGain(s,GraphicsQuality::High,true)==s.ambient,"shader ambient");
            check(backgroundGain(s,GraphicsQuality::Medium,true)>s.ambient,"medium ambient");
        } else if(name=="asset_manifest") {
            check(argc>=3,"Asset root missing");assets(argv[2]);
        } else throw std::runtime_error("Unknown test case");
    } catch(const std::exception& e) {
        std::cerr<<"FAIL "<<e.what()<<'\n';return 1;
    }
    return 0;
}
