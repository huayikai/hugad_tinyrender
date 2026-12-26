#include "mapping.h"

namespace lesson08 {
// 可选挑战：控制凹凸强度。输入为上半球单位法线（z>0），scale 有限且非负。
// 保持切平面内的朝向，让与 +Z 夹角的正切变成原来的 scale 倍。
// 输出单位向量。0 完全平滑，1 保持原样，2 增强细节。自行推导。
vec3 strength(const vec3& local, double scale) {
    // tan θ = √(x²+y²)/z。只缩放横向分量，最后单位化不会改变这个比值。
    vec3 res{};
    res.x = local.x * scale;
    res.y = local.y * scale;
    res.z = local.z;
    return normalized(res);
}
}
