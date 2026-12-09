#include "support.h"

// 知识点示例：把已经手算过的像素 (25, 90) 画出来。
// 本例演示接口与图片方向；坐标映射公式和三角形连接留给练习。
int main()
{
    try
    {
        TGAImage image(101, 101, TGAImage::RGB);
        const point3D model_point{-0.5, 0.8, 0.2};
        const point2D screen_point{25.0, 90.0};

        std::cout << "Model: " << model_point.x << ", " << model_point.y
                  << ", " << model_point.z << '\n';
        std::cout << "Screen: " << screen_point.x << ", " << screen_point.y << '\n';

        image.set(static_cast<int>(std::round(screen_point.x)),
                  static_cast<int>(std::round(screen_point.y)), white);

        return save_image(image, "projection_example.tga");
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
