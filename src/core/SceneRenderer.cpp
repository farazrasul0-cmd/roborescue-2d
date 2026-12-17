#include "roborescue/SceneRenderer.hpp"
#include "roborescue/DisplayView.hpp"
#include "roborescue/Config.hpp"
#include <algorithm>
#include <cmath>
#include <array>

namespace roborescue {
SceneRenderer::SceneRenderer(const std::filesystem::path& root) {
#ifdef ROBORESCUE_CUSTOM_SHADER
    targetsReady_ = sf::Texture::getMaximumSize()>=config::windowWidth &&
                    scene_.create(config::windowWidth,config::windowHeight) &&
                    lightMap_.create(config::windowWidth,config::windowHeight);
    shadersReady_ = targetsReady_ && sf::Shader::isAvailable() &&
        composite_.loadFromFile((root/"shaders/laboratory_composite.frag").string(),
                                sf::Shader::Fragment);
    if (shadersReady_) {
        composite_.setUniform("scene",sf::Shader::CurrentTexture);
        composite_.setUniform("lightMap",lightMap_.getTexture());
    }
#else
    (void)root;
#endif
}
sf::RenderTarget& SceneRenderer::begin(sf::RenderWindow& window) {
#ifdef ROBORESCUE_CUSTOM_SHADER
    if (compositing()) {
        scene_.setView(scene_.getDefaultView());
        scene_.clear(sf::Color(10,17,22));
        return scene_;
    }
#endif
    window.setView(displayView(window));
    window.clear(sf::Color::Black);
    return window;
}
void SceneRenderer::finish(sf::RenderWindow& window, const std::vector<SceneLight>& lights) {
    if (!compositing()) {
        // Tint only the scenery, then layer soft circles before the foreground.
        const float gain=std::clamp(settings_.ambient,0.f,1.f);
        sf::RectangleShape shade({1280,720});
        shade.setFillColor({5,13,25,static_cast<sf::Uint8>(255*(1-gain))});
        window.draw(shade);
        for (const auto& light:lights) {
            sf::CircleShape ring;
            for (int i=5;i>0;--i) {
                const float radius=light.radius*i/5.f;
                ring.setRadius(radius);
                ring.setPosition(light.x-radius,light.y-radius);
                auto color=light.color;
                color.a=static_cast<sf::Uint8>((7-i)*12*light.intensity);
                ring.setFillColor(color);
                window.draw(ring);
            }
        }
        return;
    }
#ifdef ROBORESCUE_CUSTOM_SHADER
    scene_.display();
    window.clear(sf::Color::Black);
    window.setView(displayView(window));
    sf::Sprite scene(scene_.getTexture());
    lightMap_.setView(lightMap_.getDefaultView());
    lightMap_.clear(sf::Color::Black);
    for (const SceneLight& light : lights) {
        std::array<sf::Vertex,34> fan;
        const float strength=std::clamp(light.intensity,0.0f,1.0f);
        fan[0].position={light.x,light.y};
        fan[0].color=sf::Color(light.color.r,light.color.g,light.color.b,
                               static_cast<sf::Uint8>(220*strength));
        for (unsigned i=0;i<=32;++i) {
            const float a=static_cast<float>(i)*6.2831853f/32.0f;
            fan[i+1].position={light.x+std::cos(a)*light.radius,
                               light.y+std::sin(a)*light.radius};
            fan[i+1].color=sf::Color(light.color.r,light.color.g,light.color.b,0);
        }
        lightMap_.draw(fan.data(),fan.size(),sf::TriangleFan,sf::BlendAdd);
    }
    lightMap_.display();
    // Only the scenery enters this shader; gameplay sprites retain their authored contrast.
    composite_.setUniform("ambientStrength",backgroundGain(settings_,quality_,shadersReady_));
    composite_.setUniform("vignetteStrength",quality_==GraphicsQuality::High ? 0.08f : 0.0f);
    sf::RenderStates states;
    states.shader=&composite_;
    window.draw(scene,states);
#endif
}
void SceneRenderer::nextQuality() noexcept {
    quality_=nextGraphicsQuality(quality_);
}
void SceneRenderer::adjustBrightness(int direction) noexcept {
    settings_.adjustBrightness(direction);
}
void SceneRenderer::adjustAmbient(int direction) noexcept {
    settings_.adjustAmbient(direction);
}
void SceneRenderer::applyBrightness(sf::RenderWindow& window) const {
    if (std::abs(settings_.brightness-1.0f)<0.001f) return;
    sf::RectangleShape veil({static_cast<float>(config::windowWidth),
                             static_cast<float>(config::windowHeight)});
    const float amount=std::abs(settings_.brightness-1.0f);
    veil.setFillColor(sf::Color(settings_.brightness<1.0f ? 0 : 255,
                                settings_.brightness<1.0f ? 0 : 255,
                                settings_.brightness<1.0f ? 0 : 255,
                                static_cast<sf::Uint8>(amount*255.0f)));
    window.setView(displayView(window));
    window.draw(veil,settings_.brightness<1.0f ? sf::BlendAlpha : sf::BlendAdd);
}
}
