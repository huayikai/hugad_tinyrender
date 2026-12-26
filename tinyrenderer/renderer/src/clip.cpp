#include "raster/clip.h"
#include <algorithm>

namespace raster {
namespace {
// 齐次空间的六个半空间。与平面系数点乘，得到 w ± x、w ± y 或 w ± z。
constexpr vec4 planes[] = {{1, 0, 0, 1}, {-1, 0, 0, 1}, {0, 1, 0, 1},
                           {0, -1, 0, 1}, {0, 0, 1, 1}, {0, 0, -1, 1}};

ClipVertex mix(const ClipVertex& a, const ClipVertex& b, double t) {
    return {(1 - t) * a.position + t * b.position,
            (1 - t) * a.weights + t * b.weights};
}

bool same_point(const ClipVertex& a, const ClipVertex& b) {
    return norm(a.position - b.position) < 1e-9;
}
} // namespace

Polygon clip_polygon(Polygon polygon) {
    Polygon next;
    for (const vec4& plane : planes) {
        if (polygon.size() < 3) return {};
        next.clear();
        auto append = [&](const ClipVertex& v) {
            if (next.empty() || !same_point(next.back(), v)) next.push_back(v);
        };
        for (std::size_t i = 0; i < polygon.size(); ++i) {
            const auto& a = polygon[i];
            const auto& b = polygon[(i + 1) % polygon.size()];
            double da = a.position * plane, db = b.position * plane;
            if ((da >= 0) != (db >= 0)) append(mix(a, b, da / (da - db)));
            if (db >= 0) append(b);
        }
        if (next.size() > 1 && same_point(next.front(), next.back())) next.pop_back();
        polygon.swap(next);
    }
    if (polygon.size() < 3) return {};
    return polygon;
}

bool clip_segment(ClipVertex& a, ClipVertex& b) {
    double lo = 0, hi = 1;
    for (const vec4& plane : planes) {
        double da = a.position * plane, delta = b.position * plane - da;
        if (delta > 0) lo = std::max(lo, -da / delta);
        else if (delta < 0) hi = std::min(hi, -da / delta);
        else if (da < 0) return false;
        if (lo > hi) return false;
    }
    // 只有全部平面都通过才改写端点。两次插值都读原始线段。
    auto start = mix(a, b, lo);
    b = mix(a, b, hi);
    a = start;
    return true;
}
} // namespace raster
