#include "raster/rasterizer.h"
#include "raster/clip.h"

namespace raster {
double edge(vec2 a, vec2 b, vec2 p) {
    vec2 ab = b - a, ap = p - a;
    return ab.x * ap.y - ab.y * ap.x;
}

std::optional<vec3> barycentric(const Triangle<vec2>& tri, vec2 p) {
    const auto& [a, b, c] = tri;
    double area = edge(a, b, c);
    if (std::abs(area) <= epsilon) return std::nullopt;
    return vec3{edge(b, c, p), edge(c, a, p), edge(a, b, p)} / area;
}

bool covered(vec3 w) {
    return std::min({w.x, w.y, w.z}) >= -epsilon;
}

namespace {
void rasterize(const Triangle<ClipVertex>& tri, DepthBuffer& depth, const Fragment& shade) {
    Triangle<vec2> xy;
    vec3 z{}, inv_w{};
    Triangle<vec3> original;
    for (int i = 0; i < 3; ++i) {
        auto v = project(tri[i].position, depth.width(), depth.height());
        if (!v) return;
        xy[i] = v->xy;
        z[i] = v->depth;
        inv_w[i] = v->inv_w;
        original[i] = tri[i].weights;
    }

    const auto& [a, b, c] = xy;
    int left = std::max(0, int(std::floor(std::min({a.x, b.x, c.x}))));
    int right = std::min(depth.width() - 1, int(std::ceil(std::max({a.x, b.x, c.x}))));
    int bottom = std::max(0, int(std::floor(std::min({a.y, b.y, c.y}))));
    int top = std::min(depth.height() - 1, int(std::ceil(std::max({a.y, b.y, c.y}))));
    for (int y = bottom; y <= top; ++y) {
        for (int x = left; x <= right; ++x) {
            auto weights = barycentric(xy, {double(x), double(y)});
            if (!weights) return; // 退化与采样位置无关，整面都可以跳过
            if (!covered(*weights) || !depth.test_and_set(x, y, *weights * z)) continue;
            if (!shade) continue;

            // 屏幕权重只用于深度。校正后再从裁剪产生的子三角形回到原来的三个面角。
            vec3 w = interpolate(original, perspective_weights(*weights, inv_w));
            w.z = 1 - w.x - w.y;
            shade(x, y, w);
        }
    }
}

void line(TGAImage& image, vec2 a, vec2 b, TGAColor color) {
    // 让主轴总是 x，陡线只在读写坐标时交换两轴。
    bool steep = std::abs(a.x - b.x) < std::abs(a.y - b.y);
    if (steep) {
        std::swap(a.x, a.y);
        std::swap(b.x, b.y);
    }
    if (a.x > b.x) std::swap(a, b);
    double slope = b.x == a.x ? 0 : (b.y - a.y) / (b.x - a.x);
    for (int x = int(std::round(a.x)); x <= int(std::round(b.x)); ++x) {
        int y = int(std::round(a.y + slope * (x - a.x)));
        image.set(steep ? y : x, steep ? x : y, color);
    }
}
} // namespace

void draw_triangle(const Triangle<vec4>& clip, DepthBuffer& depth, const Fragment& shade) {
    auto polygon = clip_polygon({{clip[0], {1, 0, 0}}, {clip[1], {0, 1, 0}}, {clip[2], {0, 0, 1}}});
    // 半空间求交保持凸性。以首顶点为扇心，多个子面共用同一个深度缓冲。
    for (std::size_t i = 2; i < polygon.size(); ++i)
        rasterize({polygon[0], polygon[i - 1], polygon[i]}, depth, shade);
}

void draw_wireframe(const Triangle<vec4>& clip, TGAImage& image, TGAColor color) {
    for (int i = 0; i < 3; ++i) {
        ClipVertex a{clip[i], {}}, b{clip[(i + 1) % 3], {}};
        if (!clip_segment(a, b)) continue;
        auto start = project(a.position, image.width(), image.height());
        auto end = project(b.position, image.width(), image.height());
        if (start && end) line(image, start->xy, end->xy, color);
    }
}

TGAImage depth_image(const DepthBuffer& depth) {
    TGAImage image(depth.width(), depth.height(), TGAImage::RGB);
    double lo = std::numeric_limits<double>::infinity(), hi = background;
    for (int y = 0; y < depth.height(); ++y) {
        for (int x = 0; x < depth.width(); ++x) {
            double z = depth.at(x, y);
            if (!std::isfinite(z)) continue;
            lo = std::min(lo, z);
            hi = std::max(hi, z);
        }
    }
    for (int y = 0; y < depth.height(); ++y) {
        for (int x = 0; x < depth.width(); ++x) {
            double z = depth.at(x, y);
            if (!std::isfinite(z)) continue;
            double level = lo == hi ? 1 : (z - lo) / (hi - lo);
            auto gray = static_cast<std::uint8_t>(std::lround(255 * level));
            image.set(x, y, {gray, gray, gray, 255});
        }
    }
    return image;
}
} // namespace raster
