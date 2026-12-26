#include "raster/texture.h"
#include <bit>

namespace raster {
namespace {
vec2 texel(const TGAImage& image, vec2 uv) {
    if (!image.width() || !image.height()) throw std::invalid_argument("Empty texture");
    return {std::clamp(uv.x, 0., 1.) * (image.width() - 1),
            std::clamp(uv.y, 0., 1.) * (image.height() - 1)};
}

double footprint_length(const Level& level, vec2 delta) {
    return norm(vec2{delta.x * level.width(), delta.y * level.height()});
}
} // namespace

TGAColor sample_nearest(const TGAImage& texture, vec2 uv) {
    auto [x, y] = texel(texture, uv);
    return texture.get(int(std::round(x)), int(std::round(y)));
}

TGAColor sample_bilinear(const TGAImage& texture, vec2 uv) {
    auto [x, y] = texel(texture, uv);
    int i = int(x), j = int(y);
    int u = std::min(i + 1, texture.width() - 1), v = std::min(j + 1, texture.height() - 1);
    double a = x - i, b = y - j;
    TGAColor c = texture.get(i, j);
    const auto right = texture.get(u, j), top = texture.get(i, v), corner = texture.get(u, v);
    for (int k = 0; k < 3; ++k) {
        double low = (1 - a) * c[k] + a * right[k];
        double high = (1 - a) * top[k] + a * corner[k];
        c[k] = static_cast<std::uint8_t>(std::lround((1 - b) * low + b * high));
    }
    return c;
}

Level downsample(const Level& source) {
    if (!std::has_single_bit(unsigned(source.width())) || !std::has_single_bit(unsigned(source.height())))
        throw std::invalid_argument("Mip dimensions must be powers of two");
    int sx = source.width() == 1 ? 1 : 2;
    int sy = source.height() == 1 ? 1 : 2;
    Level dst(source.width() / sx, source.height() / sy);
    for (int y = 0; y < dst.height(); ++y) {
        for (int x = 0; x < dst.width(); ++x) {
            vec3 sum{};
            for (int j = 0; j < sy; ++j)
                for (int i = 0; i < sx; ++i)
                    sum = sum + source.at(x * sx + i, y * sy + j);
            dst.at(x, y) = sum / (sx * sy);
        }
    }
    return dst;
}

MipChain build_mipmaps(Level base) {
    MipChain levels;
    levels.push_back(std::move(base));
    while (levels.back().width() > 1 || levels.back().height() > 1)
        levels.push_back(downsample(levels.back()));
    return levels;
}

double lod(const MipChain& levels, vec2 dx, vec2 dy) {
    const Level& base = levels.at(0);
    double size = std::max({1., footprint_length(base, dx), footprint_length(base, dy)});
    return std::min(std::log2(size), double(levels.size() - 1));
}

vec3 sample_repeat(const Level& t, vec2 uv) {
    // 先取小数部分，再将纹素中心平移到整数位置。跨过接缝时两侧都要参与。
    int w = t.width(), h = t.height();
    double x = (uv.x - std::floor(uv.x)) * w - .5;
    double y = (uv.y - std::floor(uv.y)) * h - .5;
    int i = int(std::floor(x)), j = int(std::floor(y));
    double a = x - i, b = y - j;
    auto read = [&](int u, int v) { return t.at((u + w) % w, (v + h) % h); };
    return (1 - b) * ((1 - a) * read(i, j) + a * read(i + 1, j))
         + b * ((1 - a) * read(i, j + 1) + a * read(i + 1, j + 1));
}

vec3 trilinear(const MipChain& levels, vec2 uv, double level) {
    if (levels.empty()) throw std::invalid_argument("Empty mip chain");
    level = std::clamp(level, 0., double(levels.size() - 1));
    int low = int(level), high = std::min(low + 1, int(levels.size()) - 1);
    double a = level - low;
    return (1 - a) * sample_repeat(levels[low], uv) + a * sample_repeat(levels[high], uv);
}

vec3 anisotropic(const MipChain& levels, Footprint area) {
    const auto& base = levels.at(0);
    double a = footprint_length(base, area.dx), b = footprint_length(base, area.dy);
    vec2 axis = a >= b ? area.dx : area.dy;
    if (a < b) std::swap(a, b);
    // 以较短边选层，在较长边上均匀分布至多 8 个三线性采样点。
    double width = std::max({1., b, a / 8});
    int count = std::clamp(int(std::ceil(a / width)), 1, 8);
    vec3 sum{};
    for (int i = 0; i < count; ++i) {
        double t = (i + .5) / count - .5;
        sum = sum + trilinear(levels, area.uv + t * axis, std::log2(width));
    }
    return sum / count;
}
} // namespace raster
