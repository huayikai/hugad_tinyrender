#pragma once
#include "raster/rasterizer.h"

namespace raster {
struct Sample { double z = background; vec3 rgb{}; };
using Pixel = std::array<Sample, 4>;
using Shader = std::function<vec3(vec2)>;
enum class Sampling { MSAA, SSAA };

// 单像素实验采用左下角作为 origin，四个子样本位于单位格内，图元深度恒定。
unsigned coverage(const Triangle<vec2>& tri, vec2 origin);
unsigned depth_test(Pixel& pixel, unsigned mask, double z);
void draw_samples(Pixel& pixel, const Triangle<vec2>& tri, vec2 origin, double z,
                  Sampling mode, const Shader& shade);
vec3 resolve(const Pixel& pixel);
} // namespace raster
