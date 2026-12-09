#include "pipeline.h"

namespace
{
using namespace lesson05;
void require(bool condition, const char* message)
{
    if (!condition) throw std::runtime_error(message);
}
bool near(double a, double b) { return std::abs(a - b) < 1e-7; }
bool near3(const vec3& a, const vec3& b) { return norm(a - b) < 1e-7; }
bool same(const TGAColor& a, const TGAColor& b)
{ return a[0] == b[0] && a[1] == b[1] && a[2] == b[2]; }
bool same_with_rounding(const TGAColor& a, const TGAColor& b)
{
    for (int i=0;i<3;++i)
        if (std::abs(int(a[i])-int(b[i])) > 1) return false;
    return true;
}

void check_transform()
{
    const auto m = model_matrix({3, -2, 5}, radians(90), 2);
    const auto origin = m * vec4{0, 0, 0, 1};
    require(near3(origin.xyz(), {3, -2, 5}) && near(origin.w, 1), "A: origin must move to offset");
    const auto point = m * vec4{1, 0, 0, 1};
    require(near3(point.xyz(), {3, -2, 3}) && near(point.w, 1), "A: apply scale, then Y rotation, then translation");
    const auto direction = m * vec4{1, 0, 0, 0};
    require(near3(direction.xyz(), {0, 0, -2}) && near(direction.w, 0), "A: translation must not move a direction");
    require(near3((m * vec4{0, 1, 0, 0}).xyz(), {0, 2, 0}), "A: uniform scale includes Y");
    const auto plain = model_matrix({0, 0, 0}, 0, 1) * vec4{-2, 4, 7, 1};
    require(near3(plain.xyz(), {-2, 4, 7}) && near(plain.w, 1), "A: identity case");
    const auto negative = model_matrix({0, 0, 0}, radians(-90), 1) * vec4{1, 0, 0, 0};
    require(near3(negative.xyz(), {0, 0, 1}), "A: negative angle");
    std::cout << "PASS A: model transform and column-vector order\n";
}

void check_camera()
{
    const auto v = look_at({1, 2, 3}, {1, 2, 2}, {0, 1, 0});
    const auto eye = v * vec4{1, 2, 3, 1};
    require(near3(eye.xyz(), {0, 0, 0}) && near(eye.w, 1), "B: eye must map to camera origin");
    require(near3((v * vec4{1, 2, 2, 1}).xyz(), {0, 0, -1}), "B: target must be on negative Z axis");
    require(near3((v * vec4{2, 3, 1, 1}).xyz(), {1, 1, -2}), "B: translated camera axes");
    const auto side = look_at({3, 0, 0}, {0, 0, 0}, {0, 1, 0});
    require(near3((side * vec4{0, 0, 0, 1}).xyz(), {0, 0, -3}), "B: side camera target distance");
    require(near3((side * vec4{3, 0, -1, 1}).xyz(), {1, 0, 0}), "B: camera right orientation");
    const vec3 e{2, 3, 4}, t{-1, 0.5, 0};
    const auto arbitrary = look_at(e, t, {0.2, 2, 0.1});
    require(near3((arbitrary * vec4{e.x, e.y, e.z, 1}).xyz(), {}), "B: arbitrary eye translation");
    require(near3((arbitrary * vec4{t.x, t.y, t.z, 1}).xyz(), {0, 0, -norm(t-e)}), "B: normalize camera basis");
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            require(near(arbitrary[i].xyz() * arbitrary[j].xyz(), i == j ? 1 : 0), "B: orthonormal camera rows");
    require(near(arbitrary[3][0], 0) && near(arbitrary[3][1], 0)
        && near(arbitrary[3][2], 0) && near(arbitrary[3][3], 1), "B: affine bottom row");
    std::cout << "PASS B: camera basis and translation\n";
}

void check_projection()
{
    const auto p = perspective(radians(90), 2, 1, 9);
    const auto n = p * vec4{2, 1, -1, 1};
    const auto f = p * vec4{0, 0, -9, 1};
    require(near(n.w, 1) && near3(n.xyz()/n.w, {1, 1, -1}), "C: near-plane corner and aspect ratio");
    require(near(f.w, 9) && near(f.z/f.w, 1), "C: far plane maps to +1");
    const auto middle = p * vec4{1, 0.5, -2, 1};
    require(near(middle.w, 2) && near3(middle.xyz()/middle.w, {0.25, 0.25, 0.125}), "C: interior depth and perspective shrink");
    const auto narrow = perspective(radians(60), 1, 0.5, 20) * vec4{1, 0, -2, 1};
    require(near(narrow.x/narrow.w, std::sqrt(3.0)/2), "C: field of view uses radians and half angle");

    ProjectedVertex result{};
    require(project_vertex({2, -1, 0.5, 2}, 201, 101, result), "D: valid homogeneous point");
    require(near3(result.screen, {200, 25, -0.25}) && near(result.inv_w, 0.5), "D: divide, viewport and reversed depth sign");
    require(project_vertex({4, 0, 0, 1}, 201, 101, result) && near(result.screen.x, 500), "D: X outside NDC must survive");
    require(project_vertex({0, -3, 0, 1}, 201, 101, result) && near(result.screen.y, -100), "D: Y outside NDC must survive");
    require(project_vertex({-1, -1, -1, 1}, 201, 101, result)
        && near3(result.screen, {0, 0, 1}), "D: viewport lower corner and near depth");
    require(project_vertex({1, 1, 1, 1}, 201, 101, result)
        && near3(result.screen, {200, 100, -1}), "D: viewport upper corner and far depth");
    require(project_vertex({0, 0, 1 + epsilon/2, 1}, 201, 101, result)
        && near(result.screen.z, -(1 + epsilon/2)), "D: depth boundary tolerance");
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();
    const std::array<vec4, 8> invalid{{{0,0,0,0}, {0,0,0,-1}, {0,0,0,epsilon/2},
        {0,0,1.1,1}, {0,0,-1.1,1}, {inf,0,0,1}, {0,nan,0,1}, {0,0,0,inf}}};
    for (const auto& clip : invalid)
    {
        result = {{7, 8, 9}, 10};
        require(!project_vertex(clip, 201, 101, result), "D: reject invalid W, nonfinite values and depth outside frustum");
        require(near3(result.screen, {7,8,9}) && near(result.inv_w, 10), "D: rejection must not alter output");
    }
    std::cout << "PASS C-D: perspective, homogeneous division and viewport\n";
}

void check_interpolation()
{
    require(near3(perspective_weights({0.2, 0.3, 0.5}, {1, 0.5, 0.25}), {8.0/19, 6.0/19, 5.0/19}),
        "E: perspective weights must be (8,6,5)/19");
    require(near3(perspective_weights({0.2,0.3,0.5}, {0.7,0.7,0.7}), {0.2,0.3,0.5}), "E: equal W reduces to screen interpolation");
    require(near3(perspective_weights({0.2,0.3,0.5}, {4,2,1}), perspective_weights({0.2,0.3,0.5}, {1,0.5,0.25})),
        "E: common inverse-W scale must cancel");
    for (int i = 0; i < 3; ++i)
    {
        vec3 unit{}; unit[i] = 1;
        require(near3(perspective_weights(unit, {1, 0.5, 0.25}), unit), "E: preserve vertex attribute");
    }
    std::cout << "PASS E: perspective attribute weights\n";
}

TGAColor uv_sampler(const TGAImage&, const vec2& uv)
{ return rgb(static_cast<int>(std::lround(255*uv.x)), static_cast<int>(std::lround(255*uv.y)), 90); }

void check_raster()
{
    const auto texture = lesson04::make_corner_texture();
    ProjectedTriangle triangle{{{{2,2,0.8},1}, {{18,2,-0.4},0.5}, {{2,14,0.2},0.25}}};
    TriangleUV uv{{{0,0}, {1,0}, {0,1}}};
    TGAImage image(23,17,TGAImage::RGB), affine(23,17,TGAImage::RGB);
    DepthBuffer depth(23,17), affine_depth(23,17);
    fill_projected_triangle(image,depth,triangle,uv,texture,1,true,uv_sampler);
    fill_projected_triangle(affine,affine_depth,triangle,uv,texture,1,false,uv_sampler);
    require(same(image.get(6,5),rgb(46,23,90)), "F: interior UV must use perspective weights");
    require(same(affine.get(6,5),rgb(64,64,90)), "F: affine comparison must use screen weights");
    require(near(depth.at(6,5),0.35) && near(affine_depth.at(6,5),0.35), "F: NDC depth uses screen weights, not UV weights");
    require(same(image.get(18,2),rgb(255,0,90)) && same(image.get(2,14),rgb(0,255,90)), "F: preserve vertex UV");
    require(!std::isfinite(depth.at(22,16)), "F: outside pixel untouched");
    std::swap(triangle[1], triangle[2]); std::swap(uv[1], uv[2]);
    TGAImage reversed(23,17,TGAImage::RGB); DepthBuffer rd(23,17);
    fill_projected_triangle(reversed,rd,triangle,uv,texture,1,true,uv_sampler);
    for (int y=0;y<17;++y) for (int x=0;x<23;++x)
    {
        // 角点重排可能让半整数落在两侧，8 位通道允许相差 1。
        require(same_with_rounding(image.get(x,y),reversed.get(x,y)), "F: winding change preserves image within rounding tolerance");
        require(near(depth.at(x,y),rd.at(x,y)) || (!std::isfinite(depth.at(x,y)) && !std::isfinite(rd.at(x,y))),
            "F: winding change preserves depth");
    }
    auto front = triangle;
    for (auto& vertex : front) vertex.screen.z = 0.95;
    fill_projected_triangle(image,depth,front,uv,texture,0,true,uv_sampler);
    fill_projected_triangle(image,depth,triangle,uv,texture,1,true,uv_sampler);
    require(same(image.get(6,5),rgb(0,0,0)) && near(depth.at(6,5),0.95), "F: dark near surface must occlude");
    fill_projected_triangle(image,depth,front,uv,texture,1,true,uv_sampler);
    require(same(image.get(6,5),rgb(0,0,0)), "F: equal depth must preserve old color");
    TGAImage half(23,17,TGAImage::RGB); DepthBuffer hd(23,17);
    fill_projected_triangle(half,hd,triangle,uv,texture,0.5,true,uv_sampler);
    // sampler 先输出 RGB(46,23,90)，modulate 再取整，因此绿通道为 12。
    require(same(half.get(6,5),rgb(23,12,45)), "F: sampler and intensity modulation");

    TGAImage partial(23,17,TGAImage::RGB); DepthBuffer pd(23,17);
    const ProjectedTriangle offscreen{{{{-10,-10,0},1}, {{30,-10,0},0.5}, {{-10,30,0},0.25}}};
    fill_projected_triangle(partial,pd,offscreen,uv,texture);
    require(std::isfinite(pd.at(0,0)), "F: retain visible part of offscreen triangle");
    TGAImage empty(23,17,TGAImage::RGB); DepthBuffer ed(23,17);
    const ProjectedTriangle line{{{{1,1,0},1}, {{4,4,0},1}, {{8,8,0},1}}};
    const ProjectedTriangle outside{{{{30,30,0},1}, {{40,30,0},1}, {{30,40,0},1}}};
    fill_projected_triangle(empty,ed,line,uv,texture);
    fill_projected_triangle(empty,ed,outside,uv,texture);
    for (int y=0;y<17;++y) for (int x=0;x<23;++x)
        require(!std::isfinite(ed.at(x,y)), "F: degenerate/outside triangle must not write depth");
    std::cout << "PASS F: perspective UV, linear NDC depth and rasterization\n";
}

void draw_board(bool correct_uv, bool opposite_diagonal = false)
{
    // 四点位于同一个平面：远端更高、更远。纹理 v=0 对应远端顶边。
    const std::array<vec4,4> positions{{{-1,-0.8,-2,1}, {1,-0.8,-2,1}, {1,0.8,-6,1}, {-1,0.8,-6,1}}};
    const std::array<vec2,4> uv{{{0,1},{1,1},{1,0},{0,0}}};
    const std::array<std::array<int,3>,2> indices = opposite_diagonal
        ? std::array<std::array<int,3>,2>{{{0,1,3},{1,2,3}}}
        : std::array<std::array<int,3>,2>{{{0,1,2},{0,2,3}}};
    TGAImage image(640,480,TGAImage::RGB); DepthBuffer depth(640,480);
    const auto texture = lesson04::make_checker_texture();
    const auto projection = perspective(radians(60),640.0/480,0.5,10);
    for (const auto& face : indices)
    {
        ProjectedTriangle triangle{}; TriangleUV triangle_uv{};
        for (int i=0;i<3;++i)
        {
            require(project_vertex(projection*positions[face[i]],640,480,triangle[i]), "Board vertex must be visible");
            triangle_uv[i] = uv[face[i]];
        }
        fill_projected_triangle(image,depth,triangle,triangle_uv,texture,1,correct_uv);
    }
    lesson05::save_image(image,opposite_diagonal ? "02b_board_other_diagonal.tga"
        : correct_uv ? "02_board_perspective_uv.tga" : "01_board_affine_uv.tga");
}
} // namespace

int main(int argc, char** argv)
{
    try
    {
        const std::string mode = argc > 1 ? argv[1] : "all";
        if (mode != "all" && mode != "transform" && mode != "camera" && mode != "projection"
            && mode != "interpolation" && mode != "raster")
            throw std::invalid_argument("Usage: lesson05 [transform|camera|projection|interpolation|raster|all]");
        if (mode == "transform" || mode == "all") check_transform();
        if (mode == "camera" || mode == "all") check_camera();
        if (mode == "projection" || mode == "all") check_projection();
        if (mode == "interpolation" || mode == "all") check_interpolation();
        if (mode == "raster" || mode == "all") check_raster();
        if (mode == "all") { draw_board(false); draw_board(true); draw_board(true,true); }
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
