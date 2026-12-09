#include "wireframe_support.h"

// 第 1 课的最终补全练习，请先阅读 notes.md 的第 3～6 部分。
// 已提供：加载模型、你完成的坐标转换、画线、保存图片。
// 你负责：取得三角形顶点、转换坐标、连接边。

vec4 read_face_vertex(const Model& model, int iface, int corner)
{
    // TODO 1：使用 Model 的双参数 vert() 接口返回顶点位置。
    // iface 范围 [0,nfaces())，corner 范围 [0,3)。
    // 直接返回 vec4；不要再次做索引减 1。
    if (corner < 0 || corner >= 3)
        throw std::out_of_range("corner must be in [0, 3)");

    if (iface < 0 || iface >= model.nfaces())
        throw std::out_of_range("iface is out of range");

    vec4 target = model.vert(iface, corner);
    return target;
}

void draw_model_wireframe(const Model& model, TGAImage& image)
{
    for (int iface = 0; iface < model.nfaces(); ++iface)
    {
        point2D screen[3]{};

        for (int corner = 0; corner < 3; ++corner)
        {
            const vec4 vertex = read_face_vertex(model, iface, corner);

            // TODO 2：取 vertex.x/y/z 构造 point3D，调用 world_to_screen()。
            // 使用 image.width()、image.height()，将结果存入 screen[corner]。
            // world_to_screen() 已在 wireframe_support.h 中提供。
            point3D p = {vertex.x , vertex.y , vertex.z };
            point2D result = world_to_screen(p, image.width(), image.height());
            screen[corner] = result;
        }

        for (int edge = 0; edge < 3; ++edge)
        {
            // TODO 3：调用 draw()，按 0->1、1->2、2->0 连接 screen 中的点。
            // 下一点下标可用 (edge + 1) % 3，颜色使用 white。
            draw(image, screen[edge], screen[(edge + 1) % 3], white);
        }
    }
}

int main()
{
    try
    {
        constexpr int width = 800;
        constexpr int height = 800;
        const Model model = load_lesson_model();
        std::cout << "Vertices: " << model.nverts() << '\n';
        std::cout << "Triangles: " << model.nfaces() << '\n';

        TGAImage image(width, height, TGAImage::RGB);
        draw_model_wireframe(model, image);
        return save_image(image, "african_head_wireframe.tga");
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
