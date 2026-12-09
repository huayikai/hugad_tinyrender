#include "rasterizer.h"
#include "model.h"

using namespace lesson02;

// 加载基础设施已提供，不要求重新手写 OBJ 解析器。
Model load_model()
{
    const auto previous = std::filesystem::current_path();
    std::filesystem::current_path(std::filesystem::path(LESSON02_PROJECT_DIR));
    try
    {
        const std::string filename = "obj/african_head/african_head.obj";
        if (!std::filesystem::exists(filename))
            throw std::runtime_error("Model file not found: " + filename);
        Model model(filename);
        if (model.nverts() == 0 || model.nfaces() == 0)
            throw std::runtime_error("Model is empty.");
        std::filesystem::current_path(previous);
        return model;
    }
    catch (...)
    {
        std::filesystem::current_path(previous);
        throw;
    }
}

void fill_model(const Model& model, TGAImage& image)
{
    for (int face = 0; face < model.nfaces(); ++face)
    {
        Triangle screen{};
        for (int corner = 0; corner < 3; ++corner)
            screen[corner] = world_to_screen(model.vert(face, corner),
                                            image.width(), image.height());

        // 确定性的面颜色，便于重复运行与对照；颜色与光照、材质无关。
        const TGAColor color = rgb(60 + (face * 47) % 196,
                                   60 + (face * 83) % 196,
                                   60 + (face * 131) % 196);
        // TODO 5：调用你在 exercise.cpp 中实现的 fill_triangle()。
        // 使用 image、screen、color，将第一课的“连三条边”换成“填一个面”。
        fill_triangle(image, screen, color);
    }
}

int main()
{
    try
    {
        const Model model = load_model();
        std::cout << "Vertices: " << model.nverts() << '\n';
        std::cout << "Triangles: " << model.nfaces() << '\n';
        TGAImage image(800, 800, TGAImage::RGB);
        fill_model(model, image);
        save_image(image, "08_model_filled.tga");
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
