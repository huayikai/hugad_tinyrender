#include "raster/renderer.h"
#include "raster/lighting.h"
#include "raster/occlusion.h"
#include "model.h"
#include <filesystem>
#include <iostream>
#include <string_view>

namespace fs = std::filesystem;
using namespace raster;

namespace {
std::vector<Face> make_scene(const Model& model, const TGAImage& normal_map) {
    const auto transform = model_matrix({}, radians(-12), 1);
    const auto normal_matrix = transform.invert_transpose();
    std::vector<Face> faces;
    faces.reserve(model.nfaces() + 2);
    for (int f = 0; f < model.nfaces(); ++f) {
        Face face;
        for (int i = 0; i < 3; ++i) {
            // OBJ 的位置、法线和纹理可能使用不同的下标，都要按面角提取。
            face.positions[i] = (transform * model.vert(f, i)).xyz();
            face.normals[i] = world_normal(normal_matrix, model.normal(f, i).xyz());
            face.uv[i] = model.uv(f, i);
        }
        face.material = {{}, &model.diffuse(), &normal_map, true};
        faces.push_back(face);
    }
    // 地面只提供位置和常量底色，几何阶段会根据绕序计算平面法线。
    vec3 a{-3, -1, -3}, b{3, -1, -3}, c{3, -1, 3}, d{-3, -1, 3};
    Material floor{{169, 185, 192, 255}};
    faces.push_back({{a, c, b}, {}, {}, floor});
    faces.push_back({{a, d, c}, {}, {}, floor});
    return faces;
}

void save(const TGAImage& image, const char* filename) {
    if (!image.write_tga_file(filename, true, false))
        throw std::runtime_error(std::string("Cannot write ") + filename);
    std::cout << "output/" << filename << '\n';
}

void save_intermediates(const GBuffer& frame, const DirectionalLight& light) {
    int w = frame.view_z.width(), h = frame.view_z.height();
    TGAImage normals(w, h, TGAImage::RGB), base(w, h, TGAImage::RGB);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            if (!std::isfinite(frame.view_z.at(x, y))) continue;
            const auto& p = frame.surfaces.at(x, y);
            TGAColor n{};
            for (int i = 0; i < 3; ++i)
                n[2 - i] = static_cast<std::uint8_t>(127.5 * (1 + p.normal[i]));
            normals.set(x, y, n);
            base.set(x, y, modulate(p.color, .25 + .75 * lambert(p.normal, light.to_light)));
        }
    }
    save(normals, "03_normal.tga");
    save(base, "04_base.tga");
}

// 冒烟测试走一遍真实模型，但不写文件。只统计有表面的像素，防止背景黑色掩盖错误。
void check_frame(const GBuffer& frame, const Images& images) {
    int filled = 0, shadowed = 0, lit = 0, occluded = 0, colored = 0;
    for (int y = 0; y < frame.view_z.height(); ++y) {
        for (int x = 0; x < frame.view_z.width(); ++x) {
            if (!std::isfinite(frame.view_z.at(x, y))) continue;
            ++filled;
            shadowed += images.visibility.get(x, y)[0] < 128;
            lit += images.visibility.get(x, y)[0] == 255;
            occluded += images.access.get(x, y)[0] < 230;
            colored += images.final_color.get(x, y)[2] > 20;
        }
    }
    if (filled < 10000 || !shadowed || !lit || !occluded || colored < 10000)
        throw std::runtime_error("Incomplete model, lighting or ambient occlusion");
    std::cout << "Model PASS (" << filled << " covered pixels)\n";
}
} // namespace

int main(int argc, char** argv) try {
    bool check = argc == 2 && std::string_view(argv[1]) == "--check";
    if (argc > 1 && !check) throw std::invalid_argument("Usage: raster_demo [--check]");

    // 旧读写器接受窄字符串。只在可执行程序入口切换路径，核心库不修改进程工作目录。
    const fs::path root(RASTER_ROOT);
    fs::current_path(root.parent_path());
    Model model("obj/african_head/african_head.obj");
    TGAImage normal_map;
    if (!model.nfaces() || !model.diffuse().width() ||
        !normal_map.read_tga_file("obj/african_head/african_head_nm_tangent.tga"))
        throw std::runtime_error("Missing head model or textures");
    const auto faces = make_scene(model, normal_map);

    const vec3 target{0, -.15, 0}, eye{1.2, 1.05, 3.7};
    const OrthoCamera camera{641, 513, look_at(eye, target, {0, 1, 0}),
                             orthographic(-1.6, 1.6, -1.28, 1.28, .1, 14),
                             normalized(eye - target), 200};
    const vec3 L = normalized(vec3{-1.2, 1.6, .8});
    const DirectionalLight light{orthographic(-2.5, 2.5, -2.5, 2.5, .1, 10)
                                 * look_at(5 * L, {}, {0, 1, 0}), L};

    // 复习时从这四行开始。只改光源时，可复用 frame 和 access。
    auto shadow = shadow_pass(faces, light.vp, 512);
    auto frame = geometry_pass(faces, camera);
    auto access = ambient_access(frame.view_z, 12, 3);
    auto images = lighting_pass(frame, access, shadow, light, 1.5);
    if (check) {
        check_frame(frame, images);
        return 0;
    }

    fs::create_directories(root / "output");
    fs::current_path(root / "output");
    TGAImage wire(camera.width, camera.height, TGAImage::RGB);
    for (const auto& face : faces)
        draw_wireframe(transform_face(face, camera.projection * camera.view), wire, {215, 230, 240, 255});
    save(wire, "00_wireframe.tga");
    save(depth_image(shadow), "01_light.tga");
    save(depth_image(frame.view_z), "02_camera.tga");
    save_intermediates(frame, light);
    save(images.visibility, "05_visibility.tga");
    save(images.access, "06_access.tga");
    save(images.final_color, "07_final.tga");
    save(images.tone_mapped, "08_tonemapped.tga");
    return 0;
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
