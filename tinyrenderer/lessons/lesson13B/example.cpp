#include "plot.h"
using namespace lesson13B;
int main() {
    Canvas c(1200,260);
    for(int i=0;i<3;++i) {
        double t=.25*(i+1);
        Points p;
        for(vec3 q:controls) p.push_back(.5*q+vec3{400.*i,15,0});
        c.polygon(p);
        // 固定四个控制点，展示单个参数下的三层构造。
        auto mix=[t](vec3 a,vec3 b){return (1-t)*a+t*b;};
        vec3 a=mix(p[0],p[1]),b=mix(p[1],p[2]),d=mix(p[2],p[3]);
        c.line(a,b,mint); c.line(b,d,mint);
        for(auto q:{a,b,d}) c.dot(q,mint,5);
        vec3 e=mix(a,b),f=mix(b,d);
        c.line(e,f,gold); c.dot(e,gold,5); c.dot(f,gold,5);
        vec3 point=mix(e,f);
        c.dot(point,white,8); c.dot(point,coral,6);
    }
    c.save("01_levels.tga");
}
