#pragma once
#include "geometry.h"
#include <algorithm>
#include <limits>
#include <optional>
#include <vector>
namespace lesson14 {
constexpr double inf = std::numeric_limits<double>::infinity();
constexpr double eps = 1e-5;
struct Ray {
    vec3 o, d;
    vec3 at(double t) const { return o + t*d; }
};
struct Sphere { vec3 center; double radius; vec3 color; };
using Scene = std::vector<Sphere>;
struct Hit { double t; int id; vec3 p, n; };
using Result = std::optional<Hit>;

Ray camera(int x, int y, int w, int h, double fovy);
std::optional<double> intersect(Ray r, const Sphere& s, double lo, double hi);
Result closest(Ray r, const Scene& scene, double lo, double hi);
bool blocked(vec3 p, vec3 n, vec3 light, const Scene& scene);
Ray bounce(Ray incoming, const Hit& hit);

// 场景代码只通过这些回调访问练习，示例可独立运行。
struct Pipeline {
    decltype(&camera) primary;
    decltype(&closest) trace;
    decltype(&blocked) shadow = nullptr;
    decltype(&bounce) mirror = nullptr;
};
void render(const char* name, Pipeline pipeline);
}
