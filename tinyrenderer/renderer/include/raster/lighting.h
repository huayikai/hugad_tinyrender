#pragma once
#include "raster/rasterizer.h"

namespace raster {
struct Basis { vec3 du{}, dv{}; bool valid = false; };
vec3 world_normal(const Mat4& normal_matrix, vec3 local);
vec3 face_normal(const Triangle<vec3>& points);
vec3 fragment_normal(const Triangle<vec3>& normals, vec3 w);
double lambert(vec3 n, vec3 light);
double gouraud(const Triangle<vec3>& normals, vec3 w, vec3 light);
double specular(vec3 n, vec3 light, vec3 view, double exponent);

Basis derivatives(const Triangle<vec3>& positions, const Triangle<vec2>& uv);
vec3 decode_normal(TGAColor color, double strength = 1);
vec3 to_world(const Basis& basis, vec3 n, vec3 local);

TGAColor modulate(TGAColor color, double intensity);
TGAColor compose(TGAColor color, double diffuse, double spec, double visibility, double access);
TGAColor encode(vec3 linear_rgb, double exposure);
} // namespace raster
