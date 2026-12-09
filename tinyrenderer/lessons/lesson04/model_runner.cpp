#include "rasterizer.h"

int main(int argc, char** argv)
{
    try
    {
        const std::string mode = argc > 1 ? argv[1] : "light";
        if (mode != "texture" && mode != "light")
            throw std::invalid_argument("Usage: lesson04_model [texture|light]");
        const Model model = lesson03::load_model();
        if (model.diffuse().width() <= 0 || model.diffuse().height() <= 0)
            throw std::runtime_error("Diffuse texture missing or empty.");
        TGAImage image(800, 800, TGAImage::RGB);
        lesson04::DepthBuffer depth(800, 800);
        lesson04::render_textured_model(model, image, depth, mode == "light", {-1, 1, 2});
        bool covered = false, colored = false;
        for (int y = 0; y < image.height(); ++y)
            for (int x = 0; x < image.width(); ++x)
            {
                covered = covered || std::isfinite(depth.at(x, y));
                const auto c = image.get(x, y);
                colored = colored || c[0] != 0 || c[1] != 0 || c[2] != 0;
            }
        if (!covered || !colored)
            throw std::runtime_error("Model must write depth and visible texture colors.");
        lesson04::save_image(image, mode == "texture" ? "05_model_texture.tga" : "06_model_light.tga");
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
