#include "bezier.h"
namespace lesson13B {
vec3 surface(const Patch& p,double u,double v) {
    // 固定 u，在每一行取一个点。四个结果按行排列，构成 v 方向的控制多边形。
    Points temp(4);
    for (int i = 0; i < 4; ++i)
    {
        Points row(p[i].begin(), p[i].end());
        temp[i] = curve(row, u);
    }
    return curve(temp, v);
}
}
