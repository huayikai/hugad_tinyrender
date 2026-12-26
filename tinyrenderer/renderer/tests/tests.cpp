#include "raster/bezier.h"
#include "raster/clip.h"
#include "raster/lighting.h"
#include "raster/mesh.h"
#include "raster/occlusion.h"
#include "raster/renderer.h"
#include "raster/sampling.h"
#include "raster/sdf.h"
#include "raster/texture.h"
#include <iostream>
#include <string_view>

namespace {
using namespace raster;

// Release 配置也执行检查，不依赖 assert。
void check(bool ok, const char* label) {
    if (!ok) throw std::runtime_error(label);
}
bool close(double a, double b) { return std::abs(a - b) < 1e-8; }
bool close(vec3 a, vec3 b) { return norm(a - b) < 1e-8; }

void test_transform() {
    auto model = model_matrix({1, 2, 3}, radians(90), 2);
    check(close((model * point({1, 0, 0})).xyz(), {1, 2, 1}), "model order");
    auto view = look_at({1, 0, 2}, {1, 0, 0}, {0, 1, 0});
    check(close((view * point({1, 0, 2})).xyz(), {}), "eye maps to origin");
    auto p = perspective(radians(90), 2, 1, 10);
    auto corner = project(p * point({2, 1, -1}), 9, 5);
    check(corner && close(corner->xy.x, 8) && close(corner->xy.y, 4)
                 && close(corner->depth, 1), "perspective near corner");
    check(close(project(p * point({0, 0, -10}), 9, 5).value().depth, -1), "far depth");
    check(!project({0, 0, 0, 0}, 9, 5), "reject zero w");
    auto ortho = orthographic(-1, 3, -2, 4, 1, 3);
    check(close((ortho * point({1, 1, -2})).xyz(), {}), "off-center orthographic");
    ClipVertex a{{-2, 0, 0, 1}, {1, 0, 0}}, b{{2, 0, 0, 1}, {0, 1, 0}};
    check(clip_segment(a, b) && close(a.weights, {.75, .25, 0})
          && close(b.weights, {.25, .75, 0}), "clip both endpoints");
    a.position.y = b.position.y = 2;
    check(!clip_segment(a, b) && a.position.x == -1 && b.position.x == 1, "parallel outside");
}

void test_rasterizer() {
    Triangle<vec2> tri{{{0, 0}, {2, 0}, {0, 2}}};
    check(close(barycentric(tri, {.5, .5}).value(), {.5, .25, .25}), "area ratios");
    std::swap(tri[1], tri[2]);
    check(covered(barycentric(tri, {1, 1}).value()), "reversed winding and boundary");
    tri[2] = tri[1];
    check(!barycentric(tri, {}), "degenerate face");
    DepthBuffer depth(9, 9);
    check(depth.test_and_set(1, 2, -3) && !depth.test_and_set(1, 2, -3), "strict depth");
    auto image = depth_image(depth);
    check(image.get(1, 2)[0] == 255 && image.get(2, 1)[0] == 0, "constant depth and background");
    depth.clear();

    // A 在左边界外。中心相对原三角形的屏幕权重为 (1/6, 1/3, 1/2)。
    // 三个 w 分别为 1、2、4。插值属性要校正，插值深度仍保留原权重。
    Triangle<vec4> clip{{{-2, -1, -.6, 1}, {2, -2, .6, 2}, {0, 4, 0, 4}}};
    vec3 center{};
    draw_triangle(clip, depth, [&](int x, int y, vec3 w) {
        if (x == 4 && y == 4) center = w;
    });
    check(close(center, vec3{4, 4, 3} / 11), "original weights after clipping");
    check(close(depth.at(4, 4), 0), "screen-linear depth");
    int calls = 0;
    draw_triangle(clip, depth, [&](int, int, vec3) { ++calls; });
    check(calls == 0, "equal depth skips shading");
    TGAImage lines(9, 9, TGAImage::RGB);
    draw_wireframe(clip, lines, {255, 255, 255, 255});
    check(lines.get(4, 8)[0] == 255 && lines.get(0, 0)[0] == 255, "wireframe clipped endpoints");
}

void test_shading() {
    const vec3 up{0, 0, 1};
    Mat4 m = identity();
    m[0][0] = 2;
    auto n = world_normal(m.invert_transpose(), {1, 1, 0});
    check(close(n * vec3{2, -1, 0}, 0), "normal remains perpendicular");
    check(close(lambert(up, {}), 0) && close(specular(up, 3 * up, up, 16), 1), "light lengths");
    check(close(specular(up, up, {-1, 0, -1}, 32), 0), "back facing specular");
    check(close(gouraud({up, up, -1 * up}, {.2, .3, .5}, up), .5), "Gouraud");
    Triangle<vec3> p{{{}, {1, 0, 0}, {0, 1, 0}}};
    auto basis = derivatives(p, {{{}, {1, 0}, {0, -1}}});
    check(close(to_world(basis, up, {0, 1, 0}), {0, -1, 0}), "mirrored UV");
    check(close(to_world(derivatives(p, {}), up, {}), up), "degenerate UV");
    check(close(decode_normal({255, 0, 0, 255}, 0), up), "flat normal");
    check(encode({1, 0, 0}, 1)[2] == 186, "Reinhard and gamma");

    DepthBuffer map(3, 3);
    map.test_and_set(1, 1, .4);
    map.test_and_set(0, 0, .003);
    check(close(visibility(map, identity(), {}, .004), 8. / 9), "PCF bias");
    check(close(visibility(map, identity(), {-1, -1, 0}, .004), .75), "PCF edge");
    check(close(visibility(map, identity(), {1.1, 0, 0}, 0), 1), "outside shadow map");
    DepthBuffer slope(5, 5);
    for (int y = 0; y < 5; ++y)
        for (int x = 0; x < 5; ++x) slope.test_and_set(x, y, x);
    check(close(accessibility(slope, 2, 2, 2), 1), "tilt cancels across each axis");
    slope.at(2, 2) = -8;
    auto access = ambient_access(slope, 2, .1);
    check(access.at(2, 2) < .2 && close(access.at(2, 2), accessibility(slope, 2, 2, 2)),
          "depth-guided AO filter");
}

void test_texture() {
    TGAImage t(2, 1, TGAImage::RGB);
    t.set(1, 0, {255, 0, 0, 255});
    check(sample_nearest(t, {1.5, -2})[0] == 255, "clamping");
    check(sample_bilinear(t, {.5, 1})[0] == 128, "single-row bilinear");
    Level ramp(8, 2);
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 8; ++x) ramp.at(x, y) = {double(x + y * 8), 0, 1};
    auto levels = build_mipmaps(ramp);
    check(levels.size() == 4 && close(levels.back().at(0, 0), {7.5, 0, 1}), "mip average");
    check(close(lod(levels, {.5, 0}, {}), 2), "texel footprint");
    vec2 uv{-.25, .125};
    auto expected = .5 * (sample_repeat(levels[0], uv) + sample_repeat(levels[1], uv));
    check(close(trilinear(levels, {.75, .125}, .5), expected), "repeat and fractional LOD");
    vec3 sum{};
    for (int i = 0; i < 8; ++i)
        sum = sum + trilinear(levels, uv + vec2{2 * ((i + .5) / 8 - .5), 0}, 1);
    check(close(anisotropic(levels, {uv, {}, {2, 0}}), sum / 8), "anisotropic tap budget");
}

