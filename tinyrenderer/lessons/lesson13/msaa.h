#pragma once
#include "geometry.h"
#include <array>
#include <functional>
#include <limits>
#include <algorithm>

namespace lesson13 {
struct Triangle { vec2 a,b,c; };
inline constexpr vec2 offsets[]={{.375,.125},{.875,.375},{.125,.625},{.625,.875}};
struct Sample {
    double z=-std::numeric_limits<double>::infinity();
    vec3 rgb{};
};
using Pixel=std::array<Sample,4>;
using Shader=std::function<vec3(vec2)>;
using Draw=void(*)(Pixel&,Triangle,vec2,double,const Shader&);
bool inside(Triangle t,vec2 p);
unsigned coverage(Triangle t,vec2 origin);
unsigned depth_test(Pixel& px,unsigned mask,double z);
vec3 resolve(const Pixel& px);
void msaa(Pixel& px,Triangle t,vec2 origin,double z,const Shader& shade);
void ssaa(Pixel& px,Triangle t,vec2 origin,double z,const Shader& shade);
void render(const char* name,Draw draw,vec3(*finish)(const Pixel&));
}
