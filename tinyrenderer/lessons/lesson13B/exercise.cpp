#include "bezier.h"
namespace lesson13B {
vec3 curve(const Points& p,double t) {
    // A 用 de Casteljau 算法支持任意阶。空输入返回零向量。
    int n = p.size();
    if (p.empty())
        return {};
    // 第 i 轮开始时前 n-i 个点有效。由左向右覆盖，右邻点仍是上一轮的值。
    Points temp = p;
    for (int i = 0; i < n - 1; ++i)
    {
        for (int j = 0; j < n - i - 1; ++j)
        {
            temp[j] = (1 - t) * temp[j] + t * temp[j + 1];
        }
    }
    return temp[0];
}
vec3 derivative(const Points& p,double t) {
    // B 返回参数导数，保留长度。少于两个控制点时返回零向量。
    int n = p.size();
    if (n < 2)
        return {};
    // 这里 n 是控制点数，所以求导的倍率是 n-1。差向量本身构成一条低一阶的曲线。
    Points q(n-1);
    for (int i = 0; i < n - 1; ++i)
    {
        q[i] = (n - 1) * (p[i + 1] - p[i]);
    }
    vec3 res = curve(q, t);
    return res;
}
vec3 joinHandle(vec3 previous,vec3 joint) {
    // C 同阶、等参数跨度时，接点两侧的手柄向量必须同向等长。
    // 新手柄是旧手柄关于接点的镜像，因而 new − joint = joint − previous。
    return 2*joint - previous;
}
}
