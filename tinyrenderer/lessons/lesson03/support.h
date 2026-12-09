#pragma once
#include "../lesson02/rasterizer.h"
#include "model.h"
#include <limits>
#include <vector>

namespace lesson03
{
using Triangle3 = std::array<vec3, 3>;
using lesson02::rgb;
inline constexpr double epsilon = lesson02::epsilon;

inline vec3 world_to_screen(const vec3& p, int width, int height)
{
    return {(p.x + 1.0) * (width - 1) / 2.0,
            (p.y + 1.0) * (height - 1) / 2.0, p.z};
}

inline lesson02::Triangle xy_triangle(const Triangle3& triangle)
{
    return {{{triangle[0].x, triangle[0].y},
             {triangle[1].x, triangle[1].y},
             {triangle[2].x, triangle[2].y}}};
}

inline TGAColor face_color(int face)
{
    return rgb(60 + (face * 47) % 196, 60 + (face * 83) % 196,
               60 + (face * 131) % 196);
}

inline TGAColor grayscale(double intensity)
{
    const int channel = static_cast<int>(std::lround(
        std::clamp(intensity, 0.0, 1.0) * 255.0));
    return rgb(channel, channel, channel);
}

// 用 filesystem 切换工作目录，避免 Windows 中文路径传入窄字符接口。
class WorkingDirectory
{
    std::filesystem::path previous = std::filesystem::current_path();
public:
    explicit WorkingDirectory(const std::filesystem::path& target)
    { std::filesystem::current_path(target); }
    ~WorkingDirectory()
    {
        std::error_code error;
        std::filesystem::current_path(previous, error);
    }
    WorkingDirectory(const WorkingDirectory&) = delete;
    WorkingDirectory& operator=(const WorkingDirectory&) = delete;
};

inline void save_image(const TGAImage& image, const std::string& filename)
{
    const auto directory = std::filesystem::path(LESSON03_OUTPUT_DIR);
    std::filesystem::create_directories(directory);
    const WorkingDirectory working(directory);
    if (!image.write_tga_file(filename, true, false))
        throw std::runtime_error("Failed to save: " + filename);
    std::cout << "Saved lessons/lesson03/output/" << filename << '\n';
}

inline Model load_model()
{
    const WorkingDirectory working{std::filesystem::path(LESSON03_PROJECT_DIR)};
    Model model("obj/african_head/african_head.obj");
    if (model.nverts() == 0 || model.nfaces() == 0)
        throw std::runtime_error("Model missing or empty.");
    return model;
}
} // namespace lesson03
