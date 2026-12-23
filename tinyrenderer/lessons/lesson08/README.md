# 第 08 课 · 切线空间法线贴图

[课程目录](../README.md) · [详细讲解与思考题](review.md)

> 为什么法线图偏蓝紫，增强后轮廓却没变？

在 Visual Studio 中打开顶层 CMake 项目，配置完成后按下表选择启动目标。先读 [mapping.h](mapping.h) 中的输入输出，再对照 [runner.cpp](runner.cpp) 的数值检查。

| 启动目标 | 本轮任务 |
|---|---|
| lesson08_example | 先运行示例，记录你预期会改变的区域 |
| lesson08 | 在 [exercise.cpp](exercise.cpp) 依次检查 decode → derivatives → to_world → shade |
| lesson08_bonus | 在 [handwritten.cpp](handwritten.cpp) 完成 strength，用 [bonus.cpp](bonus.cpp) 核对边界条件 |

## 验收方法

先核对控制台各阶段 PASS，再到本课 output 目录按修改时间找图。先比较 01_raw.tga、02_smooth.tga，再打开 03_mapped.tga。挑战输出 04_zero.tga 与 05_double.tga。

**补充自测**　输入平坦法线和镜像 UV，分别检查法线是否回到 N、副切线是否随镜像反转。 想追踪数值如何变成图像，可从 [scene.cpp](scene.cpp) 的 render 开始读。
