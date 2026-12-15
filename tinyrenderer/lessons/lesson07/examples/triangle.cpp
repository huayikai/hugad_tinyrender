#include "lighting.h"
// 三个单位法线均与 +Z 成 60 度，绕 Z 轴相隔 120 度。光源方向为 +Z。
// 左图插值亮度，右图先插值方向。利用对称性直接计算，独立于作业。
int main() {
    TGAImage image(960,460,TGAImage::RGB);
    const lesson02::Triangle tri{{{24,28},{456,28},{240,432}}};
    for (int y=0; y<460; ++y) for (int x=0; x<480; ++x) {
        vec3 w;
        if (!lesson02::barycentric(tri, {double(x),double(y)}, w)
            || std::min({w.x,w.y,w.z}) < 0) continue;
        const double nx = .75*(w.y-w.x);
        const double ny = std::sqrt(3.)/2*(w.z-.5*(w.x+w.y));
        const double nz = .5;
        image.set(x,y,lesson03::grayscale(.5));
        image.set(x+480,y,lesson03::grayscale(nz/std::sqrt(nx*nx+ny*ny+nz*nz)));
    }
    lesson07::save(image,"comparison.tga");
    std::cout << "Left: Gouraud | Right: Phong shading\nAt centroid: 0.5 vs 1.0\n";
}
