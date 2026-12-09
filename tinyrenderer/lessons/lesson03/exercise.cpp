#include "rasterizer.h"

namespace lesson03
{
void DepthBuffer::clear()
{
    // 任务 A1：把所有像素恢复为“尚未画过”。约定 z 越大越近。
    // 可用 std::numeric_limits<double>::infinity() 表示无穷。
    int total = width_ * height_;
    for (int i = 0; i < total; ++i)
    {
        values_.at(i) = -(std::numeric_limits<double>::infinity());
    }
}

bool DepthBuffer::test_and_set(int x, int y, double z)
{
    // 任务 A2：使用类中的 width_ 和 values_ 完成索引、比较、更新。
    // 严格较近才写入并返回 true；否则保持原值，返回 false。
    double old_z = at(x, y);
    if (z > old_z)
    {
        values_.at(static_cast<std::size_t>(y) * width_ + x) = z;
        return true;
    }
    return false;
}

double interpolate_depth(const Triangle3& triangle, const vec3& weights)
{
    // 任务 B：三个权重对应三个顶点，返回该采样点的插值 z。
    // 输入来自正交投影；此处不判定内外、不取整、不截断深度范围。
    return weights[0] * triangle[0].z + weights[1] * triangle[1].z + weights[2] * triangle[2].z;
}

void fill_triangle(TGAImage& image, DepthBuffer& depth, const Triangle3& triangle, const TGAColor& color)
{
    // 任务 C：独立组织整段光栅化流程，可参考自己第二讲的实现。
    // 输入：三点为有限数值、普通模型/像素尺度，画布与深度缓冲同尺寸。
    // 要求：包围盒与画布求交、退化处理、整数位置采样、重心覆盖判断、
    // 逐采样点深度插值与测试、通过后写颜色；禁止在此清空 depth。
    // 可调用 xy_triangle、lesson02::barycentric、interpolate_depth。
    // 此处不做光照或背面剔除；两种顶点顺序都必须正常绘制。
    
    //先计算包围盒
    vec3 a = triangle[0];
    vec3 b = triangle[1];
    vec3 c = triangle[2];
    int xmin = static_cast<int>(std::floor(std::min({ a.x , b.x , c.x })));
    int xmax = static_cast<int>(std::ceil(std::max({ a.x , b.x , c.x })));
    int ymin = static_cast<int>(std::floor(std::min({ a.y , b.y , c.y })));
    int ymax = static_cast<int>(std::ceil(std::max({ a.y , b.y , c.y })));
    //判断在不在画框内
    xmin = std::max(xmin, 0);
    xmax = std::min(image.width() - 1, xmax);
    ymin = std::max(ymin, 0);
    ymax = std::min(image.height() - 1, ymax);
    //如果有问题就返回
    if (xmin > xmax || ymin > ymax)
        return;

    //遍历包围盒
    const auto screen_triangle = xy_triangle(triangle);
    for (int x = xmin; x <= xmax; ++x)
    {
        for (int y = ymin; y <= ymax; ++y)
        {
            vec2 p = { double(x) , double(y) };
            vec3 weights = {};
            if (!lesson02::barycentric(screen_triangle, p, weights))
                return;
            //如果在三角形内部
            if (weights.x >= -epsilon && weights.y >= -epsilon && weights.z >= -epsilon)
            {
                // 判断深度
                double z = interpolate_depth(triangle, weights);
                if (depth.test_and_set(x, y, z))
                {
                    image.set(x, y, color);
                }
            }

        }
    }

}
} // namespace lesson03
