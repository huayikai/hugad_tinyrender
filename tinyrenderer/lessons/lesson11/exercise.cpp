#include "pipeline.h"
namespace lesson11 {
// A 返回平行光可见度。图外为 1，图内用第九课 PCF，bias=0.004。
double visibility(const DepthBuffer& map,const Mat4& lightVP,vec3 world) {
    // 由世界位置重新投影到光源视口。相机的像素下标无法直接查询阴影图。
    lesson09::Sample sample;
    if (!lesson09::locate(lightVP, world, map.width(), map.height(), sample))
        return 1.0;
    return lesson09::pcf(map, sample, 0.004);
}

// B 返回整张滤波后的环境光可见度图，按行存放。背景为 1。
// 第十课的 smooth 必须读完整的原始 accessibility 图。
std::vector<double> make_access(const DepthBuffer& z,int radius,double threshold) {
    // 分开读写，避免刚滤过的左邻居再次进入右侧像素的均值，造成扫描方向偏差。
    int width = z.width();
    int height = z.height();
    std::vector<double> raw(width * height, 1);
    std::vector<double> filtered(width * height, 1);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            raw[y*width+x] = lesson10::accessibility(z, x, y, radius);
        }
    }
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            filtered[y*width+x] = lesson10::smooth(z , raw , x , y , threshold);
        }
    }
    return filtered;
} 

// C 环境、漫反射、白色高光的系数分别为 0.25、0.75、0.30。
// 具体约定见 README。只在最后截断并四舍五入。
TGAColor compose(TGAColor color,double diffuse,double spec,double vis,double access) {
    // 高光是白色加项，只乘光源可见度。底色只调制环境光和漫反射。
    double R = 0.0, G = 0.0, B = 0.0;
    R = double(color[2]) * 0.25 * access + double(color[2]) * 0.75 * diffuse * vis + 0.3 * 255 * spec * vis;
    G = double(color[1]) * 0.25 * access + double(color[1]) * 0.75 * diffuse * vis + 0.3 * 255 * spec * vis;
    B = double(color[0]) * 0.25 * access + double(color[0]) * 0.75 * diffuse * vis + 0.3 * 255 * spec * vis;
    std::uint8_t int_R = std::uint8_t(std::clamp(int(std::round(R)), 0, 255));
    std::uint8_t int_G = std::uint8_t(std::clamp(int(std::round(G)), 0, 255));
    std::uint8_t int_B = std::uint8_t(std::clamp(int(std::round(B)), 0, 255));
    TGAColor res = color;
    res[2] = int_R;
    res[1] = int_G;
    res[0] = int_B;
    return res;
}

// D 独立完成屏幕空间着色。半径 12，深度阈值 3，高光指数 48。
// 三张输出分别写平行光可见度、环境光可见度和最终颜色，背景保持黑色。
void resolve(const Frame& frame,const DepthBuffer& map,const Mat4& lightVP,vec3 L,Outputs& out) {
    // G-buffer 已经记录每个像素的可见表面。这一步只读表面属性，不再遍历三角形。
    int width = frame.z.width();
    int height = frame.z.height();
    std::vector<double> access = make_access(frame.z, 12, 3);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
            if (!std::isfinite(frame.z.at(x, y)))
                continue;
            const auto& p = frame.pixels[y * width + x];
            double A = access[y * width + x];
            double S = visibility(map, lightVP, p.world);
            double diffuse = lesson07::lambert(p.n, L);
            double spec = 0.0;
            if (p.glossy)
                spec = lesson07::specular(p.n, L, frame.V, 48);
            TGAColor color = compose(p.color, diffuse, spec, S, A);
            out.shadow.set(x, y, lesson03::grayscale(S));
            out.ao.set(x, y, lesson03::grayscale(A));
            out.final.set(x, y, color);
        }
    }
}
}
