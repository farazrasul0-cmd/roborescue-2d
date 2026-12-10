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
    void nextQuality() noexcept;
    [[nodiscard]] GraphicsQuality quality() const noexcept { return quality_; }
    [[nodiscard]] bool shadersReady() const noexcept { return shadersReady_; }
private:
    sf::RenderTexture scene_, lightMap_;
    sf::Shader composite_;
    GraphicsQuality quality_ = GraphicsQuality::High;
    bool targetsReady_ = false, shadersReady_ = false;
};
}
