#pragma once
#include "../lesson04/rasterizer.h"
#include <numbers>

namespace lesson05
{
using Mat4 = mat<4, 4>;
using lesson03::DepthBuffer;
using lesson03::Triangle3;
using lesson04::TriangleUV;
using lesson04::Sampler;
using lesson02::rgb;
inline constexpr double epsilon = lesson02::epsilon;
inline double radians(double degrees) { return degrees * std::numbers::pi / 180.0; }

inline Mat4 identity()
{
    Mat4 result{};
    for (int i = 0; i < 4; ++i) result[i][i] = 1;
    return result;
}

// screen.z 存 -z_ndc，以便继续复用“越大越近”的深度缓冲。
// inv_w 保存投影除法之前的 1 / clip.w，不能从 screen.z 猜测。
struct ProjectedVertex
{
    vec3 screen{};
    double inv_w = 0;
};
using ProjectedTriangle = std::array<ProjectedVertex, 3>;

inline void save_image(const TGAImage& image, const std::string& filename)
{
    const auto directory = std::filesystem::path(LESSON05_OUTPUT_DIR);
    std::filesystem::create_directories(directory);
    const lesson03::WorkingDirectory working(directory);
    if (!image.write_tga_file(filename, true, false))
        throw std::runtime_error("Failed to save: " + filename);
    std::cout << "Saved lessons/lesson05/output/" << filename << '\n';
}
} // namespace lesson05
