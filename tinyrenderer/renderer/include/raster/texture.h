#pragma once
#include "raster/buffer.h"
#include "geometry.h"
#include "tgaimage.h"

namespace raster {
// 模型的 UV 已在 OBJ 读入时翻转过 v。这里把坐标夹到 [0,1]，保留 TGA 通道顺序。
TGAColor sample_nearest(const TGAImage& texture, vec2 uv);
TGAColor sample_bilinear(const TGAImage& texture, vec2 uv);

// 可平铺纹理使用线性 RGB 和周期寻址。输入宽高为 2 的幂（含 1）。
using Level = Grid<vec3>;
using MipChain = std::vector<Level>;
struct Footprint { vec2 uv, dx, dy; };
Level downsample(const Level& source);
MipChain build_mipmaps(Level base);
double lod(const MipChain& levels, vec2 dx, vec2 dy);
vec3 sample_repeat(const Level& level, vec2 uv);
vec3 trilinear(const MipChain& levels, vec2 uv, double level);
vec3 anisotropic(const MipChain& levels, Footprint area);
} // namespace raster
