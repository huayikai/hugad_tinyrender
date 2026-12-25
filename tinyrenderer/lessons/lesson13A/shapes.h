#pragma once
#include "field.h"
#include <algorithm>
namespace lesson13A {
double sphere(vec3 p, vec3 center, double radius);
double box(vec3 p, vec3 center, vec3 halfSize);
double unite(double a, double b);
double intersect(double a, double b);
double subtract(double a, double b);
}

namespace lesson13A {
double smoothMin(double a,double b,double k);
}
