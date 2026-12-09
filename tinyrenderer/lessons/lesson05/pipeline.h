#pragma once
#include "support.h"

namespace lesson05
{
// 全部使用列向量：clip = P * V * M * point。角度单位为弧度。
Mat4 model_matrix(const vec3& offset, double angle_y, double uniform_scale);
Mat4 look_at(const vec3& eye, const vec3& target, const vec3& up);
Mat4 perspective(double vertical_fov, double aspect, double near_plane, double far_plane);

// 成功时写 result；失败时保持 result 原值。
bool project_vertex(const vec4& clip, int width, int height, ProjectedVertex& result);

// 输入为屏幕重心权重与三个正的 1/w，返回用于 UV 的校正权重。
vec3 perspective_weights(const vec3& screen_weights, const vec3& inverse_w);

void fill_projected_triangle(TGAImage& image, DepthBuffer& depth,
    const ProjectedTriangle& triangle, const TriangleUV& uv, const TGAImage& texture,
    double intensity = 1.0, bool correct_uv = true,
    Sampler sampler = lesson04::sample_nearest);

void render_model(const Model& model, TGAImage& image, DepthBuffer& depth,
    const Mat4& model_transform, const Mat4& view, const Mat4& projection,
    const vec3& light_to_source, bool use_lighting = true);

// 可选挑战：与透视投影采用相同的右手相机空间及 NDC 深度方向。
Mat4 orthographic(double left, double right, double bottom, double top,
                  double near_plane, double far_plane);
} // namespace lesson05
