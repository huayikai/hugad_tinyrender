#include "shapes.h"
namespace lesson13A {
double sphere(vec3 p, vec3 center, double radius) {
    // B1 球面有符号距离，内部为负。
    vec3 g = p - center;
    return norm(g) - radius;
}
double box(vec3 p, vec3 center, vec3 halfSize) {
    // B2 轴对齐长方体的精确有符号距离，注意棱和角。
    vec3 g = p - center;
    vec3 d_out{};
    vec3 d_in{};
    // 利用关于中心的对称性。外部点要同时消除所有越界分量。
    d_out.x = std::max(std::abs(g.x) - halfSize.x, 0.0);
    d_out.y = std::max(std::abs(g.y) - halfSize.y, 0.0);
    d_out.z = std::max(std::abs(g.z) - halfSize.z, 0.0);
    // 内部点只需走到最近的面。外部点至少有一项为零，最小值也就为零。
    d_in.x = std::max(halfSize.x - std::abs(g.x), 0.0);
    d_in.y = std::max(halfSize.y - std::abs(g.y), 0.0);
    d_in.z = std::max(halfSize.z - std::abs(g.z), 0.0);
    return norm(d_out) - std::min({d_in.x , d_in.y , d_in.z});
}
// C 对同一点的场值做布尔运算。组合后符号仍能区分内外，绝对值未必是精确距离。
double unite(double a, double b) { return std::min(a , b); }
double intersect(double a, double b) { return std::max(a , b); }
// B 取负后内外互换，切口的法线也随之反向。
double subtract(double a, double b) { return std::max(a , -b); }
}
