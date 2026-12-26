#include "pipeline.h"

namespace lesson05
{
Mat4 model_matrix(const vec3& offset, double angle_y, double uniform_scale)
{
    // 任务 A：独立构造模型矩阵，依次做统一缩放、绕世界原点的 Y 轴旋转、平移。
    // 输入：有限数值，uniform_scale > 0。列向量，右手系正角度。
    // 例：正 Y 轴旋转 90 度，应将 +X 方向转到 -Z 方向。
    // 不改输入；可调用 identity()，或自行组合多个 Mat4。
    
    //先缩放，直接使用单位矩阵变换即可
    Mat4 zooming = identity();
    for (int i = 0; i < 3; ++i)
    {
        zooming[i][i] *= uniform_scale;
    }

    //旋转，这里确定了是绕y轴旋转，如果不是的话还需要进行处理，这里就直接写旋转矩阵了
    Mat4 spin{};
    spin[0][0] = std::cos(angle_y);
    spin[0][2] = std::sin(angle_y);
    spin[1][1] = 1.0;
    spin[2][0] = -std::sin(angle_y);
    spin[2][2] = std::cos(angle_y);
    spin[3][3] = 1.0;
    
    //平移
    Mat4 translation = identity();
    for (int i = 0; i < 3; ++i)
    {
        translation[i][3] = offset[i];
    }

    // 矩阵左乘列向量，最右边先起作用。把平移写在最左边可避免位移也被缩放。
    return translation * spin * zooming;
}

Mat4 look_at(const vec3& eye, const vec3& target, const vec3& up)
{
    // 任务 B：把世界坐标变到相机坐标，包含相机旋转与平移。
    // 输入：eye != target，up 非零且不与视线平行；均为有限数值。
    // 相机在原点、朝 -Z 看、+Y 朝上；eye 映射到 (0,0,0,1)，target 的相机 z 为负。
    // 变换只改变观察坐标，不改变世界中的相机/物体数据。
    // 相机朝 −Z 看，所以相机的正 Z 轴 b 指向后方。重算 u 可去掉 up 中沿视线的分量。
    vec3 b = normalized(eye - target);
    vec3 right = normalized(cross(up , b));
    vec3 u = cross(b, right);
    Mat4 res{};
    for (int i = 0; i < 3; i++)
    {
        res[0][i] = right[i];
        res[1][i] = u[i];
        res[2][i] = b[i];
    }
    res[3][3] = 1.0;
    // 每一行实际计算 dot(轴, P − eye)，最后一列就是减去眼睛在该轴上的投影。
    res[0][3] = -(right * eye);
    res[1][3] = -(u * eye);
    res[2][3] = -(b * eye);
    return res;
}

Mat4 perspective(double vertical_fov, double aspect, double near_plane, double far_plane)
{
    // 任务 C：构造对称透视投影矩阵，不使用上游 our_gl.cpp 的简化投影。
    // 输入：0 < vertical_fov < pi，aspect = 画布宽/高 > 0，0 < near < far。
    // 相机看向 -Z，clip.w = -camera.z；near/far 均为正距离。
    // 除以 w 后：近平面 z_ndc=-1，远平面 z_ndc=+1；x/y 的视锥边界映射到 ±1。
    // 函数只返回矩阵，不在这里做齐次除法或视口变换。

    // 在 z = −1 的平面上，半高为 tan(fov/2)，半宽还要乘 aspect。
    Mat4 res{}; 
    double k = 1.0 / std::tan(vertical_fov / 2);
    res[0][0] = k / aspect;
    res[1][1] = k;
    res[2][2] = -(near_plane + far_plane) / (far_plane - near_plane);
    res[2][3] = -(2 * near_plane * far_plane) / (far_plane - near_plane);
    res[3][2] = -1;
    return res;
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

    // 先检查 w 再做透视除法。所有检查通过前保持输出参数不变。
    if ((!(std::isfinite(clip.x) && std::isfinite(clip.y) && std::isfinite(clip.z) && std::isfinite(clip.w))) || clip.w <= epsilon)
        return false;
    vec3 p_ndc = clip.xyz() / clip.w;
    if (p_ndc.z < -1 - epsilon || p_ndc.z > 1 + epsilon)
        return false;
    vec3 screen;
    screen.x = (p_ndc.x + 1) * (width - 1) / 2;
    screen.y = (p_ndc.y + 1) * (height - 1) / 2;
    // 近平面在 NDC 中是 −1。这里取反一次，让近处的缓存值更大，兼容第 3 课。
    screen.z = -p_ndc.z;
    double inv_w = 1 / clip.w;
    result.screen = screen;
    // 这里保存inv_w是为了后续在计算重心坐标的时候计算正确的纹理坐标
    result.inv_w = inv_w;
    return true;
}

vec3 perspective_weights(const vec3& screen_weights, const vec3& inverse_w)
{
    // 任务 E：由屏幕权重得到透视校正的属性权重，保持三个角点的对应关系。
    // 输入：权重非负、和为 1；inverse_w 为正有限数，分母大于 epsilon。
    // 输出：和为 1，三个 w 相同时与输入一致。不取整，不截断。
    // 先分别乘 1/w，再除以三项之和。这个分母也是当前片元插值得到的 1/w。
    vec3 weights;
    weights.x = screen_weights.x * inverse_w.x;
    weights.y = screen_weights.y * inverse_w.y;
    weights.z = screen_weights.z * inverse_w.z;
    double sum = weights.x + weights.y + weights.z;
    return weights / sum;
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
    
    //计算包围盒
    ProjectedVertex p_a = triangle[0];
    ProjectedVertex p_b = triangle[1];
    ProjectedVertex p_c = triangle[2];
    vec3 a = p_a.screen;
    vec3 b = p_b.screen;
    vec3 c = p_c.screen;
    Triangle3 screen = { a , b , c };
    vec3 inverse_w = { p_a.inv_w, p_b.inv_w, p_c.inv_w };
    int xmin = static_cast<int>(std::floor(std::min({ a.x , b.x , c.x })));
    int xmax = static_cast<int>(std::ceil(std::max({ a.x , b.x , c.x })));
    int ymin = static_cast<int>(std::floor(std::min({ a.y , b.y , c.y })));
    int ymax = static_cast<int>(std::ceil(std::max({ a.y , b.y , c.y })));
    //判断在不在画框内
    xmin = std::max(xmin, 0);
    xmax = std::min(image.width() - 1, xmax);
    ymin = std::max(ymin, 0);
    ymax = std::min(image.height() - 1, ymax);
    //如果有问题就返回
    if (xmin > xmax || ymin > ymax)
        return;

    // 覆盖测试只用屏幕 xy，深度和属性稍后分别插值。
    lesson02::Triangle screen2 = lesson03::xy_triangle(screen);
    //遍历
    for (int x = xmin; x <= xmax; ++x)
    {
        for (int y = ymin; y <= ymax; ++y)
        {
            //判断在不在三角形内
            vec2 p = { static_cast<double>(x), static_cast<double>(y) };
            vec3 weights;
            if (!lesson02::barycentric(screen2, p, weights))
                return;
            if (weights[0] >= -epsilon && weights[1] >= -epsilon && weights[2] >= -epsilon)
            {
                // z_ndc 已含一次透视除法，在屏幕上是线性的。再用校正权重会重复修正。
                double z = weights[0] * a.z + weights[1] * b.z + weights[2] * c.z;

                //判断深度
                if (!depth.test_and_set(x, y, z))
                    continue;

                //修正后的权重和未修正权重之间的对比
                vec3 uv_weights = correct_uv ? perspective_weights(weights, inverse_w) : weights;

                vec2 p_uv = uv[0] * uv_weights[0] + uv[1] * uv_weights[1] + uv[2] * uv_weights[2];

                TGAColor tex_color = sampler(texture, p_uv);
                TGAColor final_color = lesson04::modulate(tex_color, intensity);
                image.set(x, y, final_color);
            }
        }
    }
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

    int tot_faces = model.nfaces();
    //常量引用，减少复制
    const TGAImage& texture = model.diffuse();
    Mat4 vp = projection * view;
    for (int face = 0; face < tot_faces; ++face)
    {
        Triangle3 world_triangle;
        TriangleUV uv;
        ProjectedTriangle projected_triangle;
        bool valid = true;
        for (int corner = 0; corner < 3; ++corner)
        {
            vec4 world_h = model_transform * model.vert(face, corner);
            world_triangle[corner] = world_h.xyz();

            vec4 clip = vp * world_h;
            if (!project_vertex(clip, image.width(), image.height(), projected_triangle[corner]))
            {
                valid = false;
                break;
            }
            uv[corner] = model.uv(face, corner);
        }
        if (!valid)
            continue;
        double intensity = use_lighting ? lesson03::face_intensity(world_triangle , light_to_source) : 1.0;

        fill_projected_triangle(image, depth, projected_triangle, uv, texture, intensity, true, lesson04::sample_nearest);
    }
}
} // namespace lesson05
