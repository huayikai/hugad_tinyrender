#include "shadow.h"

namespace lesson09 {
// 可选挑战：百分比渐近过滤（PCF）。以 s 为中心，取 3×3 邻域，
// 对图内每个采样点调用 visible，沿用 s.z 与 bias，返回可见比例。
// 图外样本不计入分母，图内空像素仍参与。中心保证在图内。
// 注意区分“平均比较结果”和“比较平均深度”。
double pcf(const DepthBuffer& map, Sample s, double bias) {
    // 改变采样位置，接收点深度 s.z 保持固定。flag 只累计图内的比较次数。
    int width = map.width();
    int height = map.height();
    double flag = 0.0;
    double is_visiable = 0.0;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            if (s.x - 1 + i < 0 || s.x - 1 + i>width - 1 || s.y - 1 + j < 0 || s.y - 1 + j>height - 1)
                continue;
            flag += 1.0;
            Sample temp = s;
            temp.x = s.x - 1 + i;
            temp.y = s.y - 1 + j;
            if (visible(map, temp, bias))
                is_visiable += 1.0;
        }
    }
    return is_visiable / flag;
}
}
