#include "mipmap.h"

namespace lesson12 {
Level reduce(const Level& src) {
    // TODO A：宽高分别减半，最小为 1。每个输出纹素是对应区域的线性平均。
    // 输入宽高均为 2 的幂（含 1），1×1 输入保持不变。
    int width = src.w;
    int height = src.h;
    if (width == 1 && height == 1)
        return src;
    int kx = std::max(width / 2 , 1);
    int ky = std::max(height / 2 , 1);
    int sx = width / kx;
    int sy = height / ky;
    Level res(kx , ky);
    for (int y = 0; y < ky; ++y)
    {
        for (int x = 0; x < kx; ++x)
        {
            vec3 tot{};
            int count = 0;
            //上面是对目标矩阵进行遍历
            //下面对于src的对应点进行遍历
            for (int j = sy * y; j < sy * (y + 1); ++j)
            {
                for (int i = sx * x; i < sx * (x + 1); ++i)
                {
                    tot = tot + src.at(i, j);
                    count += 1;
                }
            }
            res.at(x, y) = tot / count;
        }
    }
    return res;
}

Pyramid build(const Level& base) {
    // TODO B：保留原图为第 0 层，最后一层恰好是唯一的 1×1。
    Pyramid res{ base };
    while (res.back().w > 1 || res.back().h > 1)
    {
        res.push_back(reduce(res.back()));
    }
    return res;
}

double lod(const Pyramid& p,vec2 dx,vec2 dy) {
    // TODO C：用第 0 层尺寸换算两条增量，返回限制在有效范围内的连续层级。
    const Level& map = p[0];
    dx = { dx[0] * map.w , dx[1] * map.h };
    dy = { dy[0] * map.w , dy[1] * map.h };
    double Lx = norm(dx);
    double Ly = norm(dy);
    double res = std::max(Lx, Ly);
    if (res < 1)
        return 0.0;
    return std::clamp(std::log2(res), 0.0, double(p.size() - 1));
}

vec3 trilinear(const Pyramid& p,vec2 uv,double level) {
    // TODO D：允许层级越界，UV 可为负数。复用 bilinear，不要量化颜色。
    level = std::clamp(level, 0.0, double(p.size() - 1));
    int low = std::floor(level);
    int high = std::min(low + 1, int(p.size() - 1));
    vec3 color1 = bilinear(p[low], uv);
    vec3 color2 = bilinear(p[high], uv);
    return (level - low) * color2 + (low + 1 - level) * color1;
}
}
