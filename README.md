# Render · C++ 图形学学习记录

这里有两条复习路线。按课回看，可以重做单个算法和思考题。按工程阅读，可以从一个 OBJ 模型一路追踪到屏幕上的像素。

| 想做什么 | 在 Visual Studio 中打开 | 从哪里读 | 运行目标 |
|---|---|---|---|
| 重做光栅化与几何练习 | `tinyrenderer` | [00～13C 课程目录](tinyrenderer/lessons/README.md) | 例如 `lesson05`、`lesson13C` |
| 看完整的 CPU 光栅化管线 | `tinyrenderer/renderer` 或 `tinyrenderer` | [工程版阅读指南](tinyrenderer/renderer/README.md) · [主程序](tinyrenderer/renderer/app/main.cpp) | `raster_demo`、`raster_tests` |
| 开始光线追踪 | `tinyraytracer` | [学习路线](tinyraytracer/README.md) · [第 14 课](tinyraytracer/lessons/lesson14/README.md) | 先运行 `lesson14_example` |

## 建议的第一次复习

1. 在旧课程中看 [第 3 课的深度测试](tinyrenderer/lessons/lesson03/exercise.cpp)，弄清一个像素为什么只留下某一个三角形。
2. 运行 `raster_demo`。打开 `tinyrenderer/renderer/output/` 里的 `01_light.tga` 和 `02_camera.tga`，找出相机能看到、光源却看不到的地方，再对照 `05_visibility.tga`。
3. 打开 [光线追踪场景](tinyraytracer/lessons/lesson14/scene.cpp)，看同一个问题怎样变成两次射线查询。第一次从相机找表面，第二次从表面找遮挡物。

## 哪一份代码会随学习继续变化

- [课程版](tinyrenderer/lessons/README.md) 保留按课组织的代码、测试、笔记与参考图，适合定位某次推导或当时犯过的错误。
- [工程版](tinyrenderer/renderer/README.md) 是已完成算法的独立整理。修改旧练习不会自动改变工程版。两边共用 [数学类型](tinyrenderer/geometry.h)、[模型读取](tinyrenderer/model.cpp)、[图片读写](tinyrenderer/tgaimage.cpp) 和现有模型资源。
- [TinyRayTracer](tinyraytracer/README.md) 延续课程编号。新练习写在 `tinyraytracer/lessons/lesson14/`，旧目录的第 14 课留作预习记录。

使用 C++20。建议在本仓库内按上表打开子目录，选择 x64 Release。新工程生成的图片放在对应的 `output/`，构建文件放在 `build/` 或 `out/`，这些目录已被 Git 忽略。共用代码的来源与许可见 [TinyRenderer 原项目说明](tinyrenderer/README.md) 和 [许可证](tinyrenderer/LICENSE.txt)。
