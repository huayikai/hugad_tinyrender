#pragma once
#include "support.h"

namespace lesson02
{
// 接口已固定，补全版和手写版各自实现一次。不要修改此文件。
double edge(const vec2& a, const vec2& b, const vec2& p);

// 成功时 weights.x/y/z 分别对应顶点 A/B/C。
// 退化三角形返回 false，调用者不得使用此时的 weights。
bool barycentric(const Triangle& triangle, const vec2& p, vec3& weights);

void fill_triangle(TGAImage& image, const Triangle& triangle,
                   const TGAColor& color);
} // namespace lesson02
