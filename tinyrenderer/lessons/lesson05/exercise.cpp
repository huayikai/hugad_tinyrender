#include "pipeline.h"

namespace lesson05
{
Mat4 model_matrix(const vec3& offset, double angle_y, double uniform_scale)
{
    // 任务 A：独立构造模型矩阵，依次做统一缩放、绕世界原点的 Y 轴旋转、平移。
    // 输入：有限数值，uniform_scale > 0。列向量，右手系正角度。
    // 例：正 Y 轴旋转 90 度，应将 +X 方向转到 -Z 方向。
    // 不改输入；可调用 identity()，或自行组合多个 Mat4。
    throw std::logic_error("TODO A: model_matrix");
}

Mat4 look_at(const vec3& eye, const vec3& target, const vec3& up)
{
    // 任务 B：把世界坐标变到相机坐标，包含相机旋转与平移。
    // 输入：eye != target，up 非零且不与视线平行；均为有限数值。
    // 相机在原点、朝 -Z 看、+Y 朝上；eye 映射到 (0,0,0,1)，target 的相机 z 为负。
    // 变换只改变观察坐标，不改变世界中的相机/物体数据。
    throw std::logic_error("TODO B: look_at");
}

Mat4 perspective(double vertical_fov, double aspect, double near_plane, double far_plane)
{
    // 任务 C：构造对称透视投影矩阵，不使用上游 our_gl.cpp 的简化投影。
    // 输入：0 < vertical_fov < pi，aspect = 画布宽/高 > 0，0 < near < far。
    // 相机看向 -Z，clip.w = -camera.z；near/far 均为正距离。
    // 除以 w 后：近平面 z_ndc=-1，远平面 z_ndc=+1；x/y 的视锥边界映射到 ±1。
    // 函数只返回矩阵，不在这里做齐次除法或视口变换。
    throw std::logic_error("TODO C: perspective");
}

bool project_vertex(const vec4& clip, int width, int height, ProjectedVertex& result)
{
    // 任务 D：校验齐次位置，完成透视除法和视口变换，并保留 1/w。
    // width/height >= 2。clip 任一分量非有限或 w <= epsilon 时返回 false。
    // z_ndc 超出 [-1-epsilon,1+epsilon] 时返回 false；容差内不截断 z。
    // 成功：x/y 从 [-1,1] 映射到 [0,width-1]/[0,height-1]，保留浮点精度；
    // screen.z = -z_ndc，inv_w = 1/clip.w。失败不得改变 result。
    // 不因 x/y 超出 NDC 范围而丢点；屏幕包围盒会与画布求交。
    // 不对整条 clip 向量归一化；vec4::xyz() 只取分量，不会自动除以 w。
    throw std::logic_error("TODO D: project_vertex");
}

vec3 perspective_weights(const vec3& screen_weights, const vec3& inverse_w)
{
    // 任务 E：由屏幕权重得到透视校正的属性权重，保持三个角点的对应关系。
    // 输入：权重非负、和为 1；inverse_w 为正有限数，分母大于 epsilon。
    // 输出：和为 1，三个 w 相同时与输入一致。不取整，不截断。
    throw std::logic_error("TODO E: perspective_weights");
}

void fill_projected_triangle(TGAImage& image, DepthBuffer& depth,
    const ProjectedTriangle& triangle, const TriangleUV& uv, const TGAImage& texture,
    double intensity, bool correct_uv, Sampler sampler)
{
    // 任务 F：整段实现带透视属性的光栅化，可参考自己的第四讲。
    // 输入：有限、普通像素尺度，inv_w > 0，image/depth 同尺寸，纹理非空。
    // 屏幕 z 已是 -z_ndc。深度使用【屏幕重心权重】线性插值；不能再套 E。
    // correct_uv=true：UV 使用任务 E 的校正权重；false：使用原屏幕权重做对照。
    // 覆盖判定容差沿用 epsilon。可直接将覆盖判定接受的微小负权重用于插值。
    // 保留包围盒求交、退化、反向顶点、共享深度、严格比较和黑色遮挡的约定。
    // 要调用传入的 sampler 与 lesson04::modulate；不能直接调用第四讲的整段光栅化，
    // 因为第四讲只接受没有 inv_w 的顶点，UV 插值方式也已经固定。
    throw std::logic_error("TODO F: fill_projected_triangle");
}

void render_model(const Model& model, TGAImage& image, DepthBuffer& depth,
    const Mat4& model_transform, const Mat4& view, const Mat4& projection,
    const vec3& light_to_source, bool use_lighting)
{
    // 任务 G：接通 M/V/P、逐角点 UV、投影、光照与新光栅化。
    // model_transform 只含统一正缩放/旋转/平移；view/projection 与本课约定一致。
    // 光照在【世界空间】计算：用 M 变换后的三个位置求面法线；光向量也在世界空间。
    // 不用 NDC/屏幕位置求法线，不把相机旋转作用到世界光方向。
    // 纹理沿用 model.uv(face,corner) 与 model.diffuse()，不要再翻转 v。
    // 任一角点 project_vertex 失败，就跳过整面；本课暂不切割跨近/远平面的三角形。
    // 预置场景全部位于近/远平面之间；x/y 越界交给光栅化包围盒，不跳过整面。
    // 所有面共用 depth；无光照模式 intensity=1；不做背面剔除。
    throw std::logic_error("TODO G: render_model");
}
} // namespace lesson05
