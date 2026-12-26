#include "shadow.h"

namespace lesson09 {
// A 从原三角形的世界坐标恢复当前片元的位置。
// weights 已经透视校正，顺序与 p 一致。不要再次除以 w。
vec3 world_point(const Positions& p, const vec3& weights) {
    // 三个权重必须对应原三角形，才能用原世界坐标恢复同一个表面点。
    vec3 res = p[0] * weights[0] + p[1] * weights[1] + p[2] * weights[2];
    return res;
}

// B 把世界点投到光源的深度图中。使用齐次点和第 5 课的 project_vertex。
// 宽高均 >= 2。投影失败或连续坐标超出 [0,width-1] × [0,height-1] 时
// 返回 false，并保留 out 原值。成功时取最近整数（半整数向上），y 不翻转。
// z 保留 screen.z 的精度，沿用越大越近的约定。
bool locate(const Mat4& lightVP, const vec3& world, int width, int height, Sample& out) {
    // 这里换到了光源的视角。先检查连续坐标，避免舍入把图外点误拉回边缘。
    vec4 p_world = { world.x , world.y , world.z , 1 };
    vec4 p = lightVP * p_world;
    lesson05::ProjectedVertex result;
    if (!lesson05::project_vertex(p, width, height, result))
    {
        return false;
    }
    if (result.screen.x < 0 || result.screen.x > width - 1 || result.screen.y < 0 || result.screen.y > height - 1)
    {
        return false;
    }
    out.x = std::round(result.screen.x);
    out.y = std::round(result.screen.y);
    out.z = result.screen.z;
    return true;
}

// C s 已在图内。只有遮挡物比片元更靠近光源且深度差超过 bias 时才返回 0。
// 其他情况返回 1，包括未写入的像素。bias >= 0，单位与 screen.z 一致。
double visible(const DepthBuffer& map, Sample s, double bias) {
    // 缓存越大越近。空像素为负无穷，做差后自然不会判成遮挡。
    double depth = map.at(s.x, s.y);
    if (depth - s.z > bias)
        return 0.0;
    return 1.0;
}

// D 组合 B 与传入的 filter。图外按完全可见处理，不调用 filter。
// 环境光 0.15，直接光 0.85 * diffuse，只有直接光受可见度影响。
// diffuse 和 filter 的结果都在 [0,1]，保留小数以支持挑战。
double intensity(const DepthBuffer& map, const Mat4& lightVP, const vec3& world, double diffuse, double bias, decltype(&visible) filter) {
    // 可见度只衰减直接光，完全遮挡的片元仍有环境光。
    Sample out;
    if (!locate(lightVP, world, map.width(), map.height(), out))
        return 0.15 + 0.85 * diffuse;
    double visibility = filter(map, out, bias);
    return 0.15 + 0.85 * diffuse * visibility;
}
}
