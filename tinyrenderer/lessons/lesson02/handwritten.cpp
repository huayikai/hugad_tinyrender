#include "rasterizer.h"

// 可选手写版：与 exercise.cpp 二选一，不必做两遍。
// 独立实现 rasterizer.h 中的三个接口，main 和验收场景已在 runner.cpp 提供。
// 要求：浮点顶点；包围盒限制到画布；整数位置采样；支持两种顶点顺序；
// 三点共线或重合时不画任何像素；含边界；使用 epsilon 处理数值误差。
// 手写版输出文件名带 handwritten_，不会覆盖补全版图片。
namespace lesson02
{
double edge(const vec2& a, const vec2& b, const vec2& p)
{
    throw std::runtime_error("Implement edge() in handwritten.cpp");
}

bool barycentric(const Triangle& triangle, const vec2& p, vec3& weights)
{
    throw std::runtime_error("Implement barycentric() in handwritten.cpp");
}

void fill_triangle(TGAImage& image, const Triangle& triangle,
                   const TGAColor& color)
{
    throw std::runtime_error("Implement fill_triangle() in handwritten.cpp");
}
} // namespace lesson02
