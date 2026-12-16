#include "roborescue/LaboratoryVisuals.hpp"
#include "roborescue/DisplayView.hpp"
#include "roborescue/Config.hpp"
#include "roborescue/TerrainTopology.hpp"
#include "roborescue/Interaction.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <cstdio>
#include <stdexcept>

namespace roborescue {
namespace {
constexpr float zoom = config::laboratoryCameraZoom;
constexpr float viewWidth = config::windowWidth / zoom;
constexpr float viewHeight = config::windowHeight / zoom;
void halo(sf::RenderTarget& target,float x,float y,float radius,sf::Color color,
          sf::Uint8 opacity) {
    std::array<sf::Vertex,34> fan;
    fan[0].position={x,y};fan[0].color=sf::Color(color.r,color.g,color.b,opacity);
    for(unsigned i=0;i<=32;++i) {
        const float angle=static_cast<float>(i)*6.2831853f/32.0f;
        fan[i+1].position={x+std::cos(angle)*radius,y+std::sin(angle)*radius};
        fan[i+1].color=sf::Color(color.r,color.g,color.b,0);
    }
    target.draw(fan.data(),fan.size(),sf::TriangleFan,sf::BlendAdd);
}
void upload(Artwork& art,const sf::Image& source) {
    const auto size=source.getSize();
    const auto limit=sf::Texture::getMaximumSize();
    if (!limit || !size.x || !size.y) throw std::runtime_error("Invalid graphics context or image");
    const sf::Vector2u dest{std::min(size.x,limit),std::min(size.y,limit)};
    sf::Image reduced;
    if (dest!=size) {
        // Resize only the upload. Source PNGs, sprite anchors and collision stay unchanged.
        reduced.create(dest.x,dest.y);
        for(unsigned y=0;y<dest.y;++y)
            for(unsigned x=0;x<dest.x;++x)
                reduced.setPixel(x,y,source.getPixel(x*size.x/dest.x,y*size.y/dest.y));
    }
    art.ratio={float(dest.x)/size.x,float(dest.y)/size.y};
    if (!art.texture.loadFromImage(dest==size ? source : reduced))
        throw std::runtime_error("Texture upload failed");
    art.texture.setSmooth(true);
}
void load(Artwork& art,const std::filesystem::path& path) {
    sf::Image image;
    if (!image.loadFromFile(path.string()))
        throw std::runtime_error("Missing visual asset: "+path.string());
    upload(art,image);
}
sf::Sprite layer(const Artwork& art,float scale) {
    sf::Sprite sprite(art.texture);
    sprite.setScale(scale/art.ratio.x,scale/art.ratio.y);
    return sprite;
}
void panel(sf::RenderTarget& target, sf::FloatRect box, sf::Color fill,
           sf::Color outline=sf::Color::Transparent) {
    sf::RectangleShape shape({box.width,box.height});
    shape.setPosition(box.left,box.top);
    shape.setFillColor(fill);shape.setOutlineColor(outline);
    if (outline.a) shape.setOutlineThickness(1.0f);
    target.draw(shape);
}
void anchored(sf::RenderTarget& target, const Artwork& art, sf::IntRect rect,
              float centerX,float bottomY,float scale,bool flip=false,
              sf::Color tint=sf::Color::White) {
    const auto uv=art.ratio;
    const int x=int(std::round(rect.left*uv.x)), y=int(std::round(rect.top*uv.y));
    const int w=std::max(1,int(std::round((rect.left+rect.width)*uv.x))-x);
    const int h=std::max(1,int(std::round((rect.top+rect.height)*uv.y))-y);
    sf::Sprite sprite(art.texture,{x,y,w,h});
    sprite.setOrigin(w/2.0f,static_cast<float>(h));
    sprite.setPosition(centerX,bottomY);
    sprite.setScale((flip?-scale:scale)*rect.width/w,scale*rect.height/h);
    sprite.setColor(tint);
    target.draw(sprite);
}
// Alpha-bounded metadata is SFML independent; grounded feet share the bottom anchor.
const sf::IntRect enemyFrame{40,37,1695,830};
const std::array<sf::IntRect,3> propFrames{{
    {0,120,507,551}, {724+19,306,687,349}, {1448+25,13,685,657}
}};
// Each top module has its visual upper lip aligned at source y=100.
sf::IntRect terrainFrame(int index) {
    return index<3 ? sf::IntRect(index*512,100,512,354) :
                     sf::IntRect((index-3)*512,512,512,512);
}
int tileFrame(TerrainShape shape) {
    switch (shape) {
    case TerrainShape::TopLeft: case TerrainShape::BottomLeft: return 0;
    case TerrainShape::TopRight: case TerrainShape::BottomRight: return 2;
    case TerrainShape::TopMiddle: return 1;
    case TerrainShape::TopIsolated: case TerrainShape::IsolatedBlock: return 5;
    case TerrainShape::SideLeft: case TerrainShape::InnerLeft: return 3;
    case TerrainShape::SideRight: case TerrainShape::InnerRight: return 3;
    default: return 4;
    }
}
}
LaboratoryVisuals::LaboratoryVisuals(const std::filesystem::path& root) : scene_(root) {
    load(plate_,root/"backgrounds/laboratory_plate.png");
    load(machinery_,root/"backgrounds/laboratory_machinery_v2.png");
    load(foreground_,root/"backgrounds/laboratory_foreground_v2.png");
    load(factory_,root/"backgrounds/factory.png");
    load(control_,root/"backgrounds/control.png");
    sf::Image atlas;
    if (!atlas.loadFromFile((root/"sprites/enemies/security.png").string()))
        throw std::runtime_error("Missing security sprites");
    // Suppress translucent matte between the six authored silhouettes.
    for(unsigned y=0;y<atlas.getSize().y;++y)
        for(unsigned x=0;x<atlas.getSize().x;++x)
            if(atlas.getPixel(x,y).a<115) atlas.setPixel(x,y,sf::Color::Transparent);
    upload(security_,atlas);
    if (sf::Texture::getMaximumSize()>=2048) security_.texture.generateMipmap();
    load(terrain_,root/"tilesets/laboratory_terrain_v2.png");
    load(player_,root/"sprites/player/rescue_unit_v2.png");
    load(restrained_,root/"sprites/rescue/restrained_survivor.png");
    load(enemy_,root/"sprites/enemies/sentry_v2.png");
    load(objects_,root/"sprites/objects/mission_objects_v2.png");
    if (!font_.loadFromFile((root/"fonts/LiberationSans-Regular.ttf").string()))
        throw std::runtime_error("Missing laboratory UI font");
}
void LaboratoryVisuals::prepare(const TileMap& map,Sector sector) {
    sector_=sector;
    terrainVertices_.clear();terrainHighlights_.clear();supportVertices_.clear();
    for (int row=0;row<map.height();++row)
        for (int col=0;col<map.width();++col) {
            if (map.at(col,row)!='#') continue;
            const sf::IntRect src=terrainFrame(tileFrame(terrainShape(map,col,row)));
            const float x=col*32.0f,y=row*32.0f;
            const std::array<sf::Vector2f,4> pos{{{x,y},{x+32,y},{x+32,y+32},{x,y+32}}};
            const std::array<sf::Vector2f,4> uv{{
                {static_cast<float>(src.left),static_cast<float>(src.top)},
                {static_cast<float>(src.left+src.width),static_cast<float>(src.top)},
                {static_cast<float>(src.left+src.width),static_cast<float>(src.top+src.height)},
                {static_cast<float>(src.left),static_cast<float>(src.top+src.height)}
            }};
            for (std::size_t i=0;i<4;++i) terrainVertices_.append(sf::Vertex(pos[i],sf::Vector2f{uv[i].x*terrain_.ratio.x,uv[i].y*terrain_.ratio.y}));
            if (!map.solid(col,row-1)) {
                // Adjacent segments join into one continuous metallic platform lip.
                terrainHighlights_.append(sf::Vertex({x,y+1},sf::Color(190,213,215,230)));
                terrainHighlights_.append(sf::Vertex({x+32,y+1},sf::Color(190,213,215,230)));
                terrainHighlights_.append(sf::Vertex({x,y+4},sf::Color(85,111,122,190)));
                terrainHighlights_.append(sf::Vertex({x+32,y+4},sf::Color(85,111,122,190)));
                if (col%6==0 && row<map.height()-2) {
                    int supportRow=row+1;
                    while (supportRow<map.height() && !map.solid(col,supportRow)) ++supportRow;
                    if (supportRow>row+2 && supportRow<map.height()) {
                        const float bottom=supportRow*32.0f;
                        const sf::Color steel(64,91,105,145);
                        for (sf::Vector2f p:std::array<sf::Vector2f,4>{{
                            {x+13,y+32},{x+20,y+32},{x+20,bottom},{x+13,bottom}}})
                            supportVertices_.append(sf::Vertex(p,steel));
                    }
                }
            }
        }
}
bool LaboratoryVisuals::visible(float x,float y,float radius) const noexcept {
    return x+radius>=camera_.position() && x-radius<=camera_.position()+viewWidth &&
           y+radius>=verticalCamera_.position() && y-radius<=verticalCamera_.position()+viewHeight;
}
void LaboratoryVisuals::recordFrame(FrameSample sample) noexcept {
    sample.particles=static_cast<unsigned>(particles_.size());
    frames_.add(sample);
}
void LaboratoryVisuals::exportFrames(const std::filesystem::path& path) {
    if (!frames_.size()) { exportStatus_="No samples"; return; }
    std::ofstream file(path);
    frames_.write(file);
    file.close();
    exportStatus_=file ? "Saved" : "Write failed";
}
void LaboratoryVisuals::reset(const World& world) {
    camera_.reset();
    frames_.clear();
    exportStatus_="";
    verticalCamera_.reset(std::clamp(world.player().y()+36.0f-viewHeight*0.55f,
                           0.0f,std::max(0.0f,world.map().pixelHeight()-viewHeight)));
    animation_.reset();particles_.clear();seconds_=0;
    previousHealth_=world.health();previousGrounded_=world.player().grounded();
    previousPickups_.assign(world.map().energy().size(),true);
    previousRescues_.assign(world.map().rescues().size(),true);
}
void LaboratoryVisuals::step(const World& world,bool moving,bool facingLeft,float dt) {
    if (dt<=0) return;
    seconds_+=dt;
    const Player& player=world.player();
    const float target=player.x()+config::playerWidth/2.0f+
        (facingLeft?-75.0f:75.0f)-viewWidth/2.0f;
    camera_.step(target,world.map().pixelWidth()-viewWidth,dt);
    verticalCamera_.followHeight(player.y()+36.0f-viewHeight*0.55f,
                                 world.map().pixelHeight()-viewHeight,dt,player.grounded());
    bool rescued=false;
    for (std::size_t i=0;i<previousPickups_.size();++i) {
        if (previousPickups_[i] && !world.pickupActive(i)) {
            const Point& p=world.map().energy()[i];
            particles_.emit(p.x+16,p.y+16,18,static_cast<unsigned>(i+4101),255,183,92);
        }
        previousPickups_[i]=world.pickupActive(i);
    }
    for (std::size_t i=0;i<previousRescues_.size();++i) {
        if (previousRescues_[i] && !world.rescueActive(i)) {
            const Point& p=world.map().rescues()[i];
            particles_.emit(p.x+16,p.y+16,24,static_cast<unsigned>(i+7101),100,217,190);
            rescued=true;
        }
        previousRescues_[i]=world.rescueActive(i);
    }
    if (world.health()<previousHealth_)
        particles_.emit(player.x()+28,player.y()+40,22,9177,235,76,76);
    if (!previousGrounded_ && player.grounded())
        particles_.emit(player.x()+28,player.y()+72,10,3119,170,185,187);
    previousHealth_=world.health();previousGrounded_=player.grounded();
    animation_.step(dt,player.grounded(),player.velocityY(),moving,
        world.invulnerability()>0.0f,rescued,world.failed());
    particles_.step(dt);
}
void LaboratoryVisuals::background(sf::RenderTarget& target,float cameraX,float cameraY) const {
    target.setView(displayView(target));
    if (sector_!=Sector::Laboratory) {
        const bool factory=sector_==Sector::Factory;
        auto backdrop=layer(factory?factory_:control_,1.08f);
        backdrop.setColor(sf::Color(177,184,194));
        const auto size=backdrop.getGlobalBounds();
        backdrop.setPosition(-std::min(cameraX*0.105f,size.width-config::windowWidth),
                             -std::min(75+cameraY*0.30f,size.height-config::windowHeight));
        target.draw(backdrop);
        for (int i=0;i<5;++i) {
            const float x=160+i*580.f-cameraX*0.32f;
            anchored(target,security_,factory?sf::IntRect(545,512,438,496):sf::IntRect(1042,512,462,496),
                     x,(factory?302.f:805.f)-cameraY*0.15f,factory?0.84f:1.03f,
                     i%2!=0,sf::Color(120,139,154,155));
        }
        return;
    }
    auto plate=layer(plate_,0.85f);
    const float plateTravel=std::max(0.0f,plate.getGlobalBounds().width-config::windowWidth);
    plate.setPosition(-std::min(cameraX*0.24f,plateTravel),-39.0f-cameraY*0.03f);
    target.draw(plate);
    auto machine=layer(machinery_,0.86f);
    const float machineTravel=std::max(0.0f,machine.getGlobalBounds().width-config::windowWidth);
    machine.setPosition(-std::min(cameraX*0.31f,machineTravel),-78.0f-cameraY*0.06f);
    machine.setColor(sf::Color(225,229,228,162));
    target.draw(machine);
    auto frame=layer(foreground_,0.85f);
    const float frameTravel=std::max(0.0f,frame.getGlobalBounds().width-config::windowWidth);
    frame.setPosition(-std::min(cameraX*0.48f,frameTravel),-14.0f-cameraY*0.04f);
    frame.setColor(sf::Color(210,220,220,125));
    target.draw(frame);
}
void LaboratoryVisuals::actor(sf::RenderTarget& target,const World& world,bool facingLeft) const {
    const Player& p=world.player();
    unsigned index=animation_.frame();
    const SpriteFrame& source=laboratoryPlayerFrames[index];
    const sf::IntRect rect{source.left,source.top,source.width,source.height};
    const float x=p.x()+28,y=p.y()+72;
    if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
        halo(target,x+(facingLeft?-8.0f:8.0f),y-41,29,sf::Color(130,206,235),30);
    const sf::Color rim(136,207,236,95);
    for (const float offset : {-1.6f,1.6f})
        anchored(target,player_,rect,x+offset,y,0.157f,facingLeft,rim);
    anchored(target,player_,rect,x,y,0.157f,facingLeft,
             animation_.state()==VisualState::Damage ? sf::Color(255,178,178) : sf::Color::White);
    sf::CircleShape visor(2.0f,12);
    visor.setFillColor(sf::Color(163,232,248,220));
    visor.setPosition(x+(facingLeft?-7.0f:5.0f),y-54);
    target.draw(visor,sf::BlendAdd);
}
void LaboratoryVisuals::devices(sf::RenderTarget& target,const World& w) const {
    const auto& map=w.map();
    const sf::Color mint(118,244,214),amber(255,201,101),red(255,84,80),steel(27,43,55);
    for(const auto& lift:w.machines().lifts) {
        const auto b=lift.box;
        if (!visible(b.x,b.y,300)) continue;
        for(float x:{b.x+5,b.x+86}) {
            panel(target,{x,lift.top,5,lift.bottom-lift.top+12},steel,sf::Color(120,148,155));
            for(float y=lift.top;y<=lift.bottom;y+=32) panel(target,{x,y,5,3},amber);
        }
        for(int i=0;i<3;++i)
            anchored(target,terrain_,terrainFrame(1),b.x+16+i*32,b.y+16,0.0625f);
        panel(target,{b.x,b.y,96,3},mint);
        const bool left=b.x+96>=map.pixelWidth();
        const bool docked=lift.wait && b.y==lift.top;
        const char* sign=docked ? (left?"<  GO LEFT":"GO RIGHT  >") :
            lift.wait && b.y==lift.bottom ? "JUMP ON" : lift.speed<0 ? "LIFT  /  UP" : "RETURNING";
        const float sx=b.x+(left?-14.f:-8.f);
        panel(target,{sx,lift.top-94,108,24},steel);
        label(target,sign,sx+9,lift.top-91,13,docked?mint:amber,true);
        if(debug_) {
            panel(target,{b.x,b.y,96,12},sf::Color::Transparent,sf::Color::Yellow);
            label(target,"Y "+std::to_string(int(b.y))+"  WAIT "+std::to_string(lift.wait),
                  b.x,b.y+14,12,mint);
        }
    }
    for(std::size_t i=0;i<map.terminals().size();++i) {
        const auto p=map.terminals()[i];
        const auto color=w.activated(i)?mint:amber;
        panel(target,{p.x+7,p.y,18,32},steel,color);
        panel(target,{p.x-3,p.y-25,38,30},sf::Color(13,25,36),color);
        for(int j=0;j<3;++j) panel(target,{p.x+3,p.y-19+j*7.f,23.f-j*4,2},color);
        label(target,w.activated(i)?"OFFLINE":w.nearbyTerminal()==i?"[E] Activate terminal":"[E] TERMINAL",
              p.x-47,p.y-78,15,color,true);
    }
    if(map.door()) {
        const auto p=*map.door();
        if(!map.unlocked()) {
            panel(target,{p.x,p.y-96,32,128},steel,red);
            for(int i=0;i<4;++i)
                anchored(target,terrain_,terrainFrame(4),p.x+16,p.y+32-32*i,0.0625f);
            panel(target,{p.x+13,p.y-96,6,128},red);
        }
        label(target,map.unlocked()?"OPEN":"LOCKED",p.x-12,p.y-124,14,map.unlocked()?mint:red,true);
    }
    auto discharge=[&](Rect box,bool active,bool warning,const char* name) {
        const auto color=active?red:warning?amber:mint;
        panel(target,{box.x,box.y,box.width,box.height},
            sf::Color(color.r,color.g,color.b,active?130:24),color);
        anchored(target,objects_,propFrames[1],box.x+box.width/2,box.y+box.height,0.046f);
        if(active || warning) {
            for(int i=0;i<5;++i) {
                const float height=active?88.f:14.f+6*std::sin(seconds_*7+i);
                panel(target,{box.x+3+i*box.width/5,box.y+box.height-height,3,height},
                      sf::Color(255,220,178,190));
            }
        }
        label(target,std::string(name)+(active?" LIVE":warning?" WAIT":" SAFE"),
              box.x-32,box.y-23,13,color,true);
    };
    for (const auto& arc:w.machines().arcs) {
        if (!visible(arc.x,arc.y)) continue;
        const auto phase=w.machines().arcPhase(arc);
        const bool live=phase==Phase::Active, warning=phase==Phase::Warning;
        discharge(arc,live,warning,"ARC");
        const auto color=live?red:warning?amber:mint;
        panel(target,{arc.x-4,arc.y-6,40,6},steel,color);
        if (live || warning) halo(target,arc.x+16,arc.y+48,54,color,live?84:41);
    }
    if(w.machines().steam) {
        const auto phase=w.machines().steamPhase();
        discharge(*w.machines().steam,phase==Phase::Active,phase==Phase::Warning,"VENT");
    }
    if(map.core()) {
        const auto p=*map.core();
        const auto state=w.coreState();
        const bool off=state==CoreState::Disabled;
        anchored(target,security_,{0,512,545,496},p.x+16,p.y-16,0.148f,false,
                 off?sf::Color(85,110,120):sf::Color::White);
        if(!off) discharge(w.coreField(),state==CoreState::Active,state==CoreState::Warning,"CORE");
        label(target,off?"GUARDIAN OFFLINE":w.online()?"GUARDIAN  /  ONE LINK":"GUARDIAN  /  TWO LINKS",
              p.x-83,p.y-126,13,off?mint:red,true);
    }
}
void LaboratoryVisuals::equipment(sf::RenderTarget& target,const World& world) const {
    const auto& m=world.machines();
    const sf::Color steel(46,61,68), edge(170,208,213), mint(116,247,203);
    if (m.platform && visible(m.platform->box.x,m.platform->box.y)) {
        const auto& d=m.platform->box;
        panel(target,{d.x,d.y,d.width,d.height},steel,edge);
        for(int i=0;i<3;++i) {
            anchored(target,terrain_,terrainFrame(1),d.x+16+32*i,d.y+12,0.06f);
            panel(target,{d.x+5+32*i,d.y,22,2},mint);
        }
    }
    if (m.obstacle && visible(m.obstacle->box.x,m.obstacle->box.y)) {
        const auto& r=*m.obstacle;
        const auto& b=r.box;
        panel(target,{r.left,b.y+b.height-3,r.right-r.left+b.width,3},steel,edge);
        panel(target,{b.x,b.y,b.width,b.height},sf::Color(93,36,32),sf::Color(255,96,65));
        anchored(target,objects_,propFrames[1],b.x+12,b.y+b.height-2,0.034f,r.speed<0);
        label(target,r.speed>0?">>":"<<",b.x+3,b.y,13,sf::Color(255,201,116),true);
    }
    if (m.barrier && visible(m.barrier->x,m.barrier->y)) {
        const auto& b=*m.barrier;
        const bool active=m.phase()==Phase::Active, warning=m.phase()==Phase::Warning;
        const auto color=active?sf::Color(255,77,64):warning?sf::Color(255,195,72):mint;
        panel(target,{b.x,b.y,b.width,b.height},sf::Color(color.r,color.g,color.b,active?90:12),color);
        for(float y:{b.y,b.y+88}) {
            panel(target,{b.x,y,32,8},steel,edge);
            panel(target,{b.x+5,y+2,22,4},color);
        }
        if(active || warning) {
            sf::VertexArray arc(sf::LineStrip,11);
            for(int i=0;i<11;++i) {
                arc[i].position={b.x+16+(i%2?8.f:-8.f),b.y+8+i*8.f};
                arc[i].color=color;
            }
            target.draw(arc);
        }
        label(target,active?"LIVE":warning?"! WAIT":m.phase()==Phase::Cooling?"COOL":"PASS",
              b.x-4,b.y-23,13,color,true);
    }
    for(std::size_t i=0;i<world.map().repairs().size();++i) {
        if(!world.repairActive(i)) continue;
        const auto p=world.map().repairs()[i];
        if (!visible(p.x,p.y)) continue;
        panel(target,{p.x+9,p.y+3,14,8},steel,edge);
        panel(target,{p.x,p.y+8,32,23},steel,mint);
        panel(target,{p.x+7,p.y+17,18,5},mint);
        panel(target,{p.x+14,p.y+11,5,17},mint);
    }
    const auto& a=world.abilities();
    if(a.pulseCooldown>270) {
        const float radius=reducedMotion_?140.f:(301-a.pulseCooldown)*140.f/30;
        sf::CircleShape ring(radius,72);
        ring.setPosition(a.origin.x-radius,a.origin.y-radius);
        ring.setFillColor(sf::Color(99,206,255,20));
        ring.setOutlineThickness(2);
        ring.setOutlineColor(sf::Color(140,222,255,205));
        target.draw(ring);
    }
    const auto& p=world.player();
    if(a.dashTicks && !reducedMotion_) {
        for(int i=1;i<=3;++i)
            panel(target,{p.x()+28+(a.direction<0?0.f:-18.f*i),p.y()+17+8.f*i,18.f*i,2},
                  sf::Color(146,221,255,195));
    }
    if(debug_) {
        auto bounds=[&](Rect b) {
            panel(target,{b.x,b.y,b.width,b.height},sf::Color::Transparent,sf::Color::Yellow);
        };
        bounds(p.bounds());
        for(auto h:world.map().hazards()) bounds({h.x,h.y,32,32});
        if(m.obstacle) bounds(m.obstacle->box);
        if(m.platform) bounds(m.platform->box);
        for(const auto& arc:m.arcs) bounds(arc);
        if(m.barrier) bounds(*m.barrier);
        for(auto e:enemies_) {
            bounds(e.body);
            if(e.kind=='U') bounds(e.field);
            if(e.kind=='D') bounds({e.x+12-215,e.y+11-158,430,316});
            else bounds({e.x+12-(e.direction<0?185.f:0.f),e.y+11-78,185,156});
            static constexpr const char* names[]={"PATROL","ALERT","PURSUE","SEARCH","RETURN","OFF"};
            label(target,names[static_cast<int>(e.state)],e.x-18,e.y-55,13,mint,true);
        }
    }
}
void LaboratoryVisuals::objects(sf::RenderTarget& target,const World& world) const {
    const TileMap& map=world.map();
    devices(target,world);
    for (const Point& p:map.hazards()) {
        if (!visible(p.x,p.y)) continue;
        // The full collision tile is outlined; the compact machinery sprite is decorative.
        panel(target,{p.x,p.y,32,32},sf::Color(105,18,19,62),sf::Color(248,78,67,235));
        panel(target,{p.x+2,p.y+3,3,26},sf::Color(255,85,70,235));
        panel(target,{p.x+27,p.y+3,3,26},sf::Color(255,85,70,235));
        if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
            halo(target,p.x+16,p.y+16,29,sf::Color(255,70,55),45);
        anchored(target,objects_,propFrames[1],p.x+16,p.y+32,0.045f);
    }
    for (std::size_t i=0;i<map.energy().size();++i) {
        if (!world.pickupActive(i)) continue;
        const Point& p=map.energy()[i];
        if (!visible(p.x,p.y)) continue;
        const float pulse=reducedMotion_?0.0f:std::sin(seconds_*2.3f+static_cast<float>(i));
        if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
            halo(target,p.x+16,p.y+16,25+2*pulse,sf::Color(255,190,91),45);
        anchored(target,objects_,propFrames[0],p.x+16,p.y+32+2*pulse,
                 0.060f+0.002f*pulse);
    }
    for (std::size_t i=0;i<map.rescues().size();++i) {
        const Point& p=map.rescues()[i];
        if (!visible(p.x,p.y)) continue;
        const SurvivorState state=world.survivorState(i);
        if (state==SurvivorState::Rescued) continue;
        const float t=world.survivorElapsed(i);
        const unsigned frame=state==SurvivorState::Captive ? (static_cast<unsigned>(seconds_)%4==3 ? 1 : 0)
            : t<0.18f ? 1 : t<0.4f ? 2 : t<0.56f ? 3 : t<0.74f ? 4 : 5;
        if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
            halo(target,p.x+16,p.y+14,25,
                 state!=SurvivorState::Captive?sf::Color(95,216,195):sf::Color(233,75,68),28);
        anchored(target,restrained_,{static_cast<int>(frame%3)*512,
                 static_cast<int>(frame/3)*512,512,512},p.x+16,p.y+32,0.125f);
        if (state!=SurvivorState::Captive) {
            label(target,"RESCUED +500",p.x-36,p.y-82,14,sf::Color(157,247,217),true);
            if (t>0.55f) {
                const float width=4+48*(1-t)/0.45f;
                panel(target,{p.x+16-width/2,p.y-58,width,90},
                      sf::Color(91,226,209,77),sf::Color(155,242,227,175));
                panel(target,{p.x-10,p.y+30-180*(t-0.55f),52,2},sf::Color(193,255,245));
            }
        }
    }
    for (const auto& e:enemies_) {
        if (!visible(e.x,e.y,200)) continue;
        if(e.kind=='M') anchored(target,enemy_,enemyFrame,e.x+12,e.y+28,0.039f,e.direction<0);
        else {
            const bool drone=e.kind=='D', scanner=e.kind=='U', off=e.state==HoundState::Disabled;
            const sf::IntRect source=drone?sf::IntRect(0,44,498,376):
                scanner?sf::IntRect(1056,54,470,426):sf::IntRect(562,14,448,467);
            const float bob=off || reducedMotion_ || scanner ? 0.f : 1.6f*std::sin(seconds_*14);
            anchored(target,security_,source,e.x+e.body.width/2,e.y+e.body.height+bob,
                drone?0.117f:scanner?0.12f:0.137f,e.direction<0,
                off?sf::Color(126,152,173):sf::Color::White);
            if (drone && !off)
                halo(target,e.x+12-e.direction*19,e.y+15,13+bob,sf::Color(63,206,255),175);
            if(scanner && !off) {
                const bool live=e.state==HoundState::Pursue, warn=e.state==HoundState::Suspicious;
                const auto b=e.field;
                if(live || warn) {
                    panel(target,{b.x,b.y,b.width,b.height},
                          live?sf::Color(255,39,68,132):sf::Color(255,181,31,49),
                          live?sf::Color::Red:sf::Color::Yellow);
                    label(target,live?"DISCHARGE":"! SCANNING",b.x,b.y-24,14,sf::Color::White,true);
                }
                sf::RectangleShape ray({62,2});
                ray.setPosition(e.x+12,e.y-4);
                ray.setRotation((e.direction<0?180.f:0.f)+(reducedMotion_?0.f:18*std::sin(seconds_*3)));
                ray.setFillColor(sf::Color(243,104,122,175));
                target.draw(ray);
            }
        }
        if(e.state==HoundState::Disabled) {
            panel(target,{e.x-2,e.y+6,28,5},sf::Color(129,212,247));
            label(target,"OFFLINE",e.x-17,e.y-23,12,sf::Color(158,223,255),true);
            continue;
        }
        const float sensorX=e.x+(e.direction<0 ? 5.0f : 23.0f);
        const bool alert=e.state==HoundState::Pursue;
        const bool investigate=e.state==HoundState::Suspicious || e.state==HoundState::Search;
        const sf::Color sensorColor=alert?sf::Color(255,49,52):
                                    investigate?sf::Color(255,190,68):sf::Color(211,78,68);
        if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
            halo(target,sensorX,e.y+9,20,sensorColor,alert?80:48);
        sf::CircleShape sensor(3.0f,12);
        sensor.setFillColor(sensorColor);sensor.setPosition(sensorX-3,e.y+6);
        target.draw(sensor,sf::BlendAdd);
        if(alert || investigate)
            label(target,alert?"!":"?",e.x+7,e.y-24,18,sensorColor,true);
    }
    if (map.exit()) {
        const Point& p=*map.exit();
        const bool open=world.ready();
        if (scene_.bloom() && scene_.quality()!=GraphicsQuality::Low)
            halo(target,p.x+16,p.y-5,42,
                 open?sf::Color(111,237,188):sf::Color(237,87,75),42);
        anchored(target,objects_,propFrames[2],p.x+16,p.y+32,0.101f,false,
                 open?sf::Color(176,242,217):sf::Color::White);
        label(target,open?"EVAC READY":"SEALED",p.x-26,p.y-65,14,
              open?sf::Color(150,241,209):sf::Color(244,163,155),true);
    }
}
void LaboratoryVisuals::particles(sf::RenderTarget& target) const {
    if (reducedMotion_ || !particles_.size()) return;
    // Batch the hexagonal sparks so landing adds a single draw call.
    std::array<sf::Vertex,ParticleSystem::capacity*12> batch;
    static constexpr float dx[]={2,4,4,2,0,0};
    static constexpr float dy[]={0,1,3,4,3,1};
    std::size_t used=0;
    const unsigned stride=scene_.quality()==GraphicsQuality::Low ? 2 : 1;
    for (std::size_t i=0;i<particles_.size();i+=stride) {
        const Particle& p=particles_.at(i);
        const float fraction=std::clamp(p.life/p.maximumLife,0.0f,1.0f);
        const sf::Color color(p.red,p.green,p.blue,static_cast<sf::Uint8>(fraction*190.f));
        for (int j : {0,1,2, 0,2,3, 0,3,4, 0,4,5})
            batch[used++]=sf::Vertex({p.x+dx[j],p.y+dy[j]},color);
    }
    target.draw(batch.data(),used,sf::Triangles,sf::BlendAdd);
}
void LaboratoryVisuals::label(sf::RenderTarget& target,const std::string& value,
                              float x,float y,unsigned size,sf::Color color,bool bold) const {
    sf::Text text(value,font_,size);
    text.setPosition(x,y);text.setFillColor(color);
    if (bold) text.setStyle(sf::Text::Bold);
    target.draw(text);
}
void LaboratoryVisuals::hud(sf::RenderWindow& window,const MissionSession& session) const {
    window.setView(displayView(window));
    panel(window,{12,10,404,66},sf::Color(12,20,25,224),sf::Color(80,101,106,175));
    panel(window,{12,10,4,66},sf::Color(169,65,70));
    label(window,"0"+std::to_string(session.levelIndex()+1)+"  /  "+session.levelName(),28,14,21,sf::Color(231,236,231),true);
    label(window,std::string(session.world().ready()?"REACH EXIT":session.world().rescued()==session.world().map().rescues().size()?"ACTIVATE TERMINALS":"RESCUE ALL UNITS")+"   /   "+std::to_string(session.totals().score())+" PTS",29,45,14,sf::Color(161,183,185));
    panel(window,{490,10,418,66},sf::Color(12,20,25,224),sf::Color(80,101,106,175));
    const World& w=session.world();
    if (!w.abilities().denied && !w.repairFlash() && sector_!=Sector::Laboratory && w.map().exit()) {
        const float height=w.player().y()+72-w.map().exit()->y-32;
        if (height<270) {
            const bool roof=height<90;
            panel(window,{482,113,316,28},sf::Color(6,23,34,230));
            label(window,roof?"ROOF    /    EVACUATION   >":"<   RETURN DECK    /    RESCUE",
                  506,117,15,sf::Color(129,241,219),true);
        }
    }
    if(!w.map().terminals().empty()) {
        label(window,"LINKS OFFLINE  "+std::to_string(w.online())+" / "+
            std::to_string(w.map().terminals().size()),997,98,14,sf::Color(159,229,219),true);
    }
    if(!debug_ && w.stats().ticks<270 && session.state()==MissionState::Playing) {
        const char* intro=sector_==Sector::Factory ? "FACTORY  /  Ride the lift. Use E to isolate the assembly line." :
            sector_==Sector::Control ? "CONTROL  /  Shut down both guardian links. Evacuate the last units." :
            "LAB  /  Security malfunction. Recover the service units and trace the fault.";
        panel(window,{305,163,670,40},sf::Color(12,20,25,221));
        label(window,intro,322,171,17,sf::Color(213,234,235),true);
    }
    const auto& a=w.abilities();
    auto ready=[](int ticks) { return ticks ? std::to_string((ticks+59)/60)+"s" : std::string("READY"); };
    label(window,"SHIFT  "+ready(a.dashCooldown)+"       F  "+ready(a.pulseCooldown),530,83,14,sf::Color(190,226,240),true);
    if (a.denied || w.repairFlash())
        label(window,a.denied?"LOW ENERGY":"REPAIR KIT  +25",550,111,16,sf::Color(255,222,158),true);
    if (debug_) {
        const auto f=frames_.last();
        const auto tails=frames_.tails();
        char line[256];
        panel(window,{12,147,776,76},sf::Color(6,15,23,235));
        std::snprintf(line,sizeof line,"FPS %.1f   AVG %.1f    Frame %.2f   Peak %.2f   P95 %.2f   P99 %.2f ms",
            f.ms>0 ? 1000.0/f.ms : 0.0,frames_.averageFps(),f.ms,frames_.peak(),tails[0],tails[1]);
        label(window,line,24,150,15,sf::Color(123,243,209),true);
        std::snprintf(line,sizeof line,"CPU ms   Sim %.2f   Audio %.2f   Submit %.2f   Present %.2f    Steps %u    Particles %u",
            f.simulation,f.audio,f.submission,f.present,f.updates,f.particles);
        label(window,line,24,173,15,sf::Color::White);
        std::snprintf(line,sizeof line,"60 Hz   Seed %u   XY %.0f,%.0f   VY %.1f   Camera %.0f,%.0f    F12 CSV  %s",
            unsigned(w.machines().seed),w.player().x(),w.player().y(),w.player().velocityY(),
            camera_.position(),verticalCamera_.position(),exportStatus_);
        label(window,line,24,196,15,sf::Color::Yellow);
    }
    label(window,"HULL",505,15,14,sf::Color(179,190,189));
    for (int i=0;i<3;++i) {
        const float x=548.0f+i*27.0f;
        panel(window,{x,17,21,19},i<w.health()?sf::Color(178,67,73):sf::Color(48,59,64),
              sf::Color(133,141,137,115));
        panel(window,{x+4,20,9,3},i<w.health()?sf::Color(242,160,151):sf::Color(73,83,86));
    }
    label(window,"POWER",674,15,14,sf::Color(179,190,189));
    for (int i=0;i<10;++i)
        panel(window,{674.0f+i*17.0f,48,13,10},i*10<w.energy()?sf::Color(197,155,85):sf::Color(51,61,65));
    label(window,std::to_string(w.energy())+"%",850,42,15,sf::Color(236,211,156),true);
    panel(window,{982,10,284,66},sf::Color(12,20,25,224),sf::Color(80,101,106,175));
    label(window,"RESCUE",997,14,14,sf::Color(183,198,197));
    label(window,std::to_string(w.rescued())+" / "+std::to_string(w.map().rescues().size()),997,38,22,sf::Color(223,231,223),true);
    label(window,w.ready()?"EXIT READY":"SIGNAL ACTIVE",1092,40,14,
          w.ready()?sf::Color(122,205,168):sf::Color(228,164,145));
    label(window,scene_.quality()==GraphicsQuality::High?"HIGH":
          scene_.quality()==GraphicsQuality::Medium?"MED":"LOW",1160,79,12,
          sf::Color(159,169,169));
    label(window,"F3/4 B " + std::to_string(static_cast<int>(scene_.brightness()*100))+
          "%   F5/6 A " + std::to_string(static_cast<int>(scene_.ambient()*100))+
          "%   F7 GLOW " + (scene_.bloom()?"ON":"OFF"),
          24,82,12,sf::Color(202,211,209));
}
void LaboratoryVisuals::briefing(sf::RenderWindow& window,bool instructions,sf::Color accent) const {
    const sf::Color white(239,250,250),muted(163,195,207),ink(8,21,30);
    label(window,"EMERGENCY RESPONSE    /    03 SECTORS",466,134,16,accent,true);
    label(window,instructions?"Mission briefing":"RoboRescue",464,159,50,white,true);
    if (instructions) {
        const char* keys[]={"A / D or arrows","Space","Shift   /   F","E","P   /   R   /   M","F2   /   F8"};
        const char* actions[]={"Move left or right","Jump or board a stopped lift",
            "Dash (20 power) or EMP (25 power)","Activate a nearby terminal",
            "Pause, retry sector or return to menu","Reduced motion or diagnostics"};
        for(int i=0;i<6;++i) {
            const float y=237+39.f*i;
            panel(window,{466,y,630,36},sf::Color(19,44,55));
            label(window,keys[i],481,y+6,17,accent,true);
            label(window,actions[i],682,y+6,17,white);
        }
        label(window,"Touch each unit to rescue it. Cross electrical gates on SAFE.",467,482,17,muted);
    } else {
        label(window,"Rescue nine stranded robots and shut down central security.",467,231,20,white);
        const char* names[]={"Laboratory","Factory","Control Center"};
        const char* details[]={"2 units","3 units   /   1 terminal","4 units   /   2 terminals"};
        for(int i=0;i<3;++i) {
            const float y=284+54.f*i;
            panel(window,{466,y,630,49},sf::Color(19,44,55));
            label(window,"0"+std::to_string(i+1),481,y+11,19,accent,true);
            label(window,names[i],540,y+11,19,white,true);
            label(window,details[i],857,y+13,16,muted);
        }
        const char* quality=scene_.quality()==GraphicsQuality::High?"HIGH":
            scene_.quality()==GraphicsQuality::Medium?"MEDIUM":"LOW";
        label(window,std::string("F1  Graphics  /  ")+quality+"       F9  Mute       F10 / F11  Volume    [ ]  Music",
              467,466,16,muted,true);
    }
    panel(window,{466,528,260,54},accent);
    label(window,"ENTER    Deploy",490,542,20,ink,true);
    if (instructions) label(window,"BACKSPACE    Menu",880,544,18,white,true);
    else {
        label(window,"I    Briefing",774,544,18,white,true);
        label(window,"Q    Exit",995,544,18,muted,true);
    }
}

void LaboratoryVisuals::screen(sf::RenderWindow& window,const MissionSession& session) const {
    window.setView(displayView(window));
    const auto state=session.state();
    if (state==MissionState::Playing) return;
    const bool intro=state==MissionState::Menu || state==MissionState::Instructions;
    const bool victory=state==MissionState::Victory;
    const bool failed=state==MissionState::Failed;
    const bool paused=state==MissionState::Paused;
    panel(window,{0,0,1280,720},sf::Color(4,10,15,155));
    const auto stats=session.totals();
    const sf::Color ink(8,21,30), white(239,250,250), muted(163,195,207);
    const sf::Color accent=failed ? sf::Color(255,121,112) : paused ? sf::Color(255,203,109) :
        intro ? sf::Color(112,224,241) : victory ? sf::Color(94,243,198) : sf::Color(122,210,255);
    panel(window,{138,94,1004,532},sf::Color(5,14,24,244),sf::Color(75,119,134));
    panel(window,{139,95,1002,4},accent);
    panel(window,{139,99,286,526},sf::Color(16,41,54));
    // A profile of the actual rescue unit anchors the cumulative mission summary.
    for(int i=0;i<10;++i)
        panel(window,{159,174+i*36.f,246,1},sf::Color(69,125,137,60));
    halo(window,282,336,185,accent,78);
    const auto frame=laboratoryPlayerFrames[0];
    anchored(window,player_,{frame.left,frame.top,frame.width,frame.height},282,467,.60f);
    panel(window,{186,472,192,2},accent);
    label(window,"ROBORESCUE",202,135,22,white,true);
    if (intro || paused) {
        label(window,fullscreen_ ? "V    /    FULLSCREEN" : "V    /    WINDOWED",
              190,588,16,accent,true);
        label(window,"ALT + ENTER    Switch display",468,597,14,muted);
    }
    if (intro) {
        label(window,"RESCUE UNIT",220,509,17,muted,true);
        label(window,"ONLINE",232,538,25,accent,true);
        if (session.practice()) {
            label(window,"PLATFORM DRILL",466,163,38,white,true);
            label(window,session.levelName(),468,234,21,accent,true);
            label(window,"Hold D and tap Space near each edge.",468,310,22,white);
            label(window,"Rescue the unit and reach the exit.",468,350,22,white);
            label(window,"ENTER   Start       R   Retry       ESC   Quit",468,520,20,accent,true);
            return;
        }
        briefing(window,state==MissionState::Instructions,accent);
        return;
    }
    label(window,"UNITS RESCUED",214,507,16,muted,true);
    label(window,std::to_string(stats.rescues),267,525,48,accent,true);

    label(window,"SECTOR  0"+std::to_string(session.levelIndex()+1)+"    /    "+session.levelName(),
          466,134,16,accent,true);
    label(window,failed?"Signal lost":paused?"Mission paused":victory?"Evacuation complete":"Sector secured",464,164,44,white,true);
    panel(window,{466,238,630,104},sf::Color(19,44,55));
    label(window,"TOTAL SCORE",489,249,14,muted,true);
    label(window,std::to_string(stats.score()),487,267,48,accent,true);
    const unsigned seconds=stats.ticks/60;
    const auto time=std::to_string(seconds/60)+(seconds%60<10?":0":":")+std::to_string(seconds%60);
    label(window,"MISSION TIME",863,249,14,muted,true);
    label(window,time,861,270,40,white,true);
    const char* names[]={"CELLS","REPAIRS","DAMAGE","DASH","EMP"};
    const unsigned values[]={stats.cells,stats.repairs,stats.damage,stats.dashes,stats.pulses};
    for(int i=0;i<5;++i) {
        const float x=475+129.f*i;
        label(window,names[i],x,371,14,muted,true);
        label(window,std::to_string(values[i]),x,395,29,white,true);
    }
    label(window,"Obstacles cleared    "+std::to_string(stats.cleared),476,431,16,accent,true);
    panel(window,{466,456,630,1},sf::Color(62,95,111));
    for(std::size_t i=0;i<3;++i)
        panel(window,{466+212.f*i,479,206,5},i<stats.levels?accent:sf::Color(43,70,85));
    panel(window,{466,528,260,54},accent);
    label(window,failed?"R    Retry sector":paused?"P    Resume":victory?"ENTER    Replay":"ENTER    Next sector",490,542,20,ink,true);
    if(!victory && !failed) label(window,"R    Retry",775,544,18,muted,true);
    label(window,"M    Main menu",943,544,18,white,true);
}
void LaboratoryVisuals::render(sf::RenderWindow& window,const MissionSession& session,bool facingLeft) {
    const float cameraX=camera_.position(),cameraY=verticalCamera_.position();
    const TileMap& map=session.world().map();
    sf::RenderTarget& backdrop=scene_.begin(window);
    background(backdrop,cameraX,cameraY);
    session.world().snapshotEnemies(enemies_);
    auto& lights=lights_;
    lights.clear();
    if (scene_.compositing() || (scene_.quality()==GraphicsQuality::High && scene_.bloom())) {
        lights.reserve(map.energy().size()+map.hazards().size()+map.enemies().size()+3);
        auto screenPoint=[&](float x,float y) {
            return sf::Vector2f{(x-cameraX)*zoom,(y-cameraY)*zoom};
        };
        const Player& p=session.world().player();
        const auto visor=screenPoint(p.x()+28,p.y()+34);
        lights.push_back({visor.x,visor.y,150,0.30f,sf::Color(116,197,226)});
        for (std::size_t i=0;i<map.energy().size();++i)
            if (session.world().pickupActive(i)) {
                const Point& e=map.energy()[i];
                if (!visible(e.x,e.y)) continue;
                const auto at=screenPoint(e.x+16,e.y+16);
                lights.push_back({at.x,at.y,90,0.28f,sf::Color(255,188,95)});
            }
        for (const Point& e:map.hazards()) {
            if (!visible(e.x,e.y)) continue;
            const auto at=screenPoint(e.x+16,e.y+16);
            lights.push_back({at.x,at.y,65,0.18f,sf::Color(240,75,72)});
        }
        for (const auto& e:enemies_) {
            if (!visible(e.x,e.y,200)) continue;
            if(e.state==HoundState::Disabled) continue;
            const auto at=screenPoint(e.x+12,e.y+9);
            lights.push_back({at.x,at.y,65,0.20f,sf::Color(255,62,60)});
        }
        if (map.exit() && visible(map.exit()->x,map.exit()->y)) {
            const Point& e=*map.exit();const auto at=screenPoint(e.x+16,e.y-2);
            lights.push_back({at.x,at.y,115,0.30f,
                              session.world().ready()?
                              sf::Color(126,222,188):sf::Color(218,87,86)});
        }
    }
    scene_.finish(window,lights);
    if (session.state()==MissionState::Playing) {
        window.setView(displayView(window,{cameraX,cameraY,viewWidth,viewHeight}));
        sf::RenderStates tiles;tiles.texture=&terrain_.texture;
        window.draw(supportVertices_);
        window.draw(terrainVertices_,tiles);
        window.draw(terrainHighlights_);
        equipment(window,session.world());
        objects(window,session.world());
        actor(window,session.world(),facingLeft);
        particles(window);
    }
    scene_.applyBrightness(window);
    if (session.state()==MissionState::Playing) hud(window,session);
    screen(window,session);
}
}
