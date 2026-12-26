# 从一个像素读懂软件光栅化工程

[仓库导航](../../README.md) · [原课程与笔记](../lessons/README.md) · [主程序](app/main.cpp) · [管线接口](include/raster/renderer.h) · [自动化测试](tests/tests.cpp)

**先运行 `raster_demo`，再从 [main](app/main.cpp) 里的四次调用读起。** 场景沿用第 11 课的头像、地面、正交相机和平行光。保留同一套相机和光照参数，方便用已有结果检查重构。

## 1. 运行与复习

在 Visual Studio 用“打开文件夹”打开本目录，选择 x64 Release，等待 CMake 配置完成。已打开上一级 `tinyrenderer` 的话可以直接切换启动目标。

| 目标 | 作用 | 结果 |
|---|---|---|
| `raster_demo` | 读取 OBJ 与贴图，执行完整渲染流程 | 本目录的 `output/` 下有 9 张 TGA |
| `raster_tests` | 对构造的小场景和算法做数值检查 | 依次打印 7 组 PASS |
| `raster_demo --check` | 用真实模型检查画面是否含有受光面、投影、环境遮蔽和有效颜色 | 只打印检查结果，不写图片 |

在本目录使用装有 CMake 的 Visual Studio 2022 开发者命令行也可以复现。

```powershell
cmake -S . -B build -G "Visual Studio 17 2022" -A x64 -DCMAKE_TRY_COMPILE_CONFIGURATION=Release
cmake --build build --config Release -- /m:1 /nr:false
ctest --test-dir build -C Release --output-on-failure
.\build\Release\raster_demo.exe
```

如果只想复习插值和裁剪，运行 `ctest --test-dir build -C Release -R "raster_(transform|rasterizer)" --output-on-failure`。测试使用显式检查，Release 下也会执行。

## 2. 一帧是怎样画出来的

先在 [main.cpp](app/main.cpp) 找到 `make_scene`。它读取每个面角的位置、UV 和法线，把位置和法线变换到世界空间，给头像绑定两张贴图，再加上构成地面的两个三角形。往下看会遇到下面四行。

```cpp
auto shadow = shadow_pass(faces, light.vp, 512);
auto frame  = geometry_pass(faces, camera);
auto access = ambient_access(frame.view_z, 12, 3);
auto images = lighting_pass(frame, access, shadow, light, 1.5);
```

| 阶段 | 输入 | 产物 | 在回答什么问题 |
|---|---|---|---|
| [光源深度](src/renderer.cpp) | 世界空间三角形、光源 VP | `DepthBuffer shadow` | 光源沿每条视线最先看到什么？ |
| [相机几何](src/renderer.cpp) | 同一批三角形、相机 | `GBuffer frame` | 每个像素留下哪个表面，那个点的位置、颜色和法线是什么？ |
| [环境光可见度](src/occlusion.cpp) | 相机深度、半径、深度差阈值 | `Grid<double> access` | 从这个点看出去，周围有多开阔？ |
| [延迟着色](src/renderer.cpp) | G-buffer、两种可见度所需数据、光源和曝光 | `Images` | 当前表面能收到多少环境光、漫反射和高光？ |

前两步共用 [draw_triangle](src/rasterizer.cpp)。光源只需要最近深度，省去片元回调。相机传入回调，在深度通过时写入可见表面的属性。第四步不用再次访问三角形或纹理，移动光源只需更新光源方向、光源 VP、阴影图和着色结果。

### 跟一次裁剪后的插值

以前的几节课反复出现“遍历包围盒 → 重心坐标 → 深度测试 → 写颜色”。工程版只在 `rasterize` 中做一次这套遍历。可以在 [测试里的 test_rasterizer](tests/tests.cpp) 打断点，跟踪 9×9 画布的中心点 (4, 4)。

