#include "pipeline.h"

namespace
{
using namespace lesson05;
void draw_model(const Model& model, bool orbit, bool use_lighting)
{
    TGAImage image(800,600,TGAImage::RGB); DepthBuffer depth(800,600);
    const auto m = model_matrix({0,0,0},radians(-15),0.9);
    const auto v = look_at(orbit ? vec3{2,1,3} : vec3{0,0,3.5}, {0,0,0}, {0,1,0});
    const auto p = perspective(radians(45),800.0/600,0.2,12);
    lesson05::render_model(model,image,depth,m,v,p,{-1,1,2},use_lighting);
    bool covered = false, colored = false;
    for (int y=0;y<600;++y) for (int x=0;x<800;++x)
    {
        const double d = depth.at(x,y);
        if (std::isfinite(d))
        {
            covered = true;
            if (d < -1-epsilon || d > 1+epsilon)
                throw std::runtime_error("G: depth must store -z_ndc within [-1,1]");
        }
        const auto color = image.get(x,y);
        colored = colored || color[0] || color[1] || color[2];
    }
    if (!covered || !colored) throw std::runtime_error("G: model must write depth and visible colors");
    lesson05::save_image(image, !use_lighting ? "03_model_texture.tga"
        : orbit ? "04b_model_orbit.tga" : "04_model_front.tga");
}
} // namespace

int main(int argc,char** argv)
{
    try
    {
        const std::string mode = argc>1 ? argv[1] : "all";
        if (mode != "all" && mode != "texture" && mode != "front" && mode != "orbit")
            throw std::invalid_argument("Usage: lesson05_model [texture|front|orbit|all]");
        const auto model = lesson03::load_model();
        if (model.diffuse().width() <= 0 || model.diffuse().height() <= 0)
            throw std::runtime_error("Diffuse texture missing or empty");
        if (mode == "texture" || mode == "all") draw_model(model,false,false);
        if (mode == "front" || mode == "all") draw_model(model,false,true);
        if (mode == "orbit" || mode == "all") draw_model(model,true,true);
        std::cout << "PASS G: model render smoke check; inspect texture and lighting visually\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
