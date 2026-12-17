#include "mapping.h"
using namespace lesson08;

// 先直接显示贴图数据，再用第七课的平滑法线作对照。
static TGAColor raw(const TGAImage&, const TGAImage& map, const vec2& uv,
                    const Basis&, const vec3&, const vec3&, Strength, double) {
    return lesson04::sample_nearest(map, uv);
}
static TGAColor smooth(const TGAImage& diffuse, const TGAImage&, const vec2& uv,
                       const Basis&, const vec3& n, const vec3& L, Strength, double) {
    return lesson04::modulate(lesson04::sample_nearest(diffuse, uv),
                              .1 + .9 * lesson07::lambert(n, L));
}
int main() {
    render("01_raw.tga", nullptr, raw);
    render("02_smooth.tga", nullptr, smooth);
}
