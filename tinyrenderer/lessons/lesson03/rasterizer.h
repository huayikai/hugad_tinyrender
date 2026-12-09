#pragma once
#include "support.h"

namespace lesson03
{
class DepthBuffer
{
    int width_, height_;
    std::vector<double> values_;
public:
    DepthBuffer(int width, int height) : width_(width), height_(height)
    {
        if (width <= 0 || height <= 0)
            throw std::invalid_argument("DepthBuffer dimensions must be positive.");
        values_.resize(static_cast<std::size_t>(width) * height);
        clear();
    }
    int width() const { return width_; }
    int height() const { return height_; }
    double at(int x, int y) const
    { return values_.at(static_cast<std::size_t>(y) * width_ + x); }

    void clear();
    // 调用方保证 x/y 在画布内、z 有限；通过时更新深度并返回 true。
    bool test_and_set(int x, int y, double z);
};

double interpolate_depth(const Triangle3& triangle, const vec3& weights);
void fill_triangle(TGAImage& image, DepthBuffer& depth,
                   const Triangle3& triangle, const TGAColor& color);
double face_intensity(const Triangle3& world, const vec3& light_to_source);
void render_model(const Model& model, TGAImage& image, DepthBuffer& depth,
                  bool use_lighting, const vec3& light_to_source);
// 可选挑战；只有 lesson03_depth_view 链接该实现。
TGAImage depth_to_image(const DepthBuffer& depth);
} // namespace lesson03
