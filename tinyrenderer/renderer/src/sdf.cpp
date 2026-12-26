#include "raster/sdf.h"
#include <algorithm>

namespace raster::sdf {
vec3 normal(const Field& field, vec3 p, double h) {
    if (h <= 0) return {};
    vec3 gradient{};
    // 三轴共用 1/(2h)，归一化时会抵消。
    for (int i = 0; i < 3; ++i) {
        vec3 step{};
        step[i] = h;
        gradient[i] = field(p + step) - field(p - step);
    }
    return norm(gradient) > 0 ? normalized(gradient) : vec3{};
}

double sphere(vec3 p, vec3 center, double radius) {
    return norm(p - center) - radius;
}

double box(vec3 p, vec3 center, vec3 half_size) {
    vec3 outside{}, inside{};
    for (int i = 0; i < 3; ++i) {
        double d = std::abs(p[i] - center[i]) - half_size[i];
        outside[i] = std::max(d, 0.);
        inside[i] = std::max(-d, 0.);
    }
    // 盒外要消除所有越界分量，盒内只需走到最近的面。
    return norm(outside) - std::min({inside.x, inside.y, inside.z});
}

double unite(double a, double b) { return std::min(a, b); }
double intersect(double a, double b) { return std::max(a, b); }
double subtract(double a, double b) { return std::max(a, -b); }

double smooth_min(double a, double b, double k) {
    if (k <= 0) return unite(a, b);
    double h = std::max(1 - std::abs(a - b) / k, 0.);
    return unite(a, b) - k * h * h / 4;
}
} // namespace raster::sdf
