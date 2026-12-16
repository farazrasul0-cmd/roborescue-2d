#pragma once
#include "roborescue/VisualDynamics.hpp"
#include <SFML/Graphics.hpp>
#include <filesystem>
#include <vector>

namespace roborescue {
struct SceneLight { float x, y, radius, intensity; sf::Color color; };
class SceneRenderer {
public:
    explicit SceneRenderer(const std::filesystem::path& root);
    [[nodiscard]] sf::RenderTarget& begin(sf::RenderWindow& window);
    void finish(sf::RenderWindow& window, const std::vector<SceneLight>& lights);
    bool compositing() const noexcept { return shadersReady_ && quality_!=GraphicsQuality::Low; }
    void nextQuality() noexcept;
    void adjustBrightness(int direction) noexcept;
    void adjustAmbient(int direction) noexcept;
    void toggleBloom() noexcept { settings_.toggleBloom(); }
    void applyBrightness(sf::RenderWindow& window) const;
    [[nodiscard]] GraphicsQuality quality() const noexcept { return quality_; }
    [[nodiscard]] float brightness() const noexcept { return settings_.brightness; }
    [[nodiscard]] float ambient() const noexcept { return settings_.ambient; }
    [[nodiscard]] bool bloom() const noexcept { return settings_.bloom; }
    [[nodiscard]] bool shadersReady() const noexcept { return shadersReady_; }
private:
#ifdef ROBORESCUE_CUSTOM_SHADER
    sf::RenderTexture scene_, lightMap_;
    sf::Shader composite_;
    bool targetsReady_ = false;
#endif
    GraphicsQuality quality_ = GraphicsQuality::High;
    DisplaySettings settings_;
    bool shadersReady_ = false;
};
}
