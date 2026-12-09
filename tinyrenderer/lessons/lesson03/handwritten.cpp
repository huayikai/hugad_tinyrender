#include "rasterizer.h"

namespace lesson03
{
TGAImage depth_to_image(const DepthBuffer& depth)
{
    // 可选挑战：独立完成，不另给算法骨架。
    // 返回同尺寸 RGB 图；未被覆盖（-infinity）的像素为黑色。
    // 在所有有限深度中，最远映射到 0、最近映射到 1，再调用 grayscale。
    // 特殊情况：整张图都未覆盖 -> 全黑；所有有限深度相同 -> 覆盖处全白。
    // 可用 std::isfinite、depth.width/height/at；不得修改 depth。
    int weigh = depth.width();
    int height = depth.height();
    TGAImage image(weigh, height, TGAImage::RGB);
    double max_depth = -(std::numeric_limits<double>::infinity());
    double min_depth = std::numeric_limits<double>::infinity();
    for (int x = 0; x < weigh; ++x)
    {
        for (int y = 0; y < height; ++y)
        {
            if (std::isfinite(depth.at(x, y)))
            {
                max_depth = std::max(max_depth, depth.at(x, y));
                min_depth = std::min(min_depth, depth.at(x, y));
            }
        }
    }
    for (int x = 0; x < weigh; ++x)
    {
        for (int y = 0; y < height; ++y)
        {
            if (!std::isfinite(depth.at(x, y)))
            {
                image.set(x, y, grayscale(0.0));
                continue;
            }
            if (min_depth == max_depth)
            {
                image.set(x, y, grayscale(1.0));
                continue;
            }
            double cur_depth = (depth.at(x, y) - min_depth) / (max_depth - min_depth);
            image.set(x, y, grayscale(cur_depth));
        }
    }
    return image;
}
} // namespace lesson03
