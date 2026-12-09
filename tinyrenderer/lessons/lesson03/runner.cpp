#include "rasterizer.h"

using namespace lesson03;

namespace
{
void require(bool condition, const std::string& message)
{
    if (!condition) throw std::runtime_error("CHECK FAILED: " + message);
}
bool near(double a, double b) { return std::abs(a - b) < 1e-7; }
bool same_color(const TGAColor& a, const TGAColor& b)
{
    return a[0] == b[0] && a[1] == b[1] && a[2] == b[2];
}
bool same_image(const TGAImage& a, const TGAImage& b)
{
    if (a.width() != b.width() || a.height() != b.height()) return false;
    for (int y = 0; y < a.height(); ++y)
        for (int x = 0; x < a.width(); ++x)
            if (!same_color(a.get(x, y), b.get(x, y))) return false;
    return true;
}
void check_buffer()
{
    DepthBuffer depth(7, 3);
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 7; ++x)
            require(depth.at(x, y) == -std::numeric_limits<double>::infinity(),
                    "initial depth must be negative infinity");
    require(depth.test_and_set(5, 1, -0.8), "first negative depth must pass");
    require(depth.test_and_set(5, 1, -0.2), "nearer fragment must pass");
    require(!depth.test_and_set(5, 1, -0.6), "farther fragment must fail");
    require(!depth.test_and_set(5, 1, -0.2), "equal depth must fail");
    require(near(depth.at(5, 1), -0.2), "rejected fragment must not change depth");
    require(depth.test_and_set(1, 2, 0.3), "second pixel must be independent");
    require(near(depth.at(1, 2), 0.3) && near(depth.at(5, 1), -0.2),
            "row-major indexing on non-square buffer");
    require(!std::isfinite(depth.at(6, 1)), "neighbor must stay untouched");
    depth.clear();
    for (int y = 0; y < 3; ++y)
        for (int x = 0; x < 7; ++x)
            require(depth.at(x, y) == -std::numeric_limits<double>::infinity(),
                    "clear must reset every pixel");
    require(depth.test_and_set(5, 1, -0.9), "clear permits a new scene");
    std::cout << "PASS: depth buffer\n";
}
void check_interpolation()
{
    const Triangle3 triangle{{{20, 20, -0.4}, {180, 20, 0.4}, {20, 180, 0.8}}};
    require(near(interpolate_depth(triangle, {1, 0, 0}), -0.4), "vertex A depth");
    require(near(interpolate_depth(triangle, {0, 1, 0}), 0.4), "vertex B depth");
    require(near(interpolate_depth(triangle, {0, 0, 1}), 0.8), "vertex C depth");
    const double z = interpolate_depth(triangle, {0.5, 0.25, 0.25});
    require(near(z, 0.1), "weighted depth must be 0.1");
    std::cout << "PASS: interpolation, z = " << z << '\n';
}
void check_triangles()
{
    const TGAColor orange = rgb(245, 145, 40), blue = rgb(50, 135, 230);
    const Triangle3 far{{{20, 20, 0.2}, {180, 20, 0.2}, {100, 180, 0.2}}};
    const Triangle3 close{{{40, 150, 0.7}, {160, 150, 0.7}, {100, 30, 0.7}}};
    TGAImage baseline_ab(201, 201, TGAImage::RGB), baseline_ba(201, 201, TGAImage::RGB);
    lesson02::fill_triangle(baseline_ab, xy_triangle(far), blue);
    lesson02::fill_triangle(baseline_ab, xy_triangle(close), orange);
    lesson02::fill_triangle(baseline_ba, xy_triangle(close), orange);
    lesson02::fill_triangle(baseline_ba, xy_triangle(far), blue);
    save_image(baseline_ab, "01_no_depth_ab.tga");
    save_image(baseline_ba, "02_no_depth_ba.tga");
    require(!same_image(baseline_ab, baseline_ba), "baseline should depend on draw order");

    TGAImage ab(201, 201, TGAImage::RGB), ba(201, 201, TGAImage::RGB);
    DepthBuffer depth_ab(201, 201), depth_ba(201, 201);
    fill_triangle(ab, depth_ab, far, blue);
    fill_triangle(ab, depth_ab, close, orange);
    fill_triangle(ba, depth_ba, close, orange);
    fill_triangle(ba, depth_ba, far, blue);
    save_image(ab, "03_depth_ab.tga");
    save_image(ba, "04_depth_ba.tga");
    require(same_image(ab, ba), "unequal-depth draw order should not matter");
    require(same_color(ab.get(100, 90), orange), "near triangle wins at overlap");
    require(same_color(ab.get(30, 25), blue), "far-only region remains visible");
    require(near(depth_ab.at(100, 90), 0.7), "overlap depth must be 0.7");
    require(!std::isfinite(depth_ab.at(0, 0)), "outside remains untouched");
    // 完全相同的投影，斜面的深度在 x=100 处与平面相等。
    const Triangle3 slope{{{20, 20, -1}, {180, 20, 1}, {20, 180, -1}}};
    const Triangle3 plane{{{20, 20, 0}, {180, 20, 0}, {20, 180, 0}}};
    TGAImage crossing(201, 201, TGAImage::RGB);
    DepthBuffer crossing_depth(201, 201);
    fill_triangle(crossing, crossing_depth, plane, blue);
    fill_triangle(crossing, crossing_depth, slope, orange);
    save_image(crossing, "05_crossing.tga");
    require(same_color(crossing.get(40, 40), blue), "sloped face is behind on left");
    require(same_color(crossing.get(140, 40), orange), "sloped face is in front on right");
    require(near(crossing_depth.at(140, 40), 0.5), "per-pixel interpolated depth");
    require(same_color(crossing.get(100, 40), blue), "equal-depth pixel keeps first color");

    TGAImage partial(240, 140, TGAImage::RGB), reversed(240, 140, TGAImage::RGB);
    DepthBuffer partial_depth(240, 140), reversed_depth(240, 140);
    Triangle3 clipped{{{-60, 20, -0.5}, {220, 30, 0.6}, {100, 200, 0.1}}};
    fill_triangle(partial, partial_depth, clipped, orange);
    std::swap(clipped[1], clipped[2]);
    fill_triangle(reversed, reversed_depth, clipped, orange);
    save_image(partial, "06_partial.tga");
    require(same_image(partial, reversed), "winding order should not change coverage");
    require(same_color(partial.get(0, 40), orange), "visible portion of offscreen triangle");
    require(same_color(partial.get(200, 40), orange), "wide image uses width stride");
    for (int y = 0; y < 140; ++y)
        for (int x = 0; x < 240; ++x)
        {
            const double a = partial_depth.at(x, y), b = reversed_depth.at(x, y);
            require(a == b || near(a, b), "winding order should not change depth");
        }

    TGAImage empty(80, 50, TGAImage::RGB), black(80, 50, TGAImage::RGB);
    DepthBuffer empty_depth(80, 50);
    const Triangle3 line{{{10, 10, 0}, {20, 20, 0.5}, {30, 30, 1}}};
    const Triangle3 point{{{10, 10, 0}, {10, 10, 0}, {10, 10, 0}}};
    const Triangle3 outside{{{-40, 10, 0}, {-20, 10, 0}, {-30, 40, 0}}};
    fill_triangle(empty, empty_depth, line, orange);
    fill_triangle(empty, empty_depth, point, orange);
    fill_triangle(empty, empty_depth, outside, orange);
    require(same_image(empty, black), "degenerate/offscreen triangles must not draw");
    for (int y = 0; y < 50; ++y)
        for (int x = 0; x < 80; ++x)
            require(empty_depth.at(x, y) == -std::numeric_limits<double>::infinity(),
                    "degenerate/offscreen triangles must not update depth");
    std::cout << "PASS: overlap, crossing, bounds, winding and degeneracy\n";
}
} // namespace

int main(int argc, char** argv)
{
    try
    {
        const std::string stage = argc > 1 ? argv[1] : "all";
        if (stage != "all" && stage != "buffer" && stage != "interpolation")
            throw std::invalid_argument("Usage: lesson03 [buffer|interpolation|all]");
        if (stage == "all" || stage == "buffer") check_buffer();
        if (stage == "all" || stage == "interpolation") check_interpolation();
        if (stage == "all") check_triangles();
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
