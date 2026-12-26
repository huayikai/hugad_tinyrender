#include "pipeline.h"

namespace lesson05
{
Mat4 orthographic(double left, double right, double bottom, double top,
                  double near_plane, double far_plane)
{
    // 可选挑战：独立推导并实现正交投影矩阵，不提供算法骨架。
    // left < right, bottom < top, 0 < near < far；均为有限数值。
    // 相机空间 x∈[left,right]、y∈[bottom,top] 映射到 [-1,1]；
    // z=-near 映射到 -1，z=-far 映射到 +1；clip.w 恒为 1。
    // 支持不对称范围，不要假设 left=-right 或 bottom=-top。
    Mat4 res{};
    //对x和y的处理类似，平移到以0为中心，再进行变换
    res[0][0] = 2 / (right - left);
    res[0][3] = -(right + left) / (right - left);
    res[1][1] = 2 / (top - bottom);
    res[1][3] = -(top + bottom) / (top - bottom);
    // 相机 z 从 −near 减到 −far，NDC 却从 −1 增到 +1，因此斜率为负。
    // 后续 project_vertex 的取反只为匹配深度缓存的大小约定。
    res[2][2] = -2 / (far_plane - near_plane);
    res[2][3] = -(near_plane + far_plane) / (far_plane - near_plane);
    res[3][3] = 1;

    return res;
}
} // namespace lesson05
