#include "ao.h"

namespace lesson10 {
// 正交相机，xyz 已统一为像素单位，z 越大越近。背景是负无穷。
// A 从中心 P 看采样点 Q。dz = Q.z - P.z，distance 是屏幕平面距离，严格为正。
// 返回相对屏幕平面的有符号仰角（弧度）。近处为正，远处为负，等高为零。
double elevation(double dz, double distance) {
    // dz 和 distance 都用像素度量，才能直接把比值当作仰角的正切。
    return std::atan(dz / distance);
}

// B 沿 dir 的正整数倍寻找最大仰角。dir 为水平、竖直或对角的单位格步进。
// radius 是屏幕上的欧氏半径，包含边界。越界停止，背景跳过，空集合返回 -pi/2。
// 中心在图内且深度有限。注意所有候选都比中心远时，最大仰角依然是负数。
double horizon(const DepthBuffer& z, int x, int y, Direction dir, int radius) {
    // 对角线每前进一步走 √2 个像素。步数相同不代表搜索半径相同。
    bool flag = false;
    double xy_z = z.at(x, y);
    double max_angle = -pi / 2;
    for (int i = 1; ; ++i)
    {   
        int dx = i * dir.dx;
        int dy = i * dir.dy;
        double distance = std::hypot(dx, dy);
        if (std::hypot(dx, dy) > radius || !inside(z , x+dx , y+dy))
            break;
        int new_x = x + dx;
        int new_y = y + dy;
        if (!std::isfinite(z.at(new_x, new_y)))
            continue;
        double dz = z.at(new_x, new_y) - xy_z;
        double angle = elevation(dz, distance);
        max_angle = std::max(max_angle, angle);
        flag = true;
    }
    if (!flag)
        return -pi / 2;
    else
        return max_angle;
}

// C 用 axes 的四条轴估算环境光可见度。每条轴分别查询正反两个方向。
// 一个截面的遮蔽比例定义为 clamp((正向最大角 + 反向最大角) / pi, 0, 1)。
// 先逐轴截断，再对四轴取平均。返回可见度，1 表示完全开阔。
// 背景或 radius <= 0 返回 1。试想一张倾斜平面上的两个角会怎样抵消。
double accessibility(const DepthBuffer& z, int x, int y, int radius) {
    // 平面倾斜时一侧为正角，另一侧为负角。两侧相加后再截断可避免把斜面压暗。
    if (!inside(z, x, y) || radius <= 0 || !std::isfinite(z.at(x, y)))
        return 1.0;
    double tot = 0.0;
    for (const auto& dir : axes)
    {
        Direction dir_ = { -dir.dx , -dir.dy };
        double angle = (horizon(z, x, y, dir, radius) + horizon(z, x, y, dir_, radius)) / pi;
        tot += std::clamp(angle, 0.0, 1.0);
    }
    return 1.0 - tot / 4;
}

// D 环境光占 40%，直接漫反射占 60%。两个输入均在 [0,1]。
// 仅环境光受可见度影响。返回线性亮度。
double lighting(double diffuse, double access) {
    // 遮蔽因子作用于环境项，直接光是否被挡由光源方向的可见性决定。
    return access * 0.4 + 0.6 * diffuse;
}
}
