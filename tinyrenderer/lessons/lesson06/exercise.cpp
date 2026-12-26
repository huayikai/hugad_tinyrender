#include "clip.h"
namespace lesson06 {
// A 返回有符号余量，内部非负，不归一化。
double margin(const vec4& p, Plane plane) {
    if (plane == Plane::Left)
        return p.x + p.w;
    else if (plane == Plane::Right)
        return p.w - p.x;
    else if (plane == Plane::Bottom)
        return p.y + p.w;
    else if (plane == Plane::Top)
        return p.w - p.y;
    else if (plane == Plane::Near)
        return p.z + p.w;
    else if (plane == Plane::Far)
        return p.w - p.z;
}
// B 两端余量异号或仅一端为零。同步生成齐次位置和原始 UV。   
Vertex crossing(const Vertex& a, const Vertex& b, double da, double db) {
    // 解 (1−t)da + t·db = 0。交点仍在齐次空间，位置和属性沿原边使用同一个 t。
    double t = da / (da - db);
    vec4 res_vec = (1 - t) * a.p + t * b.p;
    vec2 res_uv = (1 - t) * a.uv + t * b.uv;
    Vertex res = { res_vec , res_uv };
    return res;
}
// C 输入为按边界排序的凸多边形。保持绕序，避免重复交点，面积退化见讲义。
Polygon clip_plane(const Polygon& input, Plane plane) {
    if (input.empty() || input.size() <= 2)
        return {};
    const size_t n = input.size();
    Polygon res = {};
    for (size_t i = 0; i < n; ++i)
    {
        const Vertex& start = input[i];
        const Vertex& end = input[(i+1)%n];
        double da = margin(start.p, plane);
        double db = margin(end.p, plane);
        bool inside_start = da >= 0;
        bool inside_end = db >= 0;
        // 跨界就输出交点，到达内部再输出终点。每条边只负责输出自己的终点。
        if (inside_end != inside_start)
            res.push_back(crossing(start, end, da, db));
        if (inside_end)
            res.push_back(end);
    }
    if (res.size() <= 2)
        return {};
    // 端点恰在平面上时可能与交点重复。闭合多边形的首尾也算相邻。
    Polygon ans = {};
    for (const Vertex& v : res)
    {
        if (ans.empty() || norm(ans.back().p - v.p) >= 1e-9)
        {
            ans.push_back(v);
        }
    }
    if (ans.size() > 1 && norm(ans.front().p - ans.back().p) < 1e-9)
    {
        ans.pop_back();
    }
    if (ans.size() <= 2)
    {
        return {};
    }
    else
        return ans;
}
// D 完成六面裁剪，输入可以为空。
Polygon clip_all(const Polygon& input) {
    Polygon ans = input;
    for (Plane plane : {Plane::Left, Plane::Right, Plane::Bottom, Plane::Top, Plane::Near, Plane::Far})
    {
        ans = clip_plane(ans, plane);
        if (ans.size() == 0)
            return {};
    }
    return ans;
}
}
