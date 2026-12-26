#include "raster/sampling.h"

namespace raster {
namespace {
constexpr vec2 offsets[] = {{.375, .125}, {.875, .375}, {.125, .625}, {.625, .875}};
}

unsigned coverage(const Triangle<vec2>& tri, vec2 origin) {
    unsigned mask = 0;
    for (int i = 0; i < 4; ++i) {
        auto weights = barycentric(tri, origin + offsets[i]);
        if (weights && covered(*weights)) mask |= 1u << i;
    }
    return mask;
}

unsigned depth_test(Pixel& pixel, unsigned mask, double z) {
    unsigned passed = 0;
    for (int i = 0; i < 4; ++i) {
        if ((mask & (1u << i)) && z > pixel[i].z) {
            pixel[i].z = z;
            passed |= 1u << i;
        }
    }
    return passed;
}

void draw_samples(Pixel& pixel, const Triangle<vec2>& tri, vec2 origin, double z,
                  Sampling mode, const Shader& shade) {
    unsigned passed = depth_test(pixel, coverage(tri, origin), z);
    if (!passed) return;
    // 两种模式共用覆盖与逐样本深度。只有 MSAA 在可见样本之间共享中心颜色。
    vec3 center{};
    if (mode == Sampling::MSAA) center = shade(origin + vec2{.5, .5});
    for (int i = 0; i < 4; ++i)
        if (passed & (1u << i))
            pixel[i].rgb = mode == Sampling::MSAA ? center : shade(origin + offsets[i]);
}

vec3 resolve(const Pixel& pixel) {
    vec3 sum{};
    for (const Sample& sample : pixel) sum = sum + sample.rgb;
    return sum / 4;
}
} // namespace raster
