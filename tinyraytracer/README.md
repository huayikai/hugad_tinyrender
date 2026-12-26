# TinyRayTracer · 从主光线到路径追踪

[回到仓库导航](../README.md) · [第 14 课实验](lessons/lesson14/README.md) · [讲解与思考题](lessons/lesson14/review.md) · [光栅化工程版](../tinyrenderer/renderer/README.md)

给同一个像素确定表面颜色，有两种遍历顺序。在光栅化工程里，三角形先找到它覆盖的像素，深度缓存留下最近的表面。在这里，先从一个像素向场景发出光线，找到最近交点，再从交点向光源发出一条线段，检查谁挡住了光。

## 在 Visual Studio 中开始

1. 打开本目录 `tinyraytracer`，选择 x64 Release，等待 CMake 配置完成。两个项目共用上一级仓库，请保留旁边的 `tinyrenderer` 目录。
2. 选择 **lesson14_example** 并运行。在 [第 14 课目录](lessons/lesson14/) 的 `output/01_ortho.tga` 检查四颗球的正交投影。
3. 阅读 [ray.h](lessons/lesson14/ray.h)，依次在 [exercise.cpp](lessons/lesson14/exercise.cpp) 实现 `camera`、`intersect`、`closest`、`blocked`。每做完一项就运行 **lesson14**。初始的 `FAIL A: center ray` 表示正在等待第一题的实现。
4. D 通过后再打开 [handwritten.cpp](lessons/lesson14/handwritten.cpp)，挑战一次镜面反射，运行 **lesson14_bonus**。

后续练习统一编辑这里的文件。旧项目中的第 14 课保留为预习版，两个版本的练习和输出互相独立。[三张参考图](../tinyrenderer/lessons/lesson14/reference/) 沿用原有文件。

### 命令行复现

在本目录打开带 CMake 的开发者命令行，使用 Visual Studio 2022 生成器。

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build --config Release -- /m:1 /nr:false
ctest --test-dir build -C Release --output-on-failure
.\build\lessons\lesson14\Release\lesson14.exe
```

CTest 只验证已提供的正交示例。最后一条命令单独执行练习检查，运行到第一道未通过的题便停止。

## 第 14 课怎么读

| 文件 | 先看什么 |
|---|---|
| [example.cpp](lessons/lesson14/example.cpp) | 正交相机中，为什么可以先在 XY 平面判断球的轮廓？ |
| [scene.cpp](lessons/lesson14/scene.cpp) | 从 `render` 跟到 `color`，观察地面交点怎样限制球的搜索区间。 |
| [runner.cpp](lessons/lesson14/runner.cpp) | 非单位方向、相切、从球内出发、光源后方的遮挡物分别如何验收？ |

**建议先手算一条光线。** 相机在原点，方向为 (0, 0, −2)，半径为 1 的球位于 (0, 0, −4)。在纸上标出两处交点的参数值与真实距离，再把方向改成单位向量。后续的阴影、反射和包围盒求交都会用到同一个参数区间约定。

## 后续路线

| 课次 | 主题 | 状态 |
|---|---|---|
| 14 | 主光线、球体求交、最近命中、硬阴影、一次反射 | 示例和练习框架已就绪 |
| 15～17 | 三角形与 OBJ、AABB 与 BVH、递归反射与折射 | 规划 |
| 18～21 | 辐射度量、渲染方程、蒙特卡洛积分、路径追踪与采样 | 规划 |
| 22～24 | Cornell Box、微表面材质、性能与降噪 | 规划 |

课程编号保留在目录和可执行目标上。源码使用 `rt` 命名空间。后续从通过测试的练习中逐步提取可复用模块。当前仅共享原项目的 [向量与矩阵](../tinyrenderer/geometry.h) 和 [TGA 读写](../tinyrenderer/tgaimage.h)，不链接光栅化管线。
