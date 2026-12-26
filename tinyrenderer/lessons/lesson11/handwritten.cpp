#include "pipeline.h"
namespace lesson11 {
// 挑战：线性 RGB（非负，可超过 1），曝光量非负。
// 逐通道乘曝光量，再做 Reinhard 映射和 1/2.2 幂编码，输出 8 位颜色。
TGAColor encode(vec3 linearRGB,double exposure) {
    // 先在线性空间合成和曝光，再压缩高亮。幂编码只在写入显示图时做一次。
    TGAColor res{};
    for (int i = 0; i < 3; ++i) {
        double x = linearRGB[i] * exposure;
        double mapped = x / (1.0 + x);
        double encoded = std::pow(mapped, 1.0 / 2.2);
        res[2 - i] = static_cast<unsigned char>(
            std::round(encoded * 255)
            );
    }
    return res;
}
}
