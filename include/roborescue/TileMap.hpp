#pragma once
#include <string>
#include <optional>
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
    [[nodiscard]] const std::vector<Point>& rescues() const noexcept { return rescues_; }
    [[nodiscard]] const std::vector<Point>& enemies() const noexcept { return enemies_; }
    const std::vector<Point>& arcs() const noexcept { return arcs_; }
    const std::vector<Point>& lifts() const noexcept { return lifts_; }
    const std::vector<Point>& terminals() const noexcept { return terminals_; }
    const std::optional<Point>& core() const noexcept { return core_; }
    const std::optional<Point>& door() const noexcept { return door_; }
    const std::optional<Point>& steam() const noexcept { return steam_; }
    void unlock(bool open) noexcept { open_=open; }
    bool unlocked() const noexcept { return open_; }
    const std::vector<Point>& repairs() const noexcept { return repairs_; }
    const std::optional<Point>& barrier() const noexcept { return barrier_; }
    const std::optional<Point>& obstacle() const noexcept { return obstacle_; }
    const std::optional<Point>& platform() const noexcept { return platform_; }
    [[nodiscard]] const std::optional<Point>& exit() const noexcept { return exit_; }

private:
    std::vector<std::string> rows_;
    int width_ = 0;
    Point spawn_{};
    std::vector<Point> hazards_;
    std::vector<Point> energy_;
    std::vector<Point> rescues_;
    std::vector<Point> enemies_;
    std::vector<Point> lifts_, arcs_, terminals_, repairs_;
    std::optional<Point> core_, door_, steam_;
    bool open_=false;
    std::optional<Point> barrier_, obstacle_, platform_, exit_;
};
[[nodiscard]] bool intersects(const Rect& a, const Rect& b) noexcept;
} // namespace roborescue
