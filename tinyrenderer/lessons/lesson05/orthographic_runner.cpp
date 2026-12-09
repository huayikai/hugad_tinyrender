#include "pipeline.h"

int main(int argc, char** argv)
{
    try
    {
        using namespace lesson05;
        const auto p = orthographic(-2,6,-1,3,1,9);
        const auto a = p * vec4{-2,-1,-1,1};
        const auto b = p * vec4{6,3,-9,1};
        const auto c = p * vec4{2,1,-5,1};
        if (norm(a.xyz()-vec3{-1,-1,-1}) > epsilon || std::abs(a.w-1) > epsilon
            || norm(b.xyz()-vec3{1,1,1}) > epsilon || std::abs(b.w-1) > epsilon
            || norm(c.xyz()) > epsilon || std::abs(c.w-1) > epsilon)
            throw std::runtime_error("Optional: orthographic asymmetric bounds and near/far mapping");
        const auto close = p * vec4{3,2,-2,1};
        const auto far = p * vec4{3,2,-8,1};
        if (norm(close.xy()-far.xy()) > epsilon || std::abs(close.w-1) > epsilon || std::abs(far.w-1) > epsilon)
            throw std::runtime_error("Optional: orthographic XY must not shrink with distance");
        std::cout << "PASS: orthographic matrix\n";
        const std::string mode = argc>1 ? argv[1] : "matrix";
        if (mode != "matrix" && mode != "model")
            throw std::invalid_argument("Usage: lesson05_ortho [matrix|model]");
        if (mode == "model")
        {
            const auto model = lesson03::load_model();
            TGAImage image(800,600,TGAImage::RGB); DepthBuffer depth(800,600);
            lesson05::render_model(model,image,depth,model_matrix({},radians(-15),0.9),
                look_at({0,0,3.5},{0,0,0},{0,1,0}),orthographic(-1.5,1.5,-1.125,1.125,0.2,12),{-1,1,2});
            bool covered = false, colored = false;
            for (int y=0;y<600;++y) for (int x=0;x<800;++x)
            {
                covered = covered || std::isfinite(depth.at(x,y));
                const auto color = image.get(x,y);
                colored = colored || color[0] || color[1] || color[2];
            }
            if (!covered || !colored) throw std::runtime_error("Optional model must write depth and colors");
            lesson05::save_image(image,"05_model_orthographic.tga");
        }
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
