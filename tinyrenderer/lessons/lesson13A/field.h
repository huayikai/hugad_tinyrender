#pragma once
#include "geometry.h"
#include <functional>
namespace lesson13A {
using Field = std::function<double(vec3)>;
vec3 normal(const Field& field, vec3 p, double h);
}
