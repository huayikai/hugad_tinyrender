#include "support.h"

int main()
{
    // 只演示组成知识，不实现本课作业中的深度测试或光栅化循环。
    const int width = 5, x = 2, y = 1;
    std::vector<int> grid(5 * 3, -1);
    grid[y * width + x] = 42;
    std::cout << "(2,1) in a 5x3 grid -> index " << y * width + x
              << ", value " << grid[7] << '\n';

    const vec3 weights{0.2, 0.3, 0.5};
    const vec3 temperatures{10, 20, 40};
    std::cout << "Weighted temperature: " << weights * temperatures << " (28)\n";

    const vec3 a{0, 0, 0}, b{2, 0, 0}, c{0, 3, 0};
    const vec3 area_vector = cross(b - a, c - a);
    std::cout << "cross(B-A,C-A): " << area_vector << " (0 0 6)\n";
    const vec3 normal = normalized(area_vector);
    std::cout << "Unit normal: " << normal << " (0 0 1)\n";
    const vec3 direction{0, 0, 5};
    std::cout << "Raw dot: " << normal * direction << " (5)\n";
    std::cout << "Unit-direction dot: " << normal * normalized(direction) << " (1)\n";
    std::cout << "Reversed cross: " << cross(c - a, b - a) << " (0 0 -6)\n";
}
