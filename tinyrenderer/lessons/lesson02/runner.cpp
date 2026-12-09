#include "rasterizer.h"
#include <iomanip>

// 已提供的运行与验收场景，无需修改。
using namespace lesson02;

void render_case(const std::string& name, const Triangle& triangle,
                 const TGAColor& color)
{
    TGAImage image(201, 201, TGAImage::RGB);
    fill_triangle(image, triangle, color);
#ifdef LESSON02_HANDWRITTEN
    save_image(image, "handwritten_" + name);
#else
    save_image(image, name);
#endif
}

int main()
{
    try
    {
        const Triangle reference{{{0, 0}, {4, 0}, {0, 4}}};
        vec3 weights{};
        std::cout << std::boolalpha;
        std::cout << "E(A,B,C): " << edge(reference[0], reference[1], reference[2])
                  << " (expected 16)\n";
        const bool valid = barycentric(reference, {1, 1}, weights);
        std::cout << "Non-degenerate: " << valid << " (expected true)\n";
        if (valid)
            std::cout << "Weights at (1,1): " << weights
                      << " (expected 0.5 0.25 0.25)\n";

        const Triangle basic{{{30, 30}, {170, 30}, {100, 170}}};
        render_case("01_triangle.tga", basic, rgb(245, 180, 65));
        render_case("02_reversed.tga", Triangle{{basic[0], basic[2], basic[1]}},
                    rgb(245, 180, 65));
        render_case("03_flat_top.tga", Triangle{{{30, 170}, {100, 30}, {170, 170}}},
                    rgb(70, 180, 245));
        render_case("04_partial.tga", Triangle{{{-60, 40}, {140, 40}, {40, 180}}},
                    rgb(90, 220, 140));
        render_case("05_degenerate.tga", Triangle{{{30, 30}, {100, 100}, {170, 170}}},
                    rgb(255, 255, 255));
        render_case("06_outside.tga", Triangle{{{-90, 20}, {-20, 20}, {-50, 150}}},
                    rgb(255, 255, 255));
        render_case("07_point.tga", Triangle{{{100, 100}, {100, 100}, {100, 100}}},
                    rgb(255, 255, 255));
        std::cout << "Compare images with the checklist in README.md.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
