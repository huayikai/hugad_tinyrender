#include "lighting.h"
namespace lesson07 {
// 独立实现 Blinn–Phong 镜面项，返回 [0,1]，不含环境光与漫反射。
// V 指向相机，L 指向光源。输入方向长度任意，exponent > 0。
// 光源或相机在背面或切平面上、方向或单位方向之和长度 <= 1e-10 时返回 0。
double specular(const vec3& n, const vec3& L, const vec3& V, double exponent) {
    if (norm(L) <= 1e-10 || norm(V) <= 1e-10 ||  norm(n) <= 1e-10)
        return 0;
    // 先分别单位化，否则较长的方向会把半程向量拉向自己，高光位置随距离变化。
    vec3 l = normalized(L);
    vec3 v = normalized(V);
    vec3 N = normalized(n);
    // 仅靠 N·H 无法排除光源或观察者在表面背侧的情况。
    if (N * l <= 0 || N * v <= 0)
        return 0;
    vec3 H = l + v;
    if (norm(H) <= 1e-10)
        return 0;
    H = normalized(H);
    return std::pow(std::clamp(N * H, 0.0, 1.0), exponent);
}
}