void test_sampling() {
    Triangle<vec2> left{{{.5, -5}, {.5, 6}, {-10, 0}}};
    check(coverage(left, {}) == 5, "rotated sample pattern");
    for (auto mode : {Sampling::MSAA, Sampling::SSAA}) {
        Pixel pixel{};
        int calls = 0;
        auto shade = [&](vec2 p) { ++calls; return vec3{p.x, p.y, 1}; };
        draw_samples(pixel, left, {}, 2, mode, shade);
        draw_samples(pixel, left, {}, 1, mode, shade);
        check(calls == (mode == Sampling::MSAA ? 1 : 2), "shading frequency");
        check(close(resolve(pixel).z, .5) && pixel[1].z == background, "uncovered samples");
        check(close(pixel[0].rgb.x, mode == Sampling::MSAA ? .5 : .375), "shader coordinates");
    }
}

void test_geometry() {
    auto field = [](vec3 p) { return sdf::sphere(p, {}, 1); };
    check(close(sdf::normal(field, {1, 0, 0}, .01), {1, 0, 0}), "field gradient");
    check(close(sdf::box({4, 5, 0}, {}, {1, 1, 1}), 5), "box corner");
    check(close(sdf::subtract(-2, -1), 1) && close(sdf::smooth_min(0, 0, 1), -.25), "CSG");
    bezier::Points points{{}, {1, 1, 0}, {2, 0, 0}};
    check(close(bezier::curve(points, .5), {1, .5, 0}), "de Casteljau");
    check(close(bezier::derivative(points, .5), {2, 0, 0}), "derivative magnitude");
    bezier::Patch patch{};
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) patch[i][j] = {double(j), double(i), 1};
    check(close(bezier::surface(patch, .25, .75), {.75, 2.25, 1}), "patch axis order");

    mesh::Mesh pair{{{0, 0}, {1, 0}, {0, 1}, {1, 1}}, {{0, 1, 2}, {2, 1, 3}}};
    auto topology = mesh::build_topology(pair);
    check(topology.edges[1].twin == 3 && topology.edges[3].twin == 1, "paired half-edges");
    auto split = mesh::loop_subdivide(pair);
    check(split.vertices.size() == 9 && split.faces.size() == 8, "shared edge midpoint");
    check(close(split.vertices[0], {.125, .125, 0}), "boundary weights");
    mesh::Mesh fan{{{0, 0}, {1, 0}, {1, 1}, {0, 1}, {.5, .5, 1}, {3, 3, 3}},
                   {{0, 1, 4}, {1, 2, 4}, {2, 3, 4}, {3, 0, 4}}};
    auto smooth = mesh::smooth(fan, .5);
    check(close(smooth.vertices[4], {.5, .5, .5}) && close(smooth.vertices[5], {3, 3, 3}),
          "simultaneous smoothing and isolated vertex");
}

