#pragma once
#include "support.h"

namespace lesson04
{
using Sampler = TGAColor (*)(const TGAImage&, const vec2&);

TGAColor sample_nearest(const TGAImage& texture, const vec2& uv);
vec2 interpolate_uv(const TriangleUV& uv, const vec3& weights);
TGAColor modulate(const TGAColor& color, double intensity);

void fill_textured_triangle(TGAImage& image, DepthBuffer& depth,
    const Triangle3& screen, const TriangleUV& uv, const TGAImage& texture,
    double intensity = 1.0, Sampler sampler = sample_nearest);

void render_textured_model(const Model& model, TGAImage& image, DepthBuffer& depth,
    bool use_lighting, const vec3& light_to_source);

// 仅可选挑战链接此实现。
TGAColor sample_bilinear(const TGAImage& texture, const vec2& uv);
} // namespace lesson04
