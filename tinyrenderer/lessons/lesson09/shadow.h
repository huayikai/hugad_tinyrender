#pragma once
#include "lessons/lesson08/mapping.h"

namespace lesson09 {
using lesson05::Mat4;
using lesson03::DepthBuffer;
using lesson08::Positions;
struct Sample { int x{}, y{}; double z{}; };
vec3 world_point(const Positions& p, const vec3& weights);
bool locate(const Mat4& lightVP, const vec3& world, int width, int height, Sample& out);
double visible(const DepthBuffer& map, Sample s, double bias);
double intensity(const DepthBuffer& map, const Mat4& lightVP, const vec3& world,
                 double diffuse, double bias, decltype(&visible) filter);
double pcf(const DepthBuffer& map, Sample s, double bias);

// 默认运行示例。主任务和挑战通过回调接入同一场景。
void render(const std::string& name, decltype(&world_point) point = nullptr,
            decltype(&intensity) lighting = nullptr, decltype(&visible) filter = nullptr,
            double bias = 0.004);
inline void check(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
}
