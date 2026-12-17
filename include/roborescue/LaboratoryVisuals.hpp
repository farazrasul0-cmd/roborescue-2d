#pragma once
#include "roborescue/MissionSession.hpp"
#include "roborescue/SceneRenderer.hpp"
#include "roborescue/VisualDynamics.hpp"
#include "roborescue/FrameStats.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <string>
#include <vector>

namespace roborescue {
// Keep the source coordinate system even on small software OpenGL implementations.
struct Artwork {
    sf::Texture texture;
    sf::Vector2f ratio{1.f,1.f};
};
// Campaign presentation owns only SFML resources and deterministic visual effects.
class LaboratoryVisuals {
public:
    explicit LaboratoryVisuals(const std::filesystem::path& assetRoot);
    void prepare(const TileMap& map,Sector sector);
    void reset(const World& world);
    void step(const World& world, bool moving, bool facingLeft, float dt);
    void setFullscreen(bool value) noexcept { fullscreen_=value; }
    void render(sf::RenderWindow& window, const MissionSession& session, bool facingLeft);
    void toggleDebug() noexcept { debug_=!debug_; frames_.clear(); exportStatus_=""; }
    bool compositing() const noexcept { return scene_.compositing(); }
    bool diagnostics() const noexcept { return debug_; }
    void recordFrame(FrameSample sample) noexcept;
    void exportFrames(const std::filesystem::path& path);
    void nextQuality() noexcept { scene_.nextQuality(); }
    void toggleReducedMotion() noexcept { reducedMotion_ = !reducedMotion_; }
    void adjustBrightness(int direction) noexcept { scene_.adjustBrightness(direction); }
    void adjustAmbient(int direction) noexcept { scene_.adjustAmbient(direction); }
    void toggleBloom() noexcept { scene_.toggleBloom(); }
private:
    bool fullscreen_=false;
    bool debug_=false;
    SceneRenderer scene_;
    Sector sector_=Sector::Laboratory;
    Artwork factory_,control_,security_;
    void devices(sf::RenderTarget&,const World&) const;
    void equipment(sf::RenderTarget&,const World&) const;
    Artwork plate_, machinery_, foreground_, terrain_, player_, restrained_, enemy_, objects_;
    sf::Font font_;
    sf::VertexArray terrainVertices_{sf::Quads};
    sf::VertexArray supportVertices_{sf::Quads};
    sf::VertexArray terrainHighlights_{sf::Lines};
    CameraController camera_, verticalCamera_;
    VisualAnimation animation_;
    ParticleSystem particles_;
    std::vector<bool> previousPickups_, previousRescues_;
    int previousHealth_ = 3;
    bool previousGrounded_ = true, reducedMotion_ = false;
    float seconds_ = 0;
    FrameStats frames_;
    const char* exportStatus_="";
    std::vector<SceneLight> lights_;
    std::vector<World::EnemyView> enemies_;
    bool visible(float x,float y,float radius=140) const noexcept;

    void background(sf::RenderTarget& target, float cameraX, float cameraY) const;
    void actor(sf::RenderTarget& target, const World& world, bool facingLeft) const;
    void objects(sf::RenderTarget& target, const World& world) const;
    void particles(sf::RenderTarget& target) const;
    void hud(sf::RenderWindow& window, const MissionSession& session) const;
    void briefing(sf::RenderWindow& window, bool instructions, sf::Color accent) const;
    void screen(sf::RenderWindow& window, const MissionSession& session) const;
    void label(sf::RenderTarget& target, const std::string& text,
               float x, float y, unsigned size, sf::Color color, bool bold=false) const;
};
}
