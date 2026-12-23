#include "msaa.h"
using namespace lesson13;

// 单点基线只使用第 0 个槽，采样位置取像素中心。
static void single(Pixel& px,Triangle t,vec2 o,double z,const Shader& shade) {
    vec2 p=o+vec2{.5,.5};
    if(inside(t,p) && z>px[0].z) px[0]={z,shade(p)};
}
int main() {
    render("01_single",single,[](const Pixel& px){return px[0].rgb;});
}
