#include "support.h"

// 可直接运行的准备示例；不包含三角形填充函数的答案。
using namespace lesson02;

int main()
{
    const vec2 a{0, 0};
    const vec2 b{4, 0};
    const vec2 c{0, 4};
    const vec2 ab = b - a;
    const vec2 ac = c - a;
    const double signed_double_area = ab.x * ac.y - ab.y * ac.x;
    std::cout << "AB: " << ab << '\n';
    std::cout << "AC: " << ac << '\n';
    std::cout << "Signed double area: " << signed_double_area << " (16)\n";
    std::cout << "Triangle area: " << std::abs(signed_double_area) / 2.0 << " (8)\n";

    // 已知权重求点，不演示如何从任意点反求权重。
    const vec3 weights{0.5, 0.25, 0.25};
    const vec2 p = a * weights.x + b * weights.y + c * weights.z;
    std::cout << "Weighted point: " << p << " (1 1)\n";
    std::cout << "Weight sum: " << weights.x + weights.y + weights.z << " (1)\n";
    std::cout << "Console example only; no image is generated.\n";
    return 0;
}
