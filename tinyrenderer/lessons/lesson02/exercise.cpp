#include "rasterizer.h"

// 屏幕坐标保留小数。先求有向面积比，再对像素中心做覆盖测试。
namespace lesson02
{
double edge(const vec2& a, const vec2& b, const vec2& p)
{
    // 符号区分 P 在有向边 AB 的哪一侧，绝对值是三角形 ABP 面积的两倍。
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

    // A 的权重对应对边 BC。反转绕序时分子分母同时变号，不能只对分母取绝对值。
    // 返回 true 只说明三角形非退化。点是否在内部还要看权重的符号。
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
    // 向外取整后再与画布求交。部分顶点在屏幕外时，三角形仍可能覆盖画布。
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

    // 包围盒只缩小搜索范围，最后由三个权重判断覆盖。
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
