#include "rasterizer.h"

namespace lesson04
{
TGAColor sample_bilinear(const TGAImage& texture, const vec2& uv)
{
    // 可选挑战：独立实现双线性过滤，不提供算法骨架。
    // 与任务 A 使用相同的截断与连续纹素坐标约定，v 不翻转。
    // 对周围四个纹素的 B/G/R 通道做双线性加权，最后才四舍五入。
    // 邻居索引不得越界；要兼容边界、非正方形和宽/高为 1 的纹理。
    // 本课仅要求 RGB 输出；不做伽马校正、透明混合或 mipmap。
    double u = std::clamp(uv[0], 0.0, 1.0);
    double v = std::clamp(uv[1], 0.0, 1.0);
    int width = texture.width();
    int height = texture.height();
    double s = u * (width - 1);
    double t = v * (height - 1);
    double a = s - std::floor(s);
    double b = t - std::floor(t);
    // a、b 是纹素格内的小数部分。边界处让相邻下标重合，四个权重的和仍为 1。
    int x0 = static_cast<int>(std::floor(s));
    int y0 = static_cast<int>(std::floor(t));
    int x1 = std::min(x0 + 1, texture.width() - 1);
    int y1 = std::min(y0 + 1, texture.height() - 1);
    TGAColor result = texture.get(x0, y0);
    const TGAColor c00 = texture.get(x0, y0);
    const TGAColor c10 = texture.get(x1, y0);
    const TGAColor c01 = texture.get(x0, y1);
    const TGAColor c11 = texture.get(x1, y1);
    for (int i = 0; i < 3; ++i)
    {
        double temp = (1 - a) * (1 - b) * c00[i] + (1 - a) * b * c01[i] + a * (1 - b) * c10[i] + a * b * c11[i];
        result[i] = static_cast<std::uint8_t>(std::lround(temp));
    }
    return result;
}
} // namespace lesson04
