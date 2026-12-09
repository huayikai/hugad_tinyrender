#include "support.h"

int main()
{
    try
    {
        const auto texture = lesson04::make_checker_texture();
        lesson04::save_image(texture, "00_texture.tga", true);
        const auto corner = texture.get(0, 0);
        std::cout << "Texture: " << texture.width() << " x " << texture.height()
                  << "\nTop-left RGB: " << int(corner[2]) << ' '
                  << int(corner[1]) << ' ' << int(corner[0])
                  << "\nTGAColor indexes are B, G, R.\n"
                  << "Texture row 0 is TOP; screen row 0 is BOTTOM.\n"
                  << "Model::uv(face,corner) already flips OBJ v.\n";
        // 仅演示纹理内存和颜色接口，不含采样或插值答案。
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
