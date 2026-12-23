# 第 10 课 · 屏幕空间环境光遮蔽

[课程目录](../README.md) · [详细讲解与思考题](review.md)

> 为什么要看两侧仰角，平滑时又要检查深度？

在 Visual Studio 中打开顶层 CMake 项目，配置完成后按下表选择启动目标。先读 [ao.h](ao.h) 中的输入输出，再对照 [runner.cpp](runner.cpp) 的数值检查。

| 启动目标 | 本轮任务 |
|---|---|
| lesson10_example | 先运行示例，记录你预期会改变的区域 |
| lesson10 | 在 [exercise.cpp](exercise.cpp) 依次检查 elevation → horizon → accessibility → lighting |
| lesson10_bonus | 在 [handwritten.cpp](handwritten.cpp) 完成 smooth，用 [bonus.cpp](bonus.cpp) 核对边界条件 |

## 验收方法

先核对控制台各阶段 PASS，再到本课 output 目录按修改时间找图。对比 access_r5.tga 和 access_r24.tga 的暗区，再对照 access_filtered_r24.tga 与 shaded_filtered_r24.tga。

**补充自测**　先测一张深度恒定的平面，再在中心两侧各加一道凸起，最后测试画布角落。 想追踪数值如何变成图像，可从 [scene.cpp](scene.cpp) 的 render 开始读。
