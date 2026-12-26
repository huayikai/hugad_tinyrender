#pragma once
#include "raster/buffer.h"
#include "raster/transform.h"

namespace raster {
struct ShadowSample { int x, y; double depth; };
std::optional<ShadowSample> locate(const Mat4& light_vp, vec3 world, int width, int height);
double visible(const DepthBuffer& map, ShadowSample sample, double bias);
double pcf(const DepthBuffer& map, ShadowSample sample, double bias);
double visibility(const DepthBuffer& map, const Mat4& light_vp, vec3 world, double bias);

// 下列函数要求正交相机，z 已与屏幕 xy 统一为像素单位，背景为负无穷。
struct Direction { int dx, dy; };
double horizon(const DepthBuffer& z, int x, int y, Direction dir, int radius);
double accessibility(const DepthBuffer& z, int x, int y, int radius);
Grid<double> ambient_access(const DepthBuffer& z, int radius, double threshold);
} // namespace raster
