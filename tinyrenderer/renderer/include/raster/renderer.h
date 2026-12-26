#pragma once
#include "raster/rasterizer.h"
#include <span>

namespace raster {
// 材质借用纹理，生成 G-buffer 前保持纹理存活。无贴图时使用常量底色。
struct Material {
    TGAColor color{255, 255, 255, 255};
    const TGAImage* diffuse = nullptr;
    const TGAImage* normal_map = nullptr;
    bool glossy = false;
};
struct Face {
    Triangle<vec3> positions{}; // 世界空间
    Triangle<vec3> normals{};
    Triangle<vec2> uv{};
    Material material{};
};
struct OrthoCamera {
    int width, height;
    Mat4 view, projection;
    vec3 to_eye;
    double pixels_per_unit;
};
struct DirectionalLight {
    Mat4 vp;
    vec3 to_light;
    double bias = .004;
};

struct Surface {
    vec3 world{}, normal{};
    TGAColor color{};
    bool glossy = false;
};
struct GBuffer {
    DepthBuffer view_z; // 相机空间深度，单位为像素，专供 AO
    Grid<Surface> surfaces;
    vec3 to_eye;
};
struct Images {
    TGAImage visibility, access, final_color, tone_mapped;
};

// 三个阶段可单独调试。移动光源时可以复用 G-buffer 和环境光可见度图。
Triangle<vec4> transform_face(const Face& face, const Mat4& vp);
DepthBuffer shadow_pass(std::span<const Face> faces, const Mat4& light_vp, int size);
GBuffer geometry_pass(std::span<const Face> faces, const OrthoCamera& camera);
Images lighting_pass(const GBuffer& frame, const Grid<double>& access, const DepthBuffer& shadow,
                     const DirectionalLight& light, double exposure = 1);
} // namespace raster
