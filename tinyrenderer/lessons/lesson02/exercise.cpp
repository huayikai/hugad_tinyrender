#include "rasterizer.h"

// 本课讲解在对话中进行。先完成 TODO 1、2，再完成 TODO 3、4。
// 每一处 throw 都是占位提示，完成该处后应删除或替换。
namespace lesson02
{
double edge(const vec2& a, const vec2& b, const vec2& p)
{
    // TODO 1：返回二维向量 AB 与 AP 的叉积标量。
    // 约定 E(A,B,P) = (Bx-Ax)*(Py-Ay) - (By-Ay)*(Px-Ax)。
    vec2 ab = { b.x - a.x , b.y - a.y };
    vec2 ap = { p.x - a.x , p.y - a.y };
    return (ab.x * ap.y) - (ab.y * ap.x);
}

bool barycentric(const Triangle& triangle, const vec2& p, vec3& weights)
{
    const vec2& a = triangle[0];
    const vec2& b = triangle[1];
    const vec2& c = triangle[2];

    // TODO 2：计算面积分母 E(A,B,C)。若其绝对值 <= epsilon，返回 false。
    // 非退化时，三个权重分别为：
    // E(B,C,P)/E(A,B,C)、E(C,A,P)/E(A,B,C)、E(A,B,P)/E(A,B,C)。
    // 写入 weights.x/y/z，然后返回 true。
    double Eabc = edge(a, b, c);
    if (std::abs(Eabc) <= epsilon)
        return false;
    weights.x = edge(b, c, p) / Eabc;
    weights.y = edge(c, a, p) / Eabc;
    weights.z = edge(a, b, p) / Eabc;
    return true;
}

void fill_triangle(TGAImage& image, const Triangle& triangle, const TGAColor& color)
{
    // TODO 3：根据三个顶点得到整数包围盒，限制到画布有效下标内。
    // 保守边界：最小坐标 floor，最大坐标 ceil，然后分别与 0、宽高-1 比较。
    // 可用 std::min({a,b,c})、std::max({a,b,c})、std::floor、std::ceil。
    // 若相交后的 xmin > xmax 或 ymin > ymax，直接 return。
    vec2 a = triangle[0];
    vec2 b = triangle[1];
    vec2 c = triangle[2];
    int xmin = static_cast<int>(std::floor(std::min({ a.x, b.x, c.x })));
    int ymin = static_cast<int>(std::floor(std::min({ a.y, b.y, c.y })));
    int xmax = static_cast<int>(std::ceil(std::max({ a.x, b.x, c.x })));
    int ymax = static_cast<int>(std::ceil(std::max({ a.y, b.y, c.y })));
    xmin = std::max(0, xmin);
    xmax = std::min(image.width() - 1, xmax);
    ymin = std::max(0, ymin);
    ymax = std::min(image.height() - 1, ymax);
    if (xmin > xmax || ymin > ymax)
        return;

    // TODO 4：遍历包围盒，用 barycentric() 判断采样点是否在三角形内部。
    // 本课将整数坐标 (x,y) 约定为像素中心，使用 double(x)、double(y)。
    // 不额外加 0.5，也不要对模型投影坐标提前取整。
    // 退化时可直接结束本次 fill_triangle 调用。
    // 三个权重都 >= -epsilon 时，用 image.set(x,y,color) 写入颜色。
    for (int x = xmin; x <= xmax; ++x)
    {
        for (int y = ymin; y <= ymax; ++y)
        {
            vec2 p = { static_cast<double>(x) , static_cast<double>(y)};
            vec3 weights{};
            if (!barycentric(triangle, p, weights))
                return;
            if (weights.x >= -epsilon && weights.y >= -epsilon && weights.z >= -epsilon)
            {
                image.set(x, y, color);
            }
        }
    }
}
} // namespace lesson02
