#include "support.h"

// 可直接运行的小例子，只演示齐次位置/方向、矩阵接口及 xyz() 的行为。
// 不提供 A-G 的完整实现。
int main()
{
    using namespace lesson05;
    auto transform = identity();
    transform[0][3] = 3;
    transform[1][3] = -2;
    transform[2][3] = 5;
    const vec4 point{1, 2, 3, 1};
    const vec4 direction{1, 2, 3, 0};
    const auto moved_point = transform * point;
    const auto moved_direction = transform * direction;
    std::cout << "Translated point (w=1): " << moved_point << '\n';
    std::cout << "Translated direction (w=0): " << moved_direction << '\n';

    const vec4 clip{2, -1, 0.5, 2};
    std::cout << "clip.xyz(): " << clip.xyz() << '\n';
    std::cout << "clip.xyz()/clip.w: " << clip.xyz() / clip.w << '\n';
    const bool ok = norm(moved_point.xyz() - vec3{4, 0, 8}) < epsilon
        && norm(moved_direction.xyz() - direction.xyz()) < epsilon;
    std::cout << (ok ? "PASS: homogeneous example\n" : "FAIL: homogeneous example\n");
    return ok ? 0 : 1;
}
