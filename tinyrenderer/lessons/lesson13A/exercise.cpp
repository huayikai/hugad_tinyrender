#include "field.h"
namespace lesson13A {
vec3 normal(const Field& field, vec3 p, double h) {
    // A 三轴使用同一个正步长，归一化时公共因子 1/(2h) 会抵消。
    if (h <= 0)
        return vec3{ 0,0,0 };
    vec3 g{};
    g.x = field(p + vec3{h, 0, 0}) - field(p + vec3{-h, 0, 0});
    g.y = field(p + vec3{ 0, h, 0 }) - field(p + vec3{ 0, -h, 0 });
    g.z = field(p + vec3{ 0, 0, h }) - field(p + vec3{ 0, 0, -h });
    // 常量场或步长过小都可能得到零差分。零向量表示方向无效。
    if (norm(g) <= 0)
        return vec3{ 0,0,0 };
    return normalized(g);
}
}
