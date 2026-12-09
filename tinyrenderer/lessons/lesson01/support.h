#pragma once

#include "tgaimage.h"
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

// 本课提供的类型与基础设施，无需修改。
struct point2D
{
    double x = 0.0;
    double y = 0.0;
};

struct point3D
{
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
};

inline constexpr TGAColor white = {255, 255, 255, 255};

// 沿用你在第 0 课实现的画线方法。
inline void draw(TGAImage& image, point2D start, point2D end, const TGAColor& color)
{
    if (start.x == end.x && start.y == end.y)
    {
        image.set(static_cast<int>(std::round(start.x)),
                  static_cast<int>(std::round(start.y)), color);
        return;
    }
    if (end.x < start.x) std::swap(start, end);
    if (std::abs(start.x - end.x) > std::abs(start.y - end.y))
    {
        double k = (start.y - end.y) / (start.x - end.x);
        int x0 = static_cast<int>(std::round(start.x));
        int x1 = static_cast<int>(std::round(end.x));
        for (int i = x0; i <= x1; i++)
        {
            double temp = start.y + k * (i - start.x);
            image.set(i, static_cast<int>(std::round(temp)), color);
        }
    }
    else
    {
        if (start.y > end.y) std::swap(start, end);
        double k = (start.x - end.x) / (start.y - end.y);
        int y0 = static_cast<int>(std::round(start.y));
        int y1 = static_cast<int>(std::round(end.y));
        for (int j = y0; j <= y1; ++j)
        {
            double x = start.x + k * (j - start.y);
            image.set(static_cast<int>(std::round(x)), j, color);
        }
    }
}

// 固定保存到本课 output 目录，避免 IDE 的工作目录影响图片位置。
// 本课统一 y 轴向上。当前 TGAImage 的 vflip=true 标记左下角原点。
inline int save_image(const TGAImage& image, const std::string& filename)
{
    const auto output_dir = std::filesystem::path(LESSON_OUTPUT_DIR);
    std::filesystem::create_directories(output_dir);
    const auto previous_dir = std::filesystem::current_path();
    std::filesystem::current_path(output_dir);
    bool saved = false;
    try
    {
        saved = image.write_tga_file(filename, true, false);
    }
    catch (...)
    {
        std::filesystem::current_path(previous_dir);
        throw;
    }
    std::filesystem::current_path(previous_dir);
    if (!saved)
    {
        std::cerr << "Failed to save image.\n";
        return 1;
    }
    std::cout << "Saved lessons/lesson01/output/" << filename << '\n';
    return 0;
}
