#pragma once
#include "lessons/lesson03/rasterizer.h"
#include <numbers>
#include <cmath>
#include <algorithm>
#include <iostream>

namespace lesson10 {
using lesson03::DepthBuffer;
constexpr double pi = std::numbers::pi;
struct Direction { int dx, dy; };
inline constexpr Direction axes[] = {{1,0},{0,1},{1,1},{1,-1}};
inline bool inside(const DepthBuffer& z, int x, int y) {
    return x>=0 && x<z.width() && y>=0 && y<z.height();
}
double elevation(double dz, double distance);
double horizon(const DepthBuffer& z, int x, int y, Direction dir, int radius);
double accessibility(const DepthBuffer& z, int x, int y, int radius);
double lighting(double diffuse, double access);
double smooth(const DepthBuffer& z, const std::vector<double>& access, int x, int y, double threshold);
void render(int radius=0, decltype(&accessibility) ao=nullptr,
            decltype(&lighting) shade=nullptr, decltype(&smooth) filter=nullptr);
inline void expect(double actual, double wanted, const char* label) {
    if (std::abs(actual-wanted)<=1e-8) return;
    std::cerr << label << " | expected " << wanted << ", got " << actual << '\n';
    throw std::runtime_error("Check the corresponding TODO.");
}
}
