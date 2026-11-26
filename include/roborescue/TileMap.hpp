#pragma once
#include <string>
#include <vector>

namespace roborescue {
struct Rect { float x, y, width, height; };
struct Point { float x, y; };

class TileMap {
public:
    static TileMap fromText(const std::string& text);
    static TileMap fromFile(const std::string& path);
    [[nodiscard]] bool solid(int column, int row) const noexcept;
    [[nodiscard]] bool intersectsSolid(const Rect& rect) const noexcept;
    [[nodiscard]] int width() const noexcept { return width_; }
    [[nodiscard]] int height() const noexcept { return static_cast<int>(rows_.size()); }
    [[nodiscard]] float pixelWidth() const noexcept;
    [[nodiscard]] float pixelHeight() const noexcept;
    [[nodiscard]] char at(int column, int row) const noexcept;
    [[nodiscard]] Point spawn() const noexcept { return spawn_; }
    [[nodiscard]] const std::vector<Point>& hazards() const noexcept { return hazards_; }
    [[nodiscard]] const std::vector<Point>& energy() const noexcept { return energy_; }

private:
    std::vector<std::string> rows_;
    int width_ = 0;
    Point spawn_{};
    std::vector<Point> hazards_;
    std::vector<Point> energy_;
};
[[nodiscard]] bool intersects(const Rect& a, const Rect& b) noexcept;
} // namespace roborescue
