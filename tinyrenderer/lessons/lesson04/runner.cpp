#include "rasterizer.h"

namespace
{
using namespace lesson04;
void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
bool same(const TGAColor& a, const TGAColor& b)
{ return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }
bool near(double a, double b) { return std::abs(a-b) < 1e-7; }
TGAColor constant_sampler(const TGAImage&, const vec2&)
{ return rgb(101,151,201); }

void check_sampling()
{
    const auto texture = make_corner_texture();
    require(same(sample_nearest(texture, {0,0}), rgb(255,0,0)), "UV(0,0): top-left red");
    require(same(sample_nearest(texture, {1,0}), rgb(0,255,0)), "UV(1,0): top-right green");
    require(same(sample_nearest(texture, {0,1}), rgb(0,0,255)), "UV(0,1): bottom-left blue");
    require(same(sample_nearest(texture, {1,1}), rgb(255,255,0)), "UV(1,1): bottom-right yellow");
    require(same(sample_nearest(texture, {-0.2,1.3}), rgb(0,0,255)), "UV must clamp before sampling");
    require(same(sample_nearest(texture, {0.49,0.49}), rgb(255,0,0)), "Nearest: below midpoint");
    require(same(sample_nearest(texture, {0.5,0.5}), rgb(255,255,0)), "Nearest: midpoint rounds upward");
    TGAImage rectangle(5,3,TGAImage::RGB);
    rectangle.set(3,1,rgb(19,83,147));
    require(same(sample_nearest(rectangle,{0.75,0.5}),rgb(19,83,147)), "Non-square texture indexing");
    TGAImage column(1,3,TGAImage::RGB), row(3,1,TGAImage::RGB), pixel(1,1,TGAImage::RGB);
    column.set(0,1,rgb(11,22,33)); row.set(1,0,rgb(44,55,66)); pixel.set(0,0,rgb(77,88,99));
    require(same(sample_nearest(column,{1,0.5}),rgb(11,22,33)), "1xN texture");
    require(same(sample_nearest(row,{0.5,1}),rgb(44,55,66)), "Nx1 texture");
    require(same(sample_nearest(pixel,{5,-2}),rgb(77,88,99)), "1x1 texture");
    std::cout << "PASS: nearest sampling\n";
}

void check_attributes()
{
    const TriangleUV uv{{{0.1,0.2},{0.9,0.3},{0.2,0.8}}};
    const auto value = interpolate_uv(uv,{0.5,0.25,0.25});
    require(near(value.x,0.325) && near(value.y,0.375), "UV weighted sum must be (0.325,0.375)");
    for (int i=0;i<3;++i)
    {
        vec3 weights{}; weights[i]=1;
        const auto at_vertex = interpolate_uv(uv,weights);
        require(near(at_vertex.x,uv[i].x) && near(at_vertex.y,uv[i].y), "UV corner correspondence");
    }
    const TriangleUV outside{{{-2,3},{0,0},{1,1}}};
    const auto raw = interpolate_uv(outside,{1,0,0});
    require(near(raw.x,-2) && near(raw.y,3), "Interpolation must not clamp UV");
    const auto color = rgb(101,151,201);
    const auto half = modulate(color,0.5);
    require(same(half,rgb(51,76,101)), "Modulation must round, preserving BGR order");
    require(half[3] == color[3] && half.bytespp == color.bytespp, "Preserve alpha and format");
    require(same(modulate(color,-1),rgb(0,0,0)), "Negative light clamps to zero");
    require(same(modulate(color,2),color), "Light above one clamps to one");
    std::cout << "PASS: UV interpolation and color modulation\n";
}

void check_rasterizer()
{
    const auto texture = make_corner_texture();
    Triangle3 triangle{{{2,2,-0.4},{18,2,0.4},{2,14,0}}};
    TriangleUV uv{{{0,1},{1,1},{0,0}}};
    TGAImage image(23,17,TGAImage::RGB); DepthBuffer depth(23,17);
    fill_textured_triangle(image,depth,triangle,uv,texture);
    require(same(image.get(2,2),rgb(0,0,255)), "Bottom-left screen vertex must sample blue");
    require(same(image.get(18,2),rgb(255,255,0)), "Bottom-right screen vertex must sample yellow");
    require(same(image.get(2,14),rgb(255,0,0)), "Top-left screen vertex must sample red");
    require(same(image.get(6,5),rgb(0,0,255)), "Interior must sample interpolated UV");
    require(near(depth.at(6,5),-0.1), "Interpolate z independently of UV");
    require(!std::isfinite(depth.at(22,16)), "Outside pixel must remain untouched");
    std::swap(triangle[1],triangle[2]); std::swap(uv[1],uv[2]);
    TGAImage reversed(23,17,TGAImage::RGB); DepthBuffer reverse_depth(23,17);
    fill_textured_triangle(reversed,reverse_depth,triangle,uv,texture);
    for (int y=0;y<17;++y) for (int x=0;x<23;++x)
        require(same(image.get(x,y),reversed.get(x,y)), "Winding change must preserve texture");

    TGAImage custom(23,17,TGAImage::RGB); DepthBuffer custom_depth(23,17);
    fill_textured_triangle(custom,custom_depth,triangle,uv,texture,0.5,constant_sampler);
    require(same(custom.get(6,5),rgb(51,76,101)), "Use supplied sampler and apply intensity");

    // 黑色近面必须挡住后方纹理；验证共用缓冲和严格比较。
    auto near_triangle = triangle;
    for (auto& p : near_triangle) p.z=0.9;
    fill_textured_triangle(image,depth,near_triangle,uv,texture,0);
    fill_textured_triangle(image,depth,triangle,uv,texture);
    require(same(image.get(6,5),rgb(0,0,0)) && near(depth.at(6,5),0.9), "Dark front face must occlude rear texture");
    fill_textured_triangle(image,depth,near_triangle,uv,texture,1);
    require(same(image.get(6,5),rgb(0,0,0)), "Equal z must preserve previous color");

    TGAImage edge_image(23,17,TGAImage::RGB); DepthBuffer edge_depth(23,17);
    const Triangle3 partial{{{-10,-10,0},{30,-10,0},{-10,30,0}}};
    fill_textured_triangle(edge_image,edge_depth,partial,uv,texture);
    require(std::isfinite(edge_depth.at(0,0)), "Partially outside triangle must render inside portion");
    const Triangle3 degenerate{{{1,1,1},{4,4,1},{8,8,1}}};
    const Triangle3 outside{{{30,30,1},{40,30,1},{30,40,1}}};
    TGAImage empty(23,17,TGAImage::RGB); DepthBuffer empty_depth(23,17);
    fill_textured_triangle(empty,empty_depth,degenerate,uv,texture);
    fill_textured_triangle(empty,empty_depth,outside,uv,texture);
    for (int y=0;y<17;++y) for (int x=0;x<23;++x)
        require(!std::isfinite(empty_depth.at(x,y)), "Degenerate/outside triangle must not write depth");
    std::cout << "PASS: textured rasterizer, orientation and depth\n";
}

void draw_scenes(Sampler sampler)
{
    const auto texture = make_checker_texture();
    const TriangleUV uv{{{0,1},{1,1},{0,0}}};
    const Triangle3 a{{{20,20,0},{300,20,0},{20,180,0}}};
    const Triangle3 b{{{300,20,0},{300,180,0},{20,180,0}}};
    const TriangleUV uv_b{{{1,1},{1,0},{0,0}}};
    TGAImage image(321,201,TGAImage::RGB); DepthBuffer depth(321,201);
    fill_textured_triangle(image,depth,a,uv,texture,1,sampler);
    fill_textured_triangle(image,depth,b,uv_b,texture,1,sampler);
#ifdef LESSON04_BILINEAR
    lesson04::save_image(image,"07_rectangle_bilinear.tga");
#else
    lesson04::save_image(image,"01_rectangle.tga");
    TGAImage triangle_image(321,201,TGAImage::RGB); DepthBuffer td(321,201);
    fill_textured_triangle(triangle_image,td,a,uv,texture,0.5,sampler);
    lesson04::save_image(triangle_image,"02_triangle_half_light.tga");
    TGAImage overlap(321,201,TGAImage::RGB); DepthBuffer od(321,201);
    fill_textured_triangle(overlap,od,a,uv,texture,1,sampler);
    const Triangle3 front{{{60,40,0.8},{260,40,0.8},{160,170,0.8}}};
    fill_textured_triangle(overlap,od,front,uv,texture,0,sampler);
    lesson04::save_image(overlap,"03_dark_occlusion.tga");
    TGAImage partial_image(240,140,TGAImage::RGB); DepthBuffer pd(240,140);
    const Triangle3 partial{{{-60,10,0},{210,-30,0},{100,180,0}}};
    fill_textured_triangle(partial_image,pd,partial,uv,texture,1,sampler);
    lesson04::save_image(partial_image,"04_partial.tga");
#endif
}

#ifdef LESSON04_BILINEAR
void check_bilinear()
{
    const auto texture=make_corner_texture();
    require(same(sample_bilinear(texture,{0.5,0.5}),rgb(128,128,64)), "Bilinear center: RGB(128,128,64)");
    require(same(sample_bilinear(texture,{0.25,0.75}),rgb(96,64,143)), "Bilinear off-center weights");
    require(same(sample_bilinear(texture,{0,0}),rgb(255,0,0)), "Bilinear corner");
    require(same(sample_bilinear(texture,{2,-1}),rgb(0,255,0)), "Bilinear clamp");
    TGAImage column(1,2,TGAImage::RGB); column.set(0,0,rgb(0,0,0)); column.set(0,1,rgb(100,200,50));
    require(same(sample_bilinear(column,{0.7,0.5}),rgb(50,100,25)), "Bilinear 1xN");
    TGAImage row(2,1,TGAImage::RGB); row.set(0,0,rgb(0,0,0)); row.set(1,0,rgb(100,200,50));
    require(same(sample_bilinear(row,{0.5,0.7}),rgb(50,100,25)), "Bilinear Nx1");
    TGAImage pixel(1,1,TGAImage::RGB); pixel.set(0,0,rgb(12,34,56));
    require(same(sample_bilinear(pixel,{1,1}),rgb(12,34,56)), "Bilinear 1x1");
    TGAImage rectangle(3,2,TGAImage::RGB);
    rectangle.set(1,0,rgb(100,0,0)); rectangle.set(2,0,rgb(0,100,0));
    rectangle.set(1,1,rgb(0,0,100)); rectangle.set(2,1,rgb(100,100,100));
    require(same(sample_bilinear(rectangle,{0.75,0.5}),rgb(50,50,50)), "Bilinear non-square texture");
    std::cout << "PASS: bilinear filtering\n";
}
#endif
} // namespace

int main(int argc,char** argv)
{
    try
    {
#ifdef LESSON04_BILINEAR
        check_bilinear();
        draw_scenes(lesson04::sample_bilinear);
#else
        const std::string mode = argc>1 ? argv[1] : "all";
        if (mode!="all" && mode!="sampling" && mode!="attributes")
            throw std::invalid_argument("Usage: lesson04 [sampling|attributes|all]");
        if (mode=="sampling" || mode=="all") check_sampling();
        if (mode=="attributes" || mode=="all") check_attributes();
        if (mode=="all") { check_rasterizer(); draw_scenes(lesson04::sample_nearest); }
#endif
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
