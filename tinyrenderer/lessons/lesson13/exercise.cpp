#include "msaa.h"

namespace lesson13 {
unsigned coverage(Triangle t,vec2 origin) {
    // A  返回四个采样点的覆盖掩码，可调用 inside。
    unsigned res = 0;
    for (int i = 0; i < 4; ++i)
    {
        vec2 temp = origin + offsets[i];
        if (inside(t, temp))
            res |= (1u << i);
    }
    return res;
}

unsigned depth_test(Pixel& px,unsigned mask,double z) {
    // B  只更新通过测试的深度，返回通过测试的掩码。
    unsigned res = 0;
    for (int i = 0; i < 4; ++i)
    {
        if ((mask & (1u << i)) && z > px[i].z)
        {
            res |= (1u << i);
            px[i].z = z;
        }
    }
    return res;
}

vec3 resolve(const Pixel& px) {
    // C 未覆盖的样本保留背景或先前的颜色，四份线性颜色都参与平均。
    vec3 res{};
    for (int i = 0; i < 4; ++i)
        res = res + px[i].rgb;
    return res / 4;
}

void msaa(Pixel& px,Triangle t,vec2 origin,double z,const Shader& shade) {
    // D  组合 A、B，按需着色，写回颜色。最后的 resolve 由框架调用。
    // mask 只代表几何覆盖。pass 还排除了被前面物体挡住的样本。
    unsigned mask = coverage(t, origin);
    unsigned pass = depth_test(px, mask, z);
    if (pass == 0)
        return;
    // 只要有可见样本，就在像素中心着色一次。即使中心本身恰好落在三角形外也如此。
    vec2 temp = { origin[0] + 0.5 , origin[1] + 0.5 };
    vec3 color = shade(temp);
    for (int i = 0; i < 4; ++i)
    {
        if (pass & (1u << i))
            px[i].rgb = color;
    }
    return;
}
}
