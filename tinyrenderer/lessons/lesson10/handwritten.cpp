#include "ao.h"
namespace lesson10 {
// 挑战：手写深度引导的 3×3 均值滤波，降低采样噪声并保留轮廓。
// access 按行存储，尺寸与 z 一致。中心在图内，背景中心直接返回 1。
// 仅统计图内、深度有限、与中心深度差绝对值 <= threshold 的点。
// threshold 非负，包含中心。对有效点的可见度等权平均，不修改输入。
double smooth(const DepthBuffer& z, const std::vector<double>& access, int x, int y, double threshold) {
    // 先做边界检查，再比较深度，最后按邻居的全图坐标读取 AO，避免跨轮廓混色。
    if (!std::isfinite(z.at(x, y)))
        return 1.0;
    int count = 0;
    double tot = 0.0;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            int new_x = x - 1 + i;
            int new_y = y - 1 + j;
            if (!inside(z, new_x, new_y))
                continue;
            double dz = z.at(x, y) - z.at(new_x, new_y);
            if (std::abs(dz) > threshold || !std::isfinite(z.at(new_x, new_y)))
                continue;
            tot += access[new_y * z.width() + new_x];
            count += 1;
        }
    }
    // 有限中心必定通过非负阈值检查，分母至少为 1。
    return tot / count;
}
}
