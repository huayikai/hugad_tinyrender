#include "rasterizer.h"

namespace lesson03
{
void render_model(const Model& model, TGAImage& image, DepthBuffer& depth, bool use_lighting, const vec3& light_to_source)
{
    // 任务 D：独立实现整个模型的绘制循环。
    // 调用方提供已清空的画布和 depth，所有面共享同一个 depth。
    // 接口：model.nfaces()、model.vert(face, corner).xyz()、world_to_screen。
    // use_lighting=false 时使用 face_color(face)；true 时使用
    // grayscale(face_intensity(world, light_to_source))。
    // 提交屏幕三角形给本课 fill_triangle；法线计算要保留模型空间坐标。
    // 不跳过零亮度面，不按面平均深度排序，不额外实现背面剔除。
    int total = model.nfaces();
    for (int face = 0; face < total; ++face)
    {
        Triangle3 world;
        Triangle3 screen;

        for (int corner = 0; corner < 3; ++corner)
        {
            world[corner] = model.vert(face, corner).xyz();
            screen[corner] = world_to_screen(world[corner], image.width(), image.height());
        }
        TGAColor color;
        if (use_lighting)
            color = grayscale(face_intensity(world, light_to_source));
        else
            color = face_color(face);
        // 即使背光面是纯黑，它仍然能遮住后方更亮的面。
        fill_triangle(image, depth, screen, color);
    }

}

double face_intensity(const Triangle3& world, const vec3& light_to_source)
{
    // 任务 E：用模型空间 A/B/C 计算面法线，再按 README 的约定求亮度。
    // 可用 cross、norm、normalized、向量点积（geometry.h 中重载的 *）。
    // 法线长度 <= epsilon 时返回 0，避免把零向量归一化。
    // light_to_source 保证非零，但不保证已归一化。返回值必须在 [0,1]。
    vec3 ba = { world[1].x - world[0].x , world[1].y - world[0].y  , world[1].z - world[0].z };
    vec3 ca = { world[2].x - world[0].x , world[2].y - world[0].y  , world[2].z - world[0].z };
    // 叉积使用投影前的边向量。交换两条边会翻转法线和受光面。
    vec3 normal_line = cross(ba, ca);
    if (norm(normal_line) <= epsilon)
        return 0.0;
    normal_line = normalized(normal_line);
    vec3 norm_light_to_source = normalized(light_to_source);
    double intensity = std::clamp(norm_light_to_source * normal_line, 0.0, 1.0);
    return intensity;
}
} // namespace lesson03
