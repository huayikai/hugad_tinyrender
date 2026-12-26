#include "raster/transform.h"

namespace raster {
Mat4 identity() {
    Mat4 m{};
    for (int i = 0; i < 4; ++i) m[i][i] = 1;
    return m;
}

Mat4 model_matrix(vec3 offset, double angle_y, double scale) {
    // 等价于 T * Ry * S。仿射矩阵最后一列保留平移量。
    Mat4 m = identity();
    double c = std::cos(angle_y), s = std::sin(angle_y);
    m[0] = {scale * c, 0, scale * s, offset.x};
    m[1] = {0, scale, 0, offset.y};
    m[2] = {-scale * s, 0, scale * c, offset.z};
    return m;
}

Mat4 look_at(vec3 eye, vec3 target, vec3 up) {
    vec3 back = normalized(eye - target);
    vec3 right = normalized(cross(up, back));
    vec3 vertical = cross(back, right);
    Mat4 view = identity();
    // 每一行计算对应相机轴与 (P - eye) 的点积。
    view[0] = {right.x, right.y, right.z, -(right * eye)};
    view[1] = {vertical.x, vertical.y, vertical.z, -(vertical * eye)};
    view[2] = {back.x, back.y, back.z, -(back * eye)};
    return view;
}

Mat4 perspective(double fov_y, double aspect, double n, double f) {
    Mat4 p{};
    const double k = 1.0 / std::tan(fov_y / 2);
    p[0][0] = k / aspect;
    p[1][1] = k;
    p[2][2] = -(n + f) / (f - n);
    p[2][3] = -2 * n * f / (f - n);
    p[3][2] = -1; // clip.w = -camera.z
    return p;
}

Mat4 orthographic(double l, double r, double b, double t, double n, double f) {
    Mat4 p = identity();
    p[0] = {2 / (r - l), 0, 0, -(r + l) / (r - l)};
    p[1] = {0, 2 / (t - b), 0, -(t + b) / (t - b)};
    p[2] = {0, 0, -2 / (f - n), -(n + f) / (f - n)};
    return p;
}

std::optional<ProjectedVertex> project(vec4 clip, int width, int height) {
    for (int i = 0; i < 4; ++i)
        if (!std::isfinite(clip[i])) return std::nullopt;
    if (clip.w <= epsilon) return std::nullopt;
    vec3 ndc = clip.xyz() / clip.w;
    if (std::abs(ndc.z) > 1 + epsilon) return std::nullopt;
    vec2 screen{(ndc.x + 1) * (width - 1) / 2, (ndc.y + 1) * (height - 1) / 2};
    return ProjectedVertex{screen, -ndc.z, 1 / clip.w};
}

vec3 perspective_weights(vec3 w, vec3 inv_w) {
    vec3 q{w.x * inv_w.x, w.y * inv_w.y, w.z * inv_w.z};
    return q / (q.x + q.y + q.z);
}
} // namespace raster
