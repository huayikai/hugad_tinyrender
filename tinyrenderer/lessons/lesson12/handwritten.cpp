#include "mipmap.h"

namespace lesson12 {
vec3 anisotropic(const Pyramid& p,Footprint f) {
    // 可选挑战：按 README 的约定实现最多 8 次三线性采样的长轴近似。
    int W = p[0].w;
    int H = p[0].h;
    vec2 dx = { f.dx.x * W, f.dx.y * H };
    vec2 dy = { f.dy.x * W, f.dy.y * H };
    double len_x = norm(dx);
    double len_y = norm(dy);
    double a = 0.0;
    double b = 0.0;
    vec2 D{};
    if (len_x >= len_y)
    {
        a = len_x;
        b = len_y;
        D = f.dx;
    }
    else
    {
        a = len_y;
        b = len_x;
        D = f.dy;
    }
    // 短轴决定预滤波宽度。长轴超过预算时把宽度抬到 a/8，八个样本仍能覆盖足迹。
    double w = std::max({1.0, b, a / 8});
    int N = std::clamp(int(std::ceil(a / w)), 1, 8);
    double L = std::log2(w);
    vec3 tot{};
    for (int i = 0; i < N; ++i)
    {
        // 取每个子区间的中点，关于当前 UV 对称。D 仍用 UV 单位，不能再乘纹理宽高。
        double t_i = (i + 0.5) / N - 0.5;
        tot = tot + trilinear(p, f.uv + t_i * D, L);
    }
    return tot / N;
}
}
