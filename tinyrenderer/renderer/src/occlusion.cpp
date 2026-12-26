#include "raster/occlusion.h"

namespace raster {
std::optional<ShadowSample> locate(const Mat4& light_vp, vec3 world, int width, int height) {
    auto v = project(light_vp * point(world), width, height);
    if (!v || v->xy.x < 0 || v->xy.x > width - 1 || v->xy.y < 0 || v->xy.y > height - 1)
        return std::nullopt;
    return ShadowSample{int(std::round(v->xy.x)), int(std::round(v->xy.y)), v->depth};
}

double visible(const DepthBuffer& map, ShadowSample s, double bias) {
    return map.at(s.x, s.y) - s.depth > bias ? 0 : 1;
}

double pcf(const DepthBuffer& map, ShadowSample s, double bias) {
    // 先分别比较深度，再平均九次比较结果。边界只计入有效邻居。
    int count = 0;
    double sum = 0;
    for (int y = s.y - 1; y <= s.y + 1; ++y) {
        for (int x = s.x - 1; x <= s.x + 1; ++x) {
            if (!map.contains(x, y)) continue;
            sum += visible(map, {x, y, s.depth}, bias);
            ++count;
        }
    }
    return count ? sum / count : 1;
}

double visibility(const DepthBuffer& map, const Mat4& light_vp, vec3 world, double bias) {
    auto sample = locate(light_vp, world, map.width(), map.height());
    return sample ? pcf(map, *sample, bias) : 1;
}

double horizon(const DepthBuffer& z, int x, int y, Direction dir, int radius) {
    double angle = -std::numbers::pi / 2;
    if (!dir.dx && !dir.dy) return angle;
    const double center = z.at(x, y);
    for (int i = 1; ; ++i) {
        int dx = i * dir.dx, dy = i * dir.dy;
        double distance = std::hypot(dx, dy);
        if (distance > radius || !z.contains(x + dx, y + dy)) break;
        double neighbor = z.at(x + dx, y + dy);
        if (std::isfinite(neighbor))
            angle = std::max(angle, std::atan((neighbor - center) / distance));
    }
    return angle;
}

double accessibility(const DepthBuffer& z, int x, int y, int radius) {
    if (radius <= 0 || !std::isfinite(z.at(x, y))) return 1;
    constexpr Direction axes[] = {{1, 0}, {0, 1}, {1, 1}, {1, -1}};
    double blocked = 0;
    for (auto axis : axes) {
        double a = horizon(z, x, y, axis, radius);
        double b = horizon(z, x, y, {-axis.dx, -axis.dy}, radius);
        blocked += std::clamp((a + b) / std::numbers::pi, 0., 1.);
    }
    return 1 - blocked / 4;
}

Grid<double> ambient_access(const DepthBuffer& z, int radius, double threshold) {
    if (threshold < 0) throw std::invalid_argument("Negative AO threshold");
    Grid<double> raw(z.width(), z.height(), 1), filtered = raw;
    for (int y = 0; y < z.height(); ++y)
        for (int x = 0; x < z.width(); ++x)
            raw.at(x, y) = accessibility(z, x, y, radius);

    // 读完整的原图，写另一张图。用深度差剔除轮廓另一侧的样本。
    for (int y = 0; y < z.height(); ++y) {
        for (int x = 0; x < z.width(); ++x) {
            double center = z.at(x, y);
            if (!std::isfinite(center)) continue;
            double sum = 0;
            int count = 0;
            for (int j = y - 1; j <= y + 1; ++j) {
                for (int i = x - 1; i <= x + 1; ++i) {
                    if (!z.contains(i, j) || std::abs(z.at(i, j) - center) > threshold) continue;
                    sum += raw.at(i, j);
                    ++count;
                }
            }
            filtered.at(x, y) = sum / count; // 中心点总能通过
        }
    }
    return filtered;
}
} // namespace raster
