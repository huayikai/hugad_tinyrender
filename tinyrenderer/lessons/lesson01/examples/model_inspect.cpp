#include "wireframe_support.h"

// 可直接运行的接口示例：只观察模型数据，不绘制完整线框。
int main()
{
    try
    {
        const Model model = load_lesson_model();
        std::cout << "Vertices: " << model.nverts() << '\n';
        std::cout << "Triangles: " << model.nfaces() << '\n';

        // 单参数：按模型顶点数组的下标访问。
        const vec4 first_vertex = model.vert(0);
        std::cout << "Vertex[0]: " << first_vertex.x << ", "
                  << first_vertex.y << ", " << first_vertex.z << '\n';

        // 双参数：取得第 0 个三角形的第 corner 个顶点位置。
        // Model 已解析 OBJ 索引并减过 1，这里不能再次减 1。
        for (int corner = 0; corner < 3; ++corner)
        {
            const vec4 vertex = model.vert(0, corner);
            std::cout << "Face[0], corner " << corner << ": "
                      << vertex.x << ", " << vertex.y << ", " << vertex.z << '\n';
        }

        std::cout << "This example prints model data; it does not save an image.\n";
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
