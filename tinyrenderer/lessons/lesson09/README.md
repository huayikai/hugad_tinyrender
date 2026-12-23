# 第 09 课 · 阴影贴图与 PCF

[课程目录](../README.md) · [详细讲解与思考题](review.md)

> 为什么在九个位置查询，却固定同一个 z？

在 Visual Studio 中打开顶层 CMake 项目，配置完成后按下表选择启动目标。先读 [shadow.h](shadow.h) 中的输入输出，再对照 [runner.cpp](runner.cpp) 的数值检查。

| 启动目标 | 本轮任务 |
|---|---|
| lesson09_example | 先运行示例，记录你预期会改变的区域 |
| lesson09 | 在 [exercise.cpp](exercise.cpp) 依次检查 world_point → locate → visible → intensity |
| lesson09_bonus | 在 [handwritten.cpp](handwritten.cpp) 完成 pcf，用 [bonus.cpp](bonus.cpp) 核对边界条件 |

## 验收方法

先核对控制台各阶段 PASS，再到本课 output 目录按修改时间找图。从 01_light_depth.tga 找遮挡物，比较 02_unshadowed.tga、03_no_bias.tga、04_hard.tga 和 05_pcf.tga。

**补充自测**　用光图角落的样本检查分母，再用负无穷的空图检查可见度是否为 1。 想追踪数值如何变成图像，可从 [scene.cpp](scene.cpp) 的 render 开始读。