1. 原三角形三个顶点各携带一组单位权重 (1,0,0)、(0,1,0)、(0,0,1)。左边界外的顶点被裁掉后，交点仍记录自己由哪两个原顶点混合而来。
2. [clip_polygon](src/clip.cpp) 在齐次空间计算交点。得到的凸多边形按扇形拆为子三角形，随后 [project](src/transform.cpp) 才做透视除法。
3. 屏幕重心坐标直接插值缓存深度 `−z_ndc`。深度测试通过后，再把每个权重乘对应的 `1/w` 并归一化，用它插值子三角形顶点携带的原始权重。
4. 片元回调拿到相对原三角形的权重，便能用同一个 `interpolate` 恢复 UV、世界位置和法线。法线在混合后还要单位化。

测试里中心点相对原三角形的屏幕权重为 (1/6, 1/3, 1/2)，三个齐次 w 为 (1, 2, 4)。校正后的权重为 (4/11, 4/11, 3/11)，缓存深度仍应为 0。如果深度也用了校正权重，这个测试就会失败。

### 三种深度容易混在哪里

| 数据 | 坐标和单位 | 用途 |
|---|---|---|
| `geometry_pass` 的局部变量 `depth` | 相机视口，存 −z_ndc，近处大 | 只在相机这次绘制期间用于深度测试 |
| `shadow` | 光源视口，存光源投影的 −z_ndc | 世界点乘 lightVP 后再与它比较，bias 为 0.004 |
| `frame.view_z` | 正交相机空间的 z 乘每单位像素数 | AO 的 dz 和屏幕距离必须使用相同单位 |

当前相机宽度为 641，正交范围为 [−1.6, 1.6]。相邻像素中心有 640 个间隔，每世界单位对应 640 / 3.2 = 200 像素。只调分辨率时，若想保持 AO 对应的物理范围，就要相应调整 `pixels_per_unit`、半径 12 和深度阈值 3。

## 3. 从课程定位到工程模块

库名为 `raster`。公开接口在 [include/raster](include/raster/)，实现放在 [src](src/)。学习时可以先看头文件的输入和返回值，然后顺着下面的对应关系看实现。

| 原课 | 工程入口 | 复习重点 |
|---|---|---|
| [00](../lessons/lesson00.md) 与 [01](../lessons/lesson01/README.md) | [make_scene](app/main.cpp) · [draw_wireframe](src/rasterizer.cpp) | 用面角读 OBJ，先裁线段，后沿主轴画线 |
| [02](../lessons/lesson02/README.md) | [edge、barycentric、covered](src/rasterizer.cpp) | 权重存在表示三角形非退化，权重符号决定是否覆盖 |
| [03](../lessons/lesson03/README.md) | [Grid、DepthBuffer](include/raster/buffer.h) · [depth_image](src/rasterizer.cpp) | 整帧共享深度，统一行优先下标与背景值 |
| [04](../lessons/lesson04/README.md) | [interpolate](include/raster/rasterizer.h) · [sample_nearest、sample_bilinear](src/texture.cpp) | 位置和 UV 的下标可能不同，加载器已经转换 v |
| [05](../lessons/lesson05/README.md) | [变换与投影](src/transform.cpp) | 列向量、相机朝 −Z、齐次除法、透视校正 |
| [06](../lessons/lesson06/README.md) | [clip_polygon、clip_segment](src/clip.cpp) | 六个半空间和插值属性，失败时保留线段原端点 |
| [07](../lessons/lesson07/README.md) | [光照与高光](src/lighting.cpp) | 模型逆转置只算一次，Gouraud 与逐片元光照插值的量不同 |
| [08](../lessons/lesson08/README.md) | [derivatives、decode_normal、to_world](src/lighting.cpp) | 面级 UV 偏导与片元级切线基分开计算，保留镜像 UV 的手性 |
| [09](../lessons/lesson09/README.md) | [locate、visible、pcf](src/occlusion.cpp) | 先变换到光源空间，再比较深度，最后平均可见度 |
| [10](../lessons/lesson10/README.md) | [horizon、accessibility、ambient_access](src/occlusion.cpp) | 正反方向配对，先算完整原图，再跨深度相近的邻居滤波 |
| [11](../lessons/lesson11/README.md) | [GBuffer 与各阶段](src/renderer.cpp) · [compose、encode](src/lighting.cpp) | 延迟着色，区分直接光与环境光，最后再做显示编码 |
| [12](../lessons/lesson12/README.md) | [MipChain、lod、trilinear、anisotropic](src/texture.cpp) | 纹素单位的足迹、周期寻址、长轴最多八次采样 |
| [13](../lessons/lesson13/README.md) | [draw_samples、resolve](src/sampling.cpp) | 一套覆盖和深度规则，两种着色频率 |
| [13A](../lessons/lesson13A/README.md) | [sdf](src/sdf.cpp) | 距离场、差分法线、布尔与平滑并集 |
| [13B](../lessons/lesson13B/README.md) | [bezier](src/bezier.cpp) | 任意阶曲线求值、导数、接缝手柄、双三次曲面 |
| [13C](../lessons/lesson13C/README.md) | [mesh](src/mesh.cpp) | 一次构建半边、一环与边界信息，平滑与 Loop 共用同一套拓扑规则 |

