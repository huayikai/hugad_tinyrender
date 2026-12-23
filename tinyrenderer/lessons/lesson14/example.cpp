#include "ray.h"
using namespace lesson14;
int main() {
    // 从正交相机观察球体轮廓，独立于练习代码。
    auto ortho = [](int x,int y,int w,int h,double) -> Ray {
        return {{(x+.5-w*.5)*4/h,(y+.5-h*.5)*4/h,0},{0,0,-1}};
    };
    auto front = [](Ray r,const Scene& scene,double lo,double hi) -> Result {
        Result result;
        for(int i=0;i<int(scene.size());++i) {
            auto& s=scene[i];
            vec3 q=r.o-s.center;
            double z2=s.radius*s.radius-q.x*q.x-q.y*q.y;
            if(z2<0) continue;
            double t=q.z-std::sqrt(z2);
            if(t<=lo || t>=hi) continue;
            hi=t;
            result=Hit{t,i,r.at(t),normalized(r.at(t)-s.center)};
        }
        return result;
    };
    render("01_ortho.tga",{ortho,front});
}

