# 第 07 课 · 平滑着色与镜面高光

[课程目录](../README.md) · [详细讲解与思考题](review.md)

> 白色高光意味着光线和法线平行吗？

在 Visual Studio 中打开顶层 CMake 项目，配置完成后按下表选择启动目标。先读 [lighting.h](lighting.h) 中的输入输出，再对照 [runner.cpp](runner.cpp) 的数值检查。

| 启动目标 | 本轮任务 |
|---|---|
| lesson07_example | 先运行示例，记录你预期会改变的区域 |
| lesson07 | 在 [exercise.cpp](exercise.cpp) 依次检查 world_normal → lambert → gouraud → fragment_normal → shade |
| lesson07_bonus | 在 [handwritten.cpp](handwritten.cpp) 完成 specular，用 [bonus.cpp](bonus.cpp) 核对边界条件 |

## 验收方法

先核对控制台各阶段 PASS，再到本课 output 目录按修改时间找图。对比 gouraud.tga 和 phong.tga 的脸颊明暗过渡。再看 specular.tga，沿鼻梁找高光。

**补充自测**　将 L 乘 5，观察亮度是否保持不变。再令 L 和 V 方向相反，检查零半程向量。 想追踪数值如何变成图像，可从 [scene.cpp](scene.cpp) 的 render 开始读。
