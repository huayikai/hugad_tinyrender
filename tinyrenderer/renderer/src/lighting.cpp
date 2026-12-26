#include "raster/lighting.h"

namespace raster {
namespace {
constexpr double tiny = 1e-10;
vec3 unit_or_zero(vec3 v) { return norm(v) <= tiny ? vec3{} : normalized(v); }
std::uint8_t byte(double value) {
    return static_cast<std::uint8_t>(std::lround(std::clamp(value, 0., 255.)));
}
} // namespace

vec3 world_normal(const Mat4& normal_matrix, vec3 local) {
    // 同一个物体只需求一次 M 的逆转置，由调用方传入。
    return unit_or_zero((normal_matrix * vec4{local.x, local.y, local.z, 0}).xyz());
}

vec3 face_normal(const Triangle<vec3>& p) {
    return unit_or_zero(cross(p[1] - p[0], p[2] - p[0]));
}

vec3 fragment_normal(const Triangle<vec3>& normals, vec3 w) {
    return unit_or_zero(interpolate(normals, w));
}

double lambert(vec3 n, vec3 light) {
    return std::clamp(unit_or_zero(n) * unit_or_zero(light), 0., 1.);
}

double gouraud(const Triangle<vec3>& normals, vec3 w, vec3 light) {
    vec3 brightness{};
    for (int i = 0; i < 3; ++i) brightness[i] = lambert(normals[i], light);
    return brightness * w;
}

double specular(vec3 n, vec3 light, vec3 view, double exponent) {
    n = unit_or_zero(n);
    light = unit_or_zero(light);
    view = unit_or_zero(view);
    if (n * light <= 0 || n * view <= 0) return 0;
    vec3 half_vector = unit_or_zero(light + view);
    return std::pow(std::clamp(n * half_vector, 0., 1.), exponent);
}

Basis derivatives(const Triangle<vec3>& positions, const Triangle<vec2>& uv) {
    // 解两条边共享的方程 E = Δu · du + Δv · dv，保留镜像纹理的行列式符号。
    mat<2, 2> delta_uv{{uv[0] - uv[1], uv[0] - uv[2]}};
    if (std::abs(delta_uv.det()) <= tiny) return {};
    mat<2, 3> edges{{positions[0] - positions[1], positions[0] - positions[2]}};
    auto basis = delta_uv.invert() * edges;
    return {basis[0], basis[1], true};
}

vec3 decode_normal(TGAColor color, double strength) {
    vec3 local{};
    for (int i = 0; i < 3; ++i) local[i] = 2.0 * color[2 - i] / 255 - 1;
    return unit_or_zero({strength * local.x, strength * local.y, local.z});
}

vec3 to_world(const Basis& basis, vec3 n, vec3 local) {
    vec3 N = unit_or_zero(n);
    if (!basis.valid || norm(N) <= tiny || norm(local) <= tiny) return N;
    vec3 T = unit_or_zero(basis.du - (basis.du * N) * N);
    vec3 B = cross(N, T);
    // 退化 UV 或无法确定手性时退回几何法线。
    if (std::abs(B * basis.dv) <= tiny) return N;
    if (B * basis.dv < 0) B = -1 * B;
    return unit_or_zero(local.x * T + local.y * normalized(B) + local.z * N);
}

TGAColor modulate(TGAColor color, double intensity) {
    for (int k = 0; k < 3; ++k) color[k] = byte(color[k] * std::clamp(intensity, 0., 1.));
    return color;
}

TGAColor compose(TGAColor color, double diffuse, double spec, double visibility, double access) {
    // 保留原练习在 8 位底色上合成的结果，便于和历史图逐像素对照。
    for (int k = 0; k < 3; ++k)
        color[k] = byte(color[k] * .25 * access + color[k] * .75 * diffuse * visibility
                        + .30 * 255 * spec * visibility);
    return color;
}

TGAColor encode(vec3 linear_rgb, double exposure) {
    TGAColor out{};
    for (int k = 0; k < 3; ++k) {
        double x = std::max(0., exposure * linear_rgb[k]);
        out[2 - k] = byte(255 * std::pow(x / (1 + x), 1 / 2.2));
    }
    return out;
}
} // namespace raster
