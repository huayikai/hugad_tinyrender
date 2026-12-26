#include "raster/renderer.h"
#include "raster/lighting.h"
#include "raster/occlusion.h"
#include "raster/texture.h"

namespace raster {
Triangle<vec4> transform_face(const Face& face, const Mat4& vp) {
    Triangle<vec4> clip{};
    for (int i = 0; i < 3; ++i) clip[i] = vp * point(face.positions[i]);
    return clip;
}

DepthBuffer shadow_pass(std::span<const Face> faces, const Mat4& light_vp, int size) {
    DepthBuffer shadow(size, size);
    for (const auto& face : faces)
        draw_triangle(transform_face(face, light_vp), shadow);
    return shadow;
}

GBuffer geometry_pass(std::span<const Face> faces, const OrthoCamera& camera) {
    int w = camera.width, h = camera.height;
    DepthBuffer depth(w, h); // 只在本阶段用 −z_ndc 判定最近表面
    GBuffer frame{DepthBuffer(w, h), Grid<Surface>(w, h), camera.to_eye};
    Mat4 vp = camera.projection * camera.view;

    for (const auto& face : faces) {
        const auto& material = face.material;
        Basis basis = derivatives(face.positions, face.uv);
        vec3 flat = face_normal(face.positions);
        draw_triangle(transform_face(face, vp), depth, [&](int x, int y, vec3 weights) {
            // 只会收到通过深度测试的片元。插值、采样和材质处理都在这里完成。
            vec3 world = interpolate(face.positions, weights);
            vec2 uv = interpolate(face.uv, weights);
            vec3 n = fragment_normal(face.normals, weights);
            if (norm(n) <= epsilon) n = flat;
            if (material.normal_map) {
                vec3 local = decode_normal(sample_nearest(*material.normal_map, uv));
                n = to_world(basis, n, local);
            }
            auto color = material.diffuse ? sample_nearest(*material.diffuse, uv) : material.color;
            frame.surfaces.at(x, y) = {world, n, color, material.glossy};
            frame.view_z.at(x, y) = (camera.view * point(world)).z * camera.pixels_per_unit;
        });
    }
    return frame;
}

namespace {
TGAColor gray(double value) {
    auto c = static_cast<std::uint8_t>(std::lround(255 * std::clamp(value, 0., 1.)));
    return {c, c, c, 255};
}

vec3 linear_rgb(TGAColor color) {
    // 演示用 2.2 次幂近似底色解码。法线、深度和可见度不做这个变换。
    vec3 rgb{};
    for (int i = 0; i < 3; ++i) rgb[i] = std::pow(color[2 - i] / 255., 2.2);
    return rgb;
}
} // namespace

Images lighting_pass(const GBuffer& frame, const Grid<double>& access, const DepthBuffer& shadow,
                     const DirectionalLight& light, double exposure) {
    int w = frame.view_z.width(), h = frame.view_z.height();
    if (access.width() != w || access.height() != h)
        throw std::invalid_argument("AO and G-buffer size mismatch");
    auto image = [=] { return TGAImage(w, h, TGAImage::RGB); };
    Images out{image(), image(), image(), image()};
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (!std::isfinite(frame.view_z.at(x, y))) continue;
            const Surface& p = frame.surfaces.at(x, y);
            double a = access.at(x, y);
            double s = visibility(shadow, light.vp, p.world, light.bias);
            double diffuse = lambert(p.normal, light.to_light);
            double spec = p.glossy ? specular(p.normal, light.to_light, frame.to_eye, 48) : 0;
            out.visibility.set(x, y, gray(s));
            out.access.set(x, y, gray(a));
            out.final_color.set(x, y, compose(p.color, diffuse, spec, s, a));

            // 第二路保留浮点亮度，直到最后一次曝光、色调映射和显示编码。
            vec3 rgb = linear_rgb(p.color) * (.25 * a + .75 * diffuse * s)
                     + vec3{1, 1, 1} * (.30 * spec * s);
            out.tone_mapped.set(x, y, encode(rgb, exposure));
        }
    }
    return out;
}
} // namespace raster
