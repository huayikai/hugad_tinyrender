#include "raster/bezier.h"
#include <utility>

namespace raster::bezier {
vec3 curve(Points points, double t) {
    // de Casteljau 逐轮缩短有效前缀，按值传入的副本就是工作区。
    for (std::size_t n = points.size(); n > 1; --n)
        for (std::size_t i = 0; i + 1 < n; ++i)
            points[i] = (1 - t) * points[i] + t * points[i + 1];
    return points.empty() ? vec3{} : points.front();
}

vec3 derivative(const Points& points, double t) {
    if (points.size() < 2) return {};
    Points differences(points.size() - 1);
    for (std::size_t i = 0; i < differences.size(); ++i)
        differences[i] = double(differences.size()) * (points[i + 1] - points[i]);
    return curve(std::move(differences), t);
}

vec3 join_handle(vec3 previous, vec3 joint) {
    // 相邻两段同阶、参数跨度相等时，镜像手柄保证接点的一阶导一致。
    return 2 * joint - previous;
}

vec3 surface(const Patch& patch, double u, double v) {
    Points rows;
    for (const auto& row : patch) rows.push_back(curve(Points(row.begin(), row.end()), u));
    return curve(std::move(rows), v);
}
} // namespace raster::bezier
