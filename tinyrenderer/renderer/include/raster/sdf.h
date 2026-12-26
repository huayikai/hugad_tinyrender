#pragma once
#include "geometry.h"
#include <functional>

namespace raster::sdf {
using Field = std::function<double(vec3)>;
vec3 normal(const Field& field, vec3 p, double h);
double sphere(vec3 p, vec3 center, double radius);
double box(vec3 p, vec3 center, vec3 half_size);
double unite(double a, double b);
double intersect(double a, double b);
double subtract(double a, double b);
double smooth_min(double a, double b, double k);
} // namespace raster::sdf
