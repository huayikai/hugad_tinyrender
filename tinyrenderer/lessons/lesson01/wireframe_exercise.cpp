#include "wireframe_support.h"

// 第 1 课的最终补全练习，请先阅读 notes.md 的第 3～6 部分。
// 已提供：加载模型、你完成的坐标转换、画线、保存图片。
// 你负责：取得三角形顶点、转换坐标、连接边。

vec4 read_face_vertex(const Model& model, int iface, int corner)
{
    // OBJ 的面角有各自的位置下标。加载器已经把文件中的编号换成从 0 开始。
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

            // 此处是模型空间的位置，w = 1。这里的简单投影可以直接取 xyz。
            point3D p = {vertex.x , vertex.y , vertex.z };
            point2D result = world_to_screen(p, image.width(), image.height());
            screen[corner] = result;
        }

        for (int edge = 0; edge < 3; ++edge)
        {
            // 对面内的角点下标取模，让最后一条边从 2 回到 0。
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
