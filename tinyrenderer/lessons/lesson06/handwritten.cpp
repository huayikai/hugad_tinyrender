#include "clip.h"
namespace lesson06 {
// 挑战：仅用参数区间裁剪线段，失败时保持输入不变。
bool visible_segment(Vertex& a, Vertex& b) {
    double t_min = 0.0;
    double t_max = 1.0;
    for (Plane plane : {Plane::Left, Plane::Right, Plane::Bottom, Plane::Top, Plane::Near, Plane::Far})
    {
        double da = margin(a.p, plane);
        double db = margin(b.p, plane);
        double delta = db - da;
        if (delta > 0)
        {
            t_min = std::max(t_min, -da / delta);
        }
        else if (delta < 0)
        {
            t_max = std::min(t_max, -da / delta);
        }
        else
        {
            if (da >= 0)
                continue;
            else
                return false;
        }
        if (t_max < t_min)
            return false;
    }
    Vertex start = a;
    Vertex end = b;
    a.p = (1 - t_min) * start.p + t_min * end.p;
    a.uv = (1 - t_min) * start.uv + t_min * end.uv;
    b.p = (1 - t_max) * start.p + t_max * end.p;
    b.uv = (1 - t_max) * start.uv + t_max * end.uv;
    return true;
}
}
