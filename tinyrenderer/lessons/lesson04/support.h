#pragma once
#include "../lesson03/rasterizer.h"

namespace lesson04
{
using TriangleUV = std::array<vec2, 3>;
using lesson03::Triangle3;
using lesson03::DepthBuffer;
using lesson02::rgb;
inline constexpr double epsilon = lesson02::epsilon;

// 纹理内存的 y=0 是顶行；画布的 y=0 仍是底行，两者用途不同。
inline TGAImage make_corner_texture()
{
    TGAImage texture(2, 2, TGAImage::RGB);
    texture.set(0, 0, rgb(255, 0, 0));
    texture.set(1, 0, rgb(0, 255, 0));
    texture.set(0, 1, rgb(0, 0, 255));
    texture.set(1, 1, rgb(255, 255, 0));
    return texture;
}

inline TGAImage make_checker_texture()
{
    TGAImage texture(64, 32, TGAImage::RGB);
    for (int y = 0; y < texture.height(); ++y)
        for (int x = 0; x < texture.width(); ++x)
        {
            const bool bright = ((x / 8) + (y / 8)) % 2 == 0;
            texture.set(x, y, bright ? rgb(230, 230, 230) : rgb(45, 45, 45));
        }
    // 四角色块用来识别上下、左右是否颠倒。
    for (int y = 0; y < 6; ++y)
        for (int x = 0; x < 6; ++x)
        {
            texture.set(x, y, rgb(255, 0, 0));
            texture.set(texture.width()-1-x, y, rgb(0, 255, 0));
            texture.set(x, texture.height()-1-y, rgb(0, 0, 255));
            texture.set(texture.width()-1-x, texture.height()-1-y, rgb(255, 255, 0));
        }
    return texture;
}

inline void save_image(const TGAImage& image, const std::string& filename,
                       bool texture_rows = false)
{
    const auto directory = std::filesystem::path(LESSON04_OUTPUT_DIR);
    std::filesystem::create_directories(directory);
    const lesson03::WorkingDirectory working(directory);
    // texture_rows=true: 纹理首行为顶部；否则画布首行为底部。
    if (!image.write_tga_file(filename, !texture_rows, false))
        throw std::runtime_error("Failed to save: " + filename);
    std::cout << "Saved lessons/lesson04/output/" << filename << '\n';
}
} // namespace lesson04
