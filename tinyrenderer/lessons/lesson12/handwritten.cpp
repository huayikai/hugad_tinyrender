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
    double w = std::max({1.0, b, a / 8});
    int N = std::clamp(int(std::ceil(a / w)), 1, 8);
    double L = std::log2(w);
    vec3 tot{};
    for (int i = 0; i < N; ++i)
    {
        double t_i = (i + 0.5) / N - 0.5;
        tot = tot + trilinear(p, f.uv + t_i * D, L);
    }
    return tot / N;
}
}
