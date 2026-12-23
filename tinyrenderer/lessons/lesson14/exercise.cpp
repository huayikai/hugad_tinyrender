#include "ray.h"
namespace lesson14 {
Ray camera(int x, int y, int w, int h, double fovy) {
    // A：从原点穿过像素中心，纵向视场角以弧度表示，方向归一化。
    return {};
}

std::optional<double> intersect(Ray r, const Sphere& s, double lo, double hi) {
    // B：开区间内最小的有效根。方向非零，但不保证是单位向量。
    return std::nullopt;
}

Result closest(Ray r, const Scene& scene, double lo, double hi) {
    // C：返回最近球的完整命中信息。相同距离保留先出现的球。
    return std::nullopt;
}

bool blocked(vec3 p, vec3 n, vec3 light, const Scene& scene) {
    // D：从偏移后的表面点到点光源之间是否有球体遮挡？
    return false;
}
}
