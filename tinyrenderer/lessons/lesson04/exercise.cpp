#include "rasterizer.h"

namespace lesson04
{
TGAColor sample_nearest(const TGAImage& texture, const vec2& uv)
{
    // 任务 A：整段实现最近邻采样。
    // 输入：非空 RGB 纹理，有限 UV；先将 u/v 各自截断到 [0,1]。
    // 本课约定连续纹素位置为 (u*(width-1), v*(height-1))，
    // 取最近整数（半整数向上），再返回 texture.get(x,y)。不翻转 v。
    // 必须兼容非正方形、1×N、N×1、1×1 纹理。
    int width = texture.width();
    int height = texture.height();
    double u = std::clamp(uv[0], 0.0, 1.0);
    double v = std::clamp(uv[1], 0.0, 1.0);
    return texture.get(std::lround(u * (width - 1)), std::lround(v * (height - 1)));
}

vec2 interpolate_uv(const TriangleUV& uv, const vec3& weights)
{
    // 任务 B：三个权重分别对应三个角点，返回二维 UV 的加权和。
    // 保留浮点精度，不取整、不翻转、不在这里截断 UV。
    vec2 temp = { weights[0] * uv[0][0] + weights[1] * uv[1][0] + weights[2] * uv[2][0] ,weights[0] * uv[0][1] + weights[1] * uv[1][1] + weights[2] * uv[2][1] };
    return temp;
}

TGAColor modulate(const TGAColor& color, double intensity)
{
    // 任务 C：亮度截断到 [0,1]，逐个 B/G/R 通道缩放并四舍五入。
    // 复制输入颜色后只修改三个颜色通道，保留 alpha 与 bytespp。
    intensity = std::clamp(intensity, 0.0, 1.0);
    TGAColor temp = color;
    temp.bgra[0] = std::lround(temp.bgra[0] * intensity);
    temp.bgra[1] = std::lround(temp.bgra[1] * intensity);
    temp.bgra[2] = std::lround(temp.bgra[2] * intensity);
    return temp;
}

void fill_textured_triangle(TGAImage& image, DepthBuffer& depth,
    const Triangle3& screen, const TriangleUV& uv, const TGAImage& texture,
    double intensity, Sampler sampler)
{
    // 任务 D：独立实现整段纹理三角形光栅化。
    // 输入规模、覆盖/深度约定沿用第三讲。画布与 depth 同尺寸，texture 非空。
    // 所有三角形共享 depth；兼容反向顶点顺序、部分越界、退化面。
    // 可复用 lesson03::xy_triangle / interpolate_depth、lesson02::barycentric。
    // 用 sampler(texture, 插值UV) 取色，再调用 modulate；不要直接固定调用 sample_nearest，
    // 因为可选挑战会传入另一个采样函数。Sampler 是普通函数指针，调用方式与函数相同。
    // 亮度为 0 仍写深度与黑色；不能按纹理黑色或亮度丢弃片元。
    
    //计算包围盒
    vec3 a = screen[0];
    vec3 b = screen[1];
    vec3 c = screen[2];
    int xmin = static_cast<int>(std::floor(std::min({ a.x , b.x , c.x })));
    int xmax = static_cast<int>(std::ceil(std::max({ a.x , b.x , c.x })));
    int ymin = static_cast<int>(std::floor(std::min({ a.y , b.y , c.y })));
    int ymax = static_cast<int>(std::ceil(std::max({ a.y , b.y , c.y })));
    //判断在不在画框内
    xmin = std::max(xmin, 0);
    xmax = std::min(image.width() - 1, xmax);
    ymin = std::max(ymin, 0);
    ymax = std::min(image.height() - 1, ymax);
    //如果有问题就返回
    if (xmin > xmax || ymin > ymax)
        return;

    // 二维位置决定覆盖和权重，三个 z 仍留在 screen 中供深度插值。
    lesson02::Triangle screen2 = lesson03::xy_triangle(screen);
    //遍历
    for (int x = xmin; x <= xmax; ++ x)
    {
        for (int y = ymin; y <= ymax; ++y)
        {
            //判断在不在三角形内
            vec2 p = { static_cast<double>(x), static_cast<double>(y) };
            vec3 weights;
            if (!lesson02::barycentric(screen2, p, weights))
                return;
            if (weights[0] >= -epsilon && weights[1] >= -epsilon && weights[2] >= -epsilon)
            {
                //判断深度
                double z = lesson03::interpolate_depth(screen, weights);
                if (!depth.test_and_set(x, y, z))
                    continue;
                // 先拒绝被遮挡的片元，剩下的才插值 UV、读纹理。
                TGAColor color = sampler(texture, interpolate_uv(uv, weights));
                color = modulate(color, intensity);
                image.set(x, y, color);
            }
        }
    }
}

void render_textured_model(const Model& model, TGAImage& image, DepthBuffer& depth,
    bool use_lighting, const vec3& light_to_source)
{
    // 任务 E：整段实现模型绘制，保留模型坐标用于面光照。
    // 每个面的每个角点分别读取 model.vert(face,corner).xyz() 和 model.uv(face,corner)。
    // model.uv 已适配纹理顶行原点，禁止再做 1-v；不能按位置顶点编号猜 UV。
    // 用 lesson03::world_to_screen 映射位置，model.diffuse() 提供纹理。
    // use_lighting=false 时亮度=1；否则复用 lesson03::face_intensity。
    // 调用 fill_textured_triangle，勿再调用第三讲的纯色 fill_triangle。
    int tot_faces = model.nfaces();
    //常量引用，减少复制
    const TGAImage& texture = model.diffuse();
    for (int face = 0; face < tot_faces; ++face)
    {
        Triangle3 triangle;
        TriangleUV uv;
        Triangle3 screen;
        for (int corner = 0; corner < 3; ++corner)
        {
            triangle[corner] = model.vert(face, corner).xyz();
            // 纹理接缝两侧可以共享同一个位置，但有不同的 UV。
            uv[corner] = model.uv(face, corner);
            screen[corner] = lesson03::world_to_screen(triangle[corner] , image.width() , image.height());
        }
        double intensity;
        if (!use_lighting)
            intensity = 1.0;
        else
            intensity = lesson03::face_intensity(triangle, light_to_source);
        fill_textured_triangle(image, depth, screen, uv, texture, intensity, sample_nearest);
    }
}
} // namespace lesson04
