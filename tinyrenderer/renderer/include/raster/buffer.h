#pragma once
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <vector>

namespace raster {
// 所有屏幕缓冲采用相同的行优先布局。先检查 x、y，防止 x 越界却落在下一行。
template<class T>
class Grid {
public:
    Grid(int width, int height, const T& initial = {}) : w(width), h(height) {
        if (w <= 0 || h <= 0) throw std::invalid_argument("Non-positive grid size");
        pixels.assign(static_cast<std::size_t>(w) * h, initial);
    }
    int width() const { return w; }
    int height() const { return h; }
    bool contains(int x, int y) const { return x >= 0 && y >= 0 && x < w && y < h; }
    T& at(int x, int y) { return pixels[index(x, y)]; }
    const T& at(int x, int y) const { return pixels[index(x, y)]; }
    void fill(const T& value) { std::fill(pixels.begin(), pixels.end(), value); }

private:
    std::size_t index(int x, int y) const {
        if (!contains(x, y)) throw std::out_of_range("Grid coordinates");
        return static_cast<std::size_t>(y) * w + x;
    }
    int w, h;
    std::vector<T> pixels;
};

inline constexpr double background = -std::numeric_limits<double>::infinity();

class DepthBuffer : public Grid<double> {
public:
    DepthBuffer(int w, int h) : Grid(w, h, background) {}
    void clear() { fill(background); }
    // 深度越大越近。相等时保留先画的片元。
    bool test_and_set(int x, int y, double z) {
        double& previous = at(x, y);
        if (!(z > previous)) return false;
        previous = z;
        return true;
    }
};
} // namespace raster
