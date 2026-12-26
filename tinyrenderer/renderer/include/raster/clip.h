#pragma once
#include "geometry.h"
#include <vector>

namespace raster {
// 携带相对原三角形的权重。新顶点的 UV、法线和位置都能用同一组权重恢复。
struct ClipVertex {
    vec4 position;
    vec3 weights;
};
using Polygon = std::vector<ClipVertex>;
Polygon clip_polygon(Polygon input);
bool clip_segment(ClipVertex& a, ClipVertex& b);
} // namespace raster
