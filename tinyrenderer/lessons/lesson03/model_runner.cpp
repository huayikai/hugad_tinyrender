#include "rasterizer.h"

using namespace lesson03;

namespace
{
void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
#ifndef LESSON03_DEPTH_VIEW
void check_lighting()
{
    Triangle3 face{{{0, 0, 0}, {2, 0, 0}, {0, 3, 0}}};
    require(std::abs(face_intensity(face, {0, 0, 5}) - 1.0) < 1e-7,
            "Lighting check: front-lit face must be 1");
    require(std::abs(face_intensity(face, {0, 3, 4}) - 0.8) < 1e-7,
            "Lighting check: normalize both normal and light direction");
    require(std::abs(face_intensity(face, {1, 0, 0})) < 1e-7,
            "Lighting check: tangent light must give 0");
    std::swap(face[1], face[2]);
    require(std::abs(face_intensity(face, {0, 0, 1})) < 1e-7,
            "Lighting check: back-lit face must give 0");
    face[2] = face[1];
    require(face_intensity(face, {0, 0, 1}) == 0,
            "Lighting check: degenerate face must give 0");
    std::cout << "PASS: face lighting\n";
}
#else
void check_depth_view()
{
    DepthBuffer depth(4, 2);
    auto image = depth_to_image(depth);
    require(image.width() == 4 && image.height() == 2, "Depth view must preserve dimensions");
    for (int y = 0; y < 2; ++y)
        for (int x = 0; x < 4; ++x)
            for (int c = 0; c < 3; ++c)
                require(image.get(x, y)[c] == 0, "Empty depth view must be black");
    depth.test_and_set(2, 0, -0.4);
    image = depth_to_image(depth);
    for (int c = 0; c < 3; ++c)
        require(image.get(2, 0)[c] == 255, "Constant finite depth must be white");
    depth.test_and_set(3, 1, 0.4);
    depth.test_and_set(1, 1, 0.0);
    image = depth_to_image(depth);
    for (int c = 0; c < 3; ++c)
    {
        require(image.get(2, 0)[c] == 0 && image.get(3, 1)[c] == 255,
                "Depth view must map farther to black, nearer to white");
        require(image.get(1, 1)[c] == 128, "Midpoint depth must map to gray 128");
    }
    require(depth.at(2, 0) == -0.4 && depth.at(3, 1) == 0.4,
            "Depth view must not modify input");
    std::cout << "PASS: depth visualization\n";
}
#endif
} // namespace

int main(int argc, char** argv)
{
    try
    {
#ifdef LESSON03_DEPTH_VIEW
        check_depth_view();
        const Model model = load_model();
        TGAImage image(800, 800, TGAImage::RGB);
        DepthBuffer depth(800, 800);
        render_model(model, image, depth, false, {0, 0, 1});
        save_image(depth_to_image(depth), "09_depth.tga");
#else
        const std::string mode = argc > 1 ? argv[1] : "light";
        if (mode != "color" && mode != "light")
            throw std::invalid_argument("Usage: lesson03_model [color|light]");
        const bool use_lighting = mode == "light";
        if (use_lighting) check_lighting();
        const Model model = load_model();
        TGAImage image(800, 800, TGAImage::RGB);
        DepthBuffer depth(800, 800);
        render_model(model, image, depth, use_lighting, {-1, 1, 2});
        bool any_fragment = false;
        for (int y = 0; y < depth.height(); ++y)
            for (int x = 0; x < depth.width(); ++x)
                any_fragment = any_fragment || std::isfinite(depth.at(x, y));
        require(any_fragment, "Model render did not write any depth");
        save_image(image, use_lighting ? "08_model_light.tga" : "07_model_color.tga");
#endif
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