**哪些功能默认启用？** 主场景沿用正交投影、整数像素中心单点采样、最近邻模型纹理、切线空间法线贴图、3×3 PCF 和屏幕空间 AO。透视投影、Mipmap、多重采样和几何处理可在 [tests.cpp](tests/tests.cpp) 看最小调用示例。第 13C 课暂缓的 QEM 未纳入库。

## 4. 对照输出定位问题

| 图片 | 先观察 | 出错先查 |
|---|---|---|
| `00_wireframe.tga` | 线框轮廓与地面边界，允许看到背面线条 | 面角索引、VP、线段裁剪 |
| `01_light.tga` / `02_camera.tga` | 光源和相机各自看见的最近表面 | 相机朝向、深度正负与坐标系 |
| `03_normal.tga` | 脸颊、鼻翼处的凹凸方向，平坦地面应偏绿 | TGA 的 BGR 顺序、UV 接缝、TBN |
| `04_base.tga` | 只有底色和简单受光时的明暗 | 底色纹理、法线、光照方向 |
| `05_visibility.tga` | 地面投影与边缘灰阶 | 光源投影、bias、PCF 的图内样本数 |
| `06_access.tga` | 眼窝、鼻翼等凹陷处的局部变暗 | 深度单位、半径、平滑阈值 |
| `07_final.tga` | 沿用原课 8 位底色合成，便于对照 [参考图](../lessons/lesson11/reference/) | 漫反射与高光乘光源可见度，环境项乘 AO |
| `08_tonemapped.tga` | 近似解码底色，在浮点线性空间光照，曝光 1.5 后做 Reinhard 和幂编码 | 不要对法线、深度或遮蔽值做颜色解码 |

## 5. 三个值得自己动手的改动

- **改变光照。** 修改 [main.cpp](app/main.cpp) 里的 L，观察哪几张图保持相同。再给 `geometry_pass` 设断点，考虑同一帧能否复用一次几何结果来生成多个光照版本。
- **替换过滤器。** 在 [renderer.cpp](src/renderer.cpp) 中只把底色采样换为 `sample_bilinear`。预期深度、法线、05 和 06 都不变。若要使用第 12 课的 Mipmap，还需要线性纹理金字塔与相邻像素的 UV 增量，注意课程里的重复寻址和当前模型的截断寻址不同。
- **改为透视相机。** 可以先在 [test_transform](tests/tests.cpp) 观察近远平面。接入完整场景时，每个片元的观察方向应由 `eye - world` 求得，AO 的像素与世界距离换算也会随深度变动。当前 `OrthoCamera` 的常量视线和固定比例只适用于正交相机。

## 6. 代码边界

库的 C++ 源码不包含旧课程头文件，也不链接各课的练习目标。它复用上一级的向量矩阵和 TGA 支持。示例另用原 OBJ 加载器和模型资源。材质里的纹理指针只借用已有纹理，必须保证它们在 `geometry_pass` 完成前仍有效。G-buffer 保存的是取样后的值，此后的着色不再读取模型。
