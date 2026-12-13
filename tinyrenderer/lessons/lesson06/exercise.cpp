#include "clip.h"
namespace lesson06 {
// A 返回有符号余量，内部非负，不归一化。
double margin(const vec4& p, Plane plane) {
    if (plane == Plane::Left)
        return p.x + p.w;
    else if (plane == Plane::Right)
        return p.w - p.x;
    else if (plane == Plane::Bottom)
        return p.y + p.w;
    else if (plane == Plane::Top)
        return p.w - p.y;
    else if (plane == Plane::Near)
        return p.z + p.w;
    else if (plane == Plane::Far)
        return p.w - p.z;
}
// B 两端余量异号或仅一端为零。同步生成齐次位置和原始 UV。   
Vertex crossing(const Vertex& a, const Vertex& b, double da, double db) {
    
}
// C 输入为按边界排序的凸多边形。保持绕序，避免重复交点，面积退化见讲义。
Polygon clip_plane(const Polygon& input, Plane plane) {
    return {};
}
// D 完成六面裁剪，输入可以为空。
Polygon clip_all(const Polygon& input) {
    return {};
}
}
