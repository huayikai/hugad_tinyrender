#include "lighting.h"
#include "geometry.h"
namespace lesson07 {
// A 可逆仿射模型矩阵和非零局部法线，返回世界空间单位法线。
// 非均匀缩放后仍要垂直于表面。geometry.h 提供 invert_transpose()。
// 注意 vec4 的最后一维，以及应该对哪几个分量做归一化。
vec3 world_normal(const Mat4& model, const vec3& local) {
    // 原切线 t 经 M 变换后，与 (M⁻¹)ᵀn 点乘仍等于 t·n。取 xyz 后再归一化。
    vec4 temp = { local.x, local.y, local.z, 0 };
    return normalized((model.invert_transpose() * temp).xyz());
}

// B 朗伯漫反射。L 从表面指向光源。输入长度任意，背光或任一长度 <= 1e-10 返回 0。
double lambert(const vec3& n, const vec3& L) {
    if (norm(n) <= 1e-10 || norm(L) <= 1e-10)
        return 0;
    vec3 n_l = normalized(n);
    vec3 L_l = normalized(L);
    return std::max(n_l * L_l, 0.0);
}

// C 三个世界空间单位法线分别计算漫反射，再对三个亮度插值。
// 本课 weights 均为相对于原三角形、已做透视校正的权重。
double gouraud(const Normals& normals, const vec3& weights, const vec3& L) {
    // Gouraud 插值的是顶点处已截断的亮度，逐片元光照则先插值法线。
    vec3 light{};
    for (int i = 0; i < 3; ++i)
    {
        light[i] = lambert(normals[i], L);
    }
    return light * weights;
}

// D 求插值后的单位法线。插值结果长度 <= 1e-10 时返回零向量。
vec3 fragment_normal(const Normals& normals, const vec3& weights) {
    vec3 res{};
    for (int i = 0; i < 3; ++i)
    {
        res = res + normals[i] * weights[i];
    }
    // 单位法线混合后会变短，方向相反时甚至能完全抵消。
    if (norm(res) <= 1e-10)
        return {};
    else
        return normalized(res);
}

// E 独立组合纹理和逐片元光照。使用 lesson04 的 interpolate_uv、
// sample_nearest 和 modulate。亮度 = 0.1 + 0.9 * 片元漫反射。
// 不要重复做透视校正。深度已测试。
TGAColor shade(const TGAImage& texture, const TriangleUV& uv, const Normals& normals, const vec3& weights, const vec3& L) {
    //计算物体本身的颜色（对uv插值之后直接提取即可）
    vec2 real_uv = lesson04::interpolate_uv(uv , weights);
    TGAColor res = lesson04::sample_nearest(texture, real_uv);

    //计算光照
    vec3 normal = fragment_normal(normals, weights);
    double light = 0.1 + 0.9*lambert(normal, L);

    return lesson04::modulate(res, light);
}
}
