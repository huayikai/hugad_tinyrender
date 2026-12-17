#pragma once
#include "lessons/lesson07/lighting.h"

namespace lesson08 {
using lesson07::TriangleUV;
using lesson07::Normals;
using lesson02::rgb;
using Positions = std::array<vec3,3>;
struct Basis {
    vec3 du{}, dv{}; // 世界坐标对 u、v 的偏导，保留长度
    bool valid = false;
};
vec3 decode(const TGAColor& c);
Basis derivatives(const Positions& p, const TriangleUV& uv);
vec3 to_world(const Basis& basis, const vec3& n, const vec3& local);
using Strength = vec3 (*)(const vec3&, double);
TGAColor shade(const TGAImage& diffuse, const TGAImage& map, const vec2& uv,
               const Basis& basis, const vec3& n, const vec3& L,
               Strength adjust = nullptr, double scale = 1);
vec3 strength(const vec3& local, double scale);
void render(const std::string& name, decltype(&derivatives) build, decltype(&shade) shader,
            Strength adjust = nullptr, double scale = 1);
}
