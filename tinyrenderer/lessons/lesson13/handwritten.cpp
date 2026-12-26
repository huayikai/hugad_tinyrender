#include "msaa.h"

namespace lesson13 {
void ssaa(Pixel& px,Triangle t,vec2 origin,double z,const Shader& shade) {
    // 挑战：保持相同的覆盖和深度规则，改为逐样本着色。
    unsigned mask = coverage(t, origin);
    unsigned pass = depth_test(px, mask, z);
    if (pass == 0)
        return;
    for (int i = 0; i < 4; ++i)
    {
        // 与 MSAA 共用覆盖和深度规则。着色坐标随样本变化，像素内的条纹才会被多次采样。
        vec2 temp = origin + offsets[i];
        if (pass & (1u << i))
        {
            px[i].rgb = shade(temp);
        }   
    }
    return;
}
}
