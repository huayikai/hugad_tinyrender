#pragma once
#include "raster/buffer.h"
#include "raster/transform.h"
#include "tgaimage.h"
#include <array>
#include <functional>

namespace raster {
template<class T> using Triangle = std::array<T, 3>;
template<class T>
T interpolate(const Triangle<T>& v, vec3 weights) {
    return v[0] * weights.x + v[1] * weights.y + v[2] * weights.z;
}

double edge(vec2 a, vec2 b, vec2 p);
std::optional<vec3> barycentric(const Triangle<vec2>& tri, vec2 p);
bool covered(vec3 weights);

// 片元回调收到的是相对原三角形的透视校正权重。留空时只更新深度。
using Fragment = std::function<void(int x, int y, vec3 weights)>;
void draw_triangle(const Triangle<vec4>& clip, DepthBuffer& depth, const Fragment& shade = {});
void draw_wireframe(const Triangle<vec4>& clip, TGAImage& image, TGAColor color);
TGAImage depth_image(const DepthBuffer& depth);
} // namespace raster
