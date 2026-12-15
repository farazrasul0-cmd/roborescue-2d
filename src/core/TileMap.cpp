#include "roborescue/TileMap.hpp"
#include "roborescue/Config.hpp"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>

namespace roborescue {
bool intersects(const Rect& a, const Rect& b) noexcept {
    return a.x < b.x + b.width && a.x + a.width > b.x &&
           a.y < b.y + b.height && a.y + a.height > b.y;
}

TileMap TileMap::fromFile(const std::string& path) {
    std::ifstream stream(path);
    if (!stream) throw std::runtime_error("Cannot open map: " + path);
    std::ostringstream buffer;
    buffer << stream.rdbuf();
    return fromText(buffer.str());
}

TileMap TileMap::fromText(const std::string& text) {
    TileMap map;
    std::istringstream stream(text);
    std::string row;
    int spawns = 0;
    while (std::getline(stream, row)) {
        if (!row.empty() && row.back() == '\r') row.pop_back();
        if (row.empty()) throw std::runtime_error("Empty map row");
        if (map.rows_.empty()) map.width_ = static_cast<int>(row.size());
        if (static_cast<int>(row.size()) != map.width_) throw std::runtime_error("Inconsistent map width");
        const int y = map.height();
        for (int x = 0; x < map.width_; ++x) {
            const char symbol = row[static_cast<std::size_t>(x)];
            const float px = static_cast<float>(x * config::tileSize);
            const float py = static_cast<float>(y * config::tileSize);
            switch (symbol) {
            case '.': case '#': break;
            case 'X':
                if (map.exit_) throw std::runtime_error("Map has multiple exits");
                map.exit_ = {px, py};
                break;
            case 'H': map.repairs_.push_back({px,py}); break;
            case 'O': case 'L': case 'B': {
                auto& slot = symbol=='O' ? map.obstacle_ : symbol=='L' ? map.platform_ : map.barrier_;
                if (slot) throw std::runtime_error("Duplicate machine marker");
                slot = {px,py};
                break;
            }
            case 'R': map.rescues_.push_back({px, py}); break;
            case 'Z': map.arcs_.push_back({px,py}); break;
            case 'W': case 'V': map.lifts_.push_back({px,py}); break;
            case 'T': map.terminals_.push_back({px,py}); break;
            case '|': case 'G': case 'S': {
                auto& slot=symbol=='|' ? map.door_ : symbol=='G' ? map.core_ : map.steam_;
                if (slot) throw std::runtime_error("Duplicate security device");
                slot={px,py};
                break;
            }
            case 'D': case 'A': case 'U':
            case 'M': map.enemies_.push_back({px, py}); break;
            case 'P': map.spawn_ = {px, py + config::tileSize - config::playerHeight}; ++spawns; break;
            case '!': map.hazards_.push_back({px, py}); break;
            case 'E': map.energy_.push_back({px, py}); break;
            default: throw std::runtime_error("Unsupported map symbol");
            }
        }
        map.rows_.push_back(std::move(row));
    }
    if (map.rows_.empty()) throw std::runtime_error("Empty map");
    if (spawns != 1) throw std::runtime_error("Map must contain exactly one spawn");
    if (map.width_ * config::tileSize < static_cast<int>(config::playerWidth) ||
        map.height() * config::tileSize < static_cast<int>(config::playerHeight))
        throw std::runtime_error("Map too small for player");
    if (map.spawn_.x + config::playerWidth > map.pixelWidth() || map.spawn_.y < 0.0f ||
        map.spawn_.y + config::playerHeight > map.pixelHeight() ||
        map.intersectsSolid({map.spawn_.x, map.spawn_.y, config::playerWidth, config::playerHeight}))
        throw std::runtime_error("Invalid spawn location");
    return map;
}

bool TileMap::solid(int column, int row) const noexcept {
    if (column < 0 || column >= width_ || row < 0) return true;
    if (row >= height()) return false; // Falling off the map is handled by World.
    if (door_ && !open_ && column*32==door_->x && row*32<=door_->y && row*32>door_->y-128)
        return true;
    return at(column, row) == '#';
}

char TileMap::at(int column, int row) const noexcept {
    if (column < 0 || column >= width_ || row < 0 || row >= height()) return '.';
    return rows_[static_cast<std::size_t>(row)][static_cast<std::size_t>(column)];
}

float TileMap::pixelWidth() const noexcept { return static_cast<float>(width_ * config::tileSize); }
float TileMap::pixelHeight() const noexcept { return static_cast<float>(height() * config::tileSize); }

bool TileMap::intersectsSolid(const Rect& rect) const noexcept {
    const int left = static_cast<int>(std::floor(rect.x / config::tileSize));
    const int right = static_cast<int>(std::floor((rect.x + rect.width - 0.001f) / config::tileSize));
    const int top = static_cast<int>(std::floor(rect.y / config::tileSize));
    const int bottom = static_cast<int>(std::floor((rect.y + rect.height - 0.001f) / config::tileSize));
    for (int y = top; y <= bottom; ++y)
        for (int x = left; x <= right; ++x)
            if (solid(x, y)) return true;
    return false;
}
} // namespace roborescue
