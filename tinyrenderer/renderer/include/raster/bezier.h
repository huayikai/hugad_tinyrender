#pragma once
#include "geometry.h"
#include <array>
#include <vector>

namespace raster::bezier {
using Points = std::vector<vec3>;
using Patch = std::array<std::array<vec3, 4>, 4>;
vec3 curve(Points points, double t);
vec3 derivative(const Points& points, double t);
vec3 join_handle(vec3 previous, vec3 joint);
vec3 surface(const Patch& patch, double u, double v);
} // namespace raster::bezier
