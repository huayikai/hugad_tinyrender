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
    throw std::logic_error("TODO optional: orthographic");
}
} // namespace lesson05
