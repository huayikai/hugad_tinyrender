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
    // C  合并四份线性颜色。
    vec3 res{};
    for (int i = 0; i < 4; ++i)
        res = res + px[i].rgb;
    return res / 4;
}

void msaa(Pixel& px,Triangle t,vec2 origin,double z,const Shader& shade) {
    // D  组合 A、B，按需着色，写回颜色。最后的 resolve 由框架调用。
    unsigned mask = coverage(t, origin);
    unsigned pass = depth_test(px, mask, z);
    if (pass == 0)
        return;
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
