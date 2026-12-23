# 第 1 课：从直线到模型线框

[课程目录](../README.md) · [讲解与思考题](review.md)　一个三维顶点为什么用 vec4？

本课课件与练习已备齐，最终产物是一张 800×800 的人头模型线框图。
完整讲解见 [notes.md](notes.md)，本文件用于选择练习、运行和验收。

## 学习顺序与文件

| 顺序 | 文件 | 类型与任务 | 运行目标 |
| --- | --- | --- | --- |
| 1 | `notes.md` 第 1～2 部分 | 回顾 OBJ 表示与坐标转换 | 无 |
| 2 | `exercise.cpp` | 基础补全：坐标转换和单个三角形，你已完成 | `lesson01.exe` |
| 3 | `examples/projection_example.cpp` | 示例：绘制手算的 (25,90) 像素 | `lesson01_example.exe` |
| 4 | `notes.md` 第 3～4 部分 | 学习 Model 接口和遍历方法 | 无 |
| 5 | `examples/model_inspect.cpp` | 示例：加载模型并打印第一个三角形 | `lesson01_model_example.exe` |
| 6 | `notes.md` 第 5～6 部分 | 理解边的闭合和完整绘制流程 | 无 |
| 7 | `wireframe_exercise.cpp` | 最终补全：完成 TODO 1～3，画完整模型 | `lesson01_wireframe.exe` |
| 可选 | `handwritten.cpp` | 基础题手写版，与基础补全版二选一 | `lesson01_handwritten.exe` |
| 可选 | `wireframe_handwritten.cpp` | 最终题手写版，与最终补全版二选一 | `lesson01_wireframe_handwritten.exe` |

`support.h` 提供点类型、第 0 课画线代码和保存函数。
`wireframe_support.h` 提供模型加载和你已完成的坐标转换，当前无需修改这些辅助文件。

## 基础练习：单个三角形

文件为 `exercise.cpp`，你已完成的代码保留在原处。画布 101×101，预期坐标：

| 模型顶点 | 屏幕坐标 |
| --- | --- |
| A=(-0.5,-0.5,0) | (25,25) |
| B=(0.5,-0.5,0) | (75,25) |
| C=(0,0.5,0) | (50,75) |

图片为 `output/triangle.tga`，黑底白线，尖角朝上。

## 最终练习：模型线框

编辑 `wireframe_exercise.cpp`，依次完成：

1. **TODO 1**：在 `read_face_vertex()` 中调用正确的 Model 接口，返回当前三角形的角点位置，替换占位 `throw`。
2. **TODO 2**：将位置转换成屏幕坐标，存入数组，并删除对应占位 `throw`。
3. **TODO 3**：在边循环中调用画线函数，让最后一条边回到起点，并删除对应占位 `throw`。

加载路径、坐标转换、画线和保存函数已提供。本课使用现成 Model 类，不要求手写 OBJ 解析器。
TODO 未完成时仍可编译，运行会显示对应提示并返回 1，不生成新作业图片。若已有同名图片，失败运行不会更新它。

## 预期输出与图片位置

| 程序 | 输出 |
| --- | --- |
| `lesson01` | `output/triangle.tga` |
| `lesson01_example` | `output/projection_example.tga`，仅一个白色像素，需要放大查看 |
| `lesson01_model_example` | 只打印模型数据，不生成图片 |
| `lesson01_wireframe` | `output/african_head_wireframe.tga` |
| 两个手写目标 | 完成后按源文件要求保存，各有独立文件名 |

当前主模型有 1258 个顶点、2492 个三角形，模型示例和最终练习应打印：

```text
Vertices: 1258
Triangles: 2492
```

Model 构造时还会打印纹理读取日志，这是类本身的行为，本课不使用纹理。
最终练习成功后还会打印保存文件名。

图片固定保存在本课 `output` 文件夹，与 IDE 启动目录无关。程序不弹出图片窗口，使用 TGA 查看器打开。
本课统一左下角原点、x 向右、y 向上；保存函数已处理方向，不要额外翻转。

## Visual Studio 运行方法

1. 保存代码，等待 CMake 重新配置。若新目标未出现，可在“项目”菜单重新配置 CMake 缓存。
2. 在顶部绿色运行按钮旁的启动目标列表选择对应目标。
3. 运行、查看控制台，再到 `output` 文件夹打开图片。

最终作业选择 **`lesson01_wireframe.exe`**，不要选基础示例 `lesson01_example.exe`。
只保存 CMakeLists.txt 会更新构建配置，还需要构建并运行相应目标。

## 第 1 课验收清单

- 能说明 OBJ 中 `v` 与 `f` 的区别，以及文件正索引与数组下标的关系。
- 能区分 `model.vert(i)` 与 `model.vert(iface, corner)`。
- 能解释正交投影与模型坐标到像素坐标的映射。
- 成功生成 800×800 人头线框：黑底白线，头顶朝上，三角网格可见。
- 最后一条边正确闭合，能解释相邻三角形共用边为什么重复绘制。
- 知道当前尚未处理遮挡，背面的边也会显示；主模型不包含独立眼球网格。

最终补全版与手写版完成一种即可。满足以上要求，第 1 课结束；下一课进入三角形内部填充。