void test_pipeline() {
    // 两个三角形投到同一片区域。近处的红色面应写进 G-buffer，背光时只剩环境项。
    Face far;
    far.positions = {{{-1, -1, -3}, {1, -1, -3}, {0, 1, -3}}};
    Face near_face = far;
    near_face.material.color = {0, 0, 200, 255};
    for (auto& p : near_face.positions) p.z = -2;
    Face faces[]{near_face, far};
    OrthoCamera eye{9, 9, identity(), orthographic(-1, 1, -1, 1, 1, 4), {0, 0, 1}, 4};
    DirectionalLight light{eye.projection, {0, 0, 1}};
    auto shadow = shadow_pass(faces, light.vp, 9);
    auto frame = geometry_pass(faces, eye);
    check(close(frame.view_z.at(4, 4), -8) && close(shadow.at(4, 4), 1. / 3), "depth spaces");
    auto access = ambient_access(frame.view_z, 2, 1);
    auto lit = lighting_pass(frame, access, shadow, light);
    check(lit.final_color.get(4, 4)[2] == 200 && lit.final_color.get(4, 4)[1] == 0,
          "front triangle wins");
    check(lit.final_color.get(0, 8)[2] == 0, "background stays black");
    shadow.fill(1);
    auto blocked = lighting_pass(frame, access, shadow, light);
    check(blocked.final_color.get(4, 4)[2] == 50, "ambient survives shadow");
    check(blocked.tone_mapped.get(4, 4)[2] < lit.tone_mapped.get(4, 4)[2], "linear lighting");
}
} // namespace

int main(int argc, char** argv) try {
    struct Test { std::string_view name; void (*run)(); };
    const Test groups[] = {{"transform", test_transform}, {"rasterizer", test_rasterizer},
                           {"shading", test_shading}, {"texture", test_texture},
                           {"sampling", test_sampling}, {"geometry", test_geometry},
                           {"pipeline", test_pipeline}};
    bool ran = false;
    for (const auto& group : groups) {
        if (argc > 1 && group.name != argv[1]) continue;
        group.run();
        ran = true;
        std::cout << group.name << " PASS\n";
    }
    if (!ran) throw std::invalid_argument("Unknown test group");
    return 0;
} catch (const std::exception& error) {
    std::cerr << "FAIL: " << error.what() << '\n';
    return 1;
}
