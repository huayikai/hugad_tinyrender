#pragma once
#include "geometry.h"
#include <numbers>
#include <optional>

namespace raster {
using Mat4 = mat<4, 4>;
inline constexpr double epsilon = 1e-8;
inline double radians(double degrees) { return degrees * std::numbers::pi / 180.0; }
inline vec4 point(vec3 p) { return {p.x, p.y, p.z, 1}; }

Mat4 identity();
Mat4 model_matrix(vec3 offset, double angle_y, double scale);
Mat4 look_at(vec3 eye, vec3 target, vec3 up);
Mat4 perspective(double fov_y, double aspect, double near_plane, double far_plane);
Mat4 orthographic(double left, double right, double bottom, double top,
                  double near_plane, double far_plane);

struct ProjectedVertex {
    vec2 xy;
    double depth; // −z_ndc，近平面为 +1
    double inv_w;
};
std::optional<ProjectedVertex> project(vec4 clip, int width, int height);
vec3 perspective_weights(vec3 screen_weights, vec3 inv_w);
} // namespace raster
