#include "shapes.h"
namespace lesson13A {
double smoothMin(double a, double b, double k) {
    // 先处理 k <= 0，避免两个场值相等时出现 0/0。
    if (k <= 0)
        return std::min(a, b);
    // h 是融合权重。场值相差至少 k 时，修正量恰好为零。
    double h = std::max(1 - std::abs(a - b) / k, 0.0);
    return std::min(a, b) - k * h * h / 4;
}
}
