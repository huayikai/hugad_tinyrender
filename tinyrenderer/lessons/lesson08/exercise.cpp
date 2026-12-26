#include "mapping.h"

namespace lesson08 {
// A 把法线贴图的一枚纹素解码为切线空间单位向量。
// RGB 分别编码 x、y、z，0 对应 -1，255 对应 +1。注意 TGAColor 的存储顺序。
// 这里的数值表示方向，不做伽马校正。128 解码后略大于 0。
vec3 decode(const TGAColor& c) {
    // 读取顺序是 BGR，所以第 i 个法线分量来自通道 2−i。
    vec3 res{};
    for (int i = 0; i < 3; ++i)
    {
        res[i] = 2.0 * c[2 - i] / 255.0 - 1.0;
    }
    if (norm(res) <= 1e-10)
        return { 0,0,0 };
    return normalized(res);
}

// B 给出原三角形三个世界坐标和对应 UV，求以 UV 为自变量的位置偏导。
// 对 i=1,2 同时满足 p[i]-p[0] = Δu_i * du + Δv_i * dv。
// 自行解这个二元方程组。UV 行列式绝对值 <= 1e-10 时返回 {}。
// 其余情况 valid=true。负行列式是合法的，保留符号和偏导长度。
Basis derivatives(const Positions& p, const TriangleUV& uv) {
    // 这里两条空间边和 UV 差都从角点指向 0，左右两侧同时反号，解不变。
    vec3 E1 = p[0] - p[1];
    vec3 E2 = p[0] - p[2];
    double u1 = uv[0][0] - uv[1][0];
    double v1 = uv[0][1] - uv[1][1];
    double u2 = uv[0][0] - uv[2][0];
    double v2 = uv[0][1] - uv[2][1];
    mat<2, 2> delta_uv{};
    delta_uv[0][0] = u1;
    delta_uv[0][1] = v1;
    delta_uv[1][0] = u2;
    delta_uv[1][1] = v2;
    Basis res{};
    if (std::abs(u1 * v2 - v1 * u2) <= 1e-10)
        return res;
    res.valid = true;
    mat<2, 3> E;
    E[0][0] = E1.x;
    E[0][1] = E1.y;
    E[0][2] = E1.z;
    E[1][0] = E2.x;
    E[1][1] = E2.y;
    E[1][2] = E2.z;
    // 同一个 2×2 系数矩阵同时作用于 x、y、z 三列，每行对应一个偏导。
    mat<2, 3> D = delta_uv.invert() * E;
    for (int i = 0; i < 3; ++i)
    {
        res.du[i] = D[0][i];
        res.dv[i] = D[1][i];
    }
    return res;
}

// C 每个片元重建正交单位基，再把 local 变换为世界空间单位法线。
// N 取 n 的单位方向，T 沿 du 在 N 的切平面上的投影，B 与二者垂直，
// 且 B 与 dv 点积为正。local 的三个分量依次是 T、B、N 的系数。
// 容差 1e-10。n 太短返回零向量。basis 无效、投影太短、无法判断
// B 的方向（单位候选 B 与 dv 的点积绝对值太小）或 local 太短时返回 N。
vec3 to_world(const Basis& basis, const vec3& n, const vec3& local) {
    // 插值法线逐像素变化，先从 du 中去掉沿 N 的分量，得到当前切平面内的 T。
    vec3 res{};
    if (norm(n) <= 1e-10)
        return res;
    vec3 N = normalized(n);
    if (!basis.valid)
        return N;
    vec3 T = basis.du - (basis.du * N) * N;
    if (norm(T) <= 1e-10)
        return N;
    T = normalized(T);
    // 镜像 UV 会改变基的手性。用 dv 判断副切线该朝哪边，不能只依赖叉积。
    vec3 B = cross(N, T);
    if (std::abs(B * basis.dv) <= 1e-10)
        return N;
    else if (B * basis.dv < 0)
        B = B * (-1.0);
    if (norm(B) <= 1e-10)
        return N;
    B = normalized(B);
    if (norm(local) <= 1e-10)
        return N;
    return normalized(local.x * T + local.y * B + local.z * N);
}

// D 使用同一个已插值的 UV，分别对两张图做第 4 课的最近邻采样。
// 接入 A、C 和第 7 课的 lambert，亮度仍为 0.1 + 0.9 * 漫反射。
// 用 lesson04::modulate 返回最终颜色。保留中间的可选挑战接口。
TGAColor shade(const TGAImage& diffuse, const TGAImage& map, const vec2& uv, const Basis& basis, const vec3& n, const vec3& L, Strength adjust, double scale) {
    vec3 local{}; // 强度调节在切线空间进行，转到世界空间后才与 L 点乘。
    TGAColor uv_color = lesson04::sample_nearest(map, uv);
    local = decode(uv_color);
    if (adjust) local = adjust(local, scale);
    vec3 world_n = to_world(basis, n, local);
    double light = 0.1 + 0.9 * lesson07::lambert(world_n, L);
    TGAColor color = lesson04::sample_nearest(diffuse, uv);
    return lesson04::modulate(color, light);
}
}
