#pragma once
#include "geometry.h"
#include <array>
#include <vector>
namespace lesson13B {
using Points=std::vector<vec3>;
using Patch=std::array<std::array<vec3,4>,4>;
vec3 curve(const Points& p,double t);
vec3 derivative(const Points& p,double t);
vec3 joinHandle(vec3 previous,vec3 joint);
vec3 surface(const Patch& p,double u,double v);
}
