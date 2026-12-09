#include "support.h"

// 练习 01：三维点到屏幕坐标，再绘制三角形线框。
// 输入约定：x、y 在 [-1, 1] 内，width、height 均大于 1。
// 屏幕约定：左下角为原点，x 向右、y 向上；本阶段不使用 z。
point2D world_to_screen(const point3D& p, int width, int height)
{
    point2D result;

    // TODO 1：填写 result.x 和 result.y 的映射表达式。
    // 保留浮点坐标，取整交给已有的 draw()。
    // result.x = ...;
    // result.y = ...;
    result.x = (p.x + 1) * (width - 1) / 2;
    result.y = (p.y + 1) * (height - 1) / 2;

    return result;
}

int main()
{
    try
    {
        constexpr int width = 101;
        constexpr int height = 101;
        TGAImage image(width, height, TGAImage::RGB);

        const point3D a{-0.5, -0.5, 0.0};
        const point3D b{ 0.5, -0.5, 0.0};
        const point3D c{ 0.0,  0.5, 0.0};

        const point2D screen_a = world_to_screen(a, width, height);
        const point2D screen_b = world_to_screen(b, width, height);
        const point2D screen_c = world_to_screen(c, width, height);

        std::cout << "A: " << screen_a.x << ", " << screen_a.y << '\n';
        std::cout << "B: " << screen_b.x << ", " << screen_b.y << '\n';
        std::cout << "C: " << screen_c.x << ", " << screen_c.y << '\n';

        // TODO 2：调用三次 draw()，连接 A-B、B-C、C-A，颜色使用 white。

        draw(image, screen_a, screen_b, white);
        draw(image, screen_b, screen_c, white);
        draw(image, screen_c, screen_a, white);

        return save_image(image, "triangle.tga");
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
