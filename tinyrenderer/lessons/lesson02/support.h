#pragma once

#include "geometry.h"
#include "tgaimage.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

namespace lesson02
{
// vec2/vec3 与第一课 vec4 来自同一个 geometry.h。
// 本课的 vec2 表示屏幕坐标，vec3 还可以用来存放三个重心权重。
using Triangle = std::array<vec2, 3>;
inline constexpr double epsilon = 1e-8;

// TGAColor 内部存储顺序为 B、G、R、A，调用此函数时按 R、G、B 传参。
inline TGAColor rgb(int r, int g, int b)
{
    return {static_cast<std::uint8_t>(b), static_cast<std::uint8_t>(g),
            static_cast<std::uint8_t>(r), 255};
}

inline vec2 world_to_screen(const vec4& p, int width, int height)
{
    return {(p.x + 1.0) * (width - 1) / 2.0,
            (p.y + 1.0) * (height - 1) / 2.0};
}

// 复用第一课的路径处理方式；输出目录固定，不受 IDE 工作目录影响。
inline void save_image(const TGAImage& image, const std::string& filename)
{
    const auto directory = std::filesystem::path(LESSON02_OUTPUT_DIR);
    std::filesystem::create_directories(directory);
    const auto previous = std::filesystem::current_path();
    std::filesystem::current_path(directory);
    bool saved = false;
    try
    {
        // 左下角原点、y 向上；不要再手动翻转。
        saved = image.write_tga_file(filename, true, false);
    }
    catch (...)
    {
        std::filesystem::current_path(previous);
        throw;
    }
    std::filesystem::current_path(previous);
    if (!saved) throw std::runtime_error("Failed to save: " + filename);
    std::cout << "Saved lessons/lesson02/output/" << filename << '\n';
}
} // namespace lesson02
