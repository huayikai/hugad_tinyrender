#include "mipmap.h"
#include <iostream>
#include <stdexcept>
using namespace lesson12;

static void check(bool ok,const char* why) {
    if(!ok) throw std::runtime_error(why);
}
static bool near(vec3 a,vec3 b) { return norm(a-b)<1e-7; }
static Level ramp(int w,int h) {
    Level t(w,h);
    for(int i=0;i<w*h;++i) t.data[i]={i/16.,.25,1.-i/16.};
    return t;
}
int main() try {
    auto a=reduce(ramp(4,2));
    check(a.w==2 && a.h==1,"A: 4x2 must become 2x1");
    check(near(a.at(0,0),{2.5/16,.25,1-2.5/16}) &&
          near(a.at(1,0),{4.5/16,.25,1-4.5/16}),"A: average each block in linear RGB");
    for(auto t:{ramp(1,4),ramp(4,1)}) {
        auto b=reduce(t);
        check(b.w*b.h==2 && near(b.data.at(1),{2.5/16,.25,1-2.5/16}),"A: thin texture");
    }
    check(near(reduce(ramp(1,1)).at(0,0),{0,.25,1}),"A: singleton");
    std::cout<<"PASS A\n";

    auto q=build(ramp(8,2));
    check(q.size()==4 && build(ramp(1,1)).size()==1,"B: count levels through 1x1");
    for(int i=0;i<4;++i)
        check(q[i].w==(8>>i) && q[i].h==(i?1:2),"B: wrong dimensions");
    check(near(q[0].at(1,0),{1./16,.25,15./16}) &&
          near(q[3].at(0,0),{7.5/16,.25,1-7.5/16}),"B: check base and final values");
    auto p=build(board());
    check(p.size()==10,"B: 512x512 needs 10 levels");
    save(p[2],"03_mip2.tga");
    std::cout<<"PASS B\n";

    auto test=[&](vec2 x,vec2 y,double want) {
        check(std::abs(lod(q,x,y)-want)<1e-7,"C: check texel units, both axes, log2 and clamp");
    };
    test({}, {},0); test({.01,0},{},0); test({0,-1},{},1);
    test({.25,1},{0,.25},1.5); test({}, {-.5,0},2); test({0,16},{},3);
    render("04_lod.tga",p,[](const Pyramid& m,Footprint f){
        double d=lod(m,f.dx,f.dy)/double(m.size()-1);
        return vec3{d,d,d};
    });
    std::cout<<"PASS C\n";

    vec2 uv{-.12,1.31};
    for(double d:{-1.,0.,.25,1.6,3.,4.}) {
        double t=std::clamp(d,0.,3.);
        int i=int(t);
        vec3 expected=bilinear(q[i],uv)*(1-(t-i))+bilinear(q[std::min(i+1,3)],uv)*(t-i);
        check(near(trilinear(q,uv,d),expected),"D: fractional LOD or boundary");
    }
    render("05_trilinear.tga",p,[](const Pyramid& m,Footprint f){
        return trilinear(m,f.uv,lod(m,f.dx,f.dy));
    });
    std::cout<<"PASS D\n";
#ifdef WITH_BONUS
    auto m=build(ramp(8,2));
    auto probe=[&](vec2 x,vec2 y,int count,double d){
        vec3 expected{};
        for(int i=0;i<count;++i)
            expected=expected+trilinear(m,uv+((i+.5)/count-.5)*x,d);
        for(bool swap:{false,true})
            check(near(anisotropic(m,{uv,swap?y:x,swap?x:y}),expected/count),
                  "Bonus: check axis, sample centers, count and effective width");
    };
    probe({},{},1,0); probe({.4375,0},{0,.5},4,0);
    probe({0,2},{.1875,0},3,std::log2(1.5));
    probe({2,0},{},8,1);
    render("06_anisotropic.tga",p,anisotropic);
    std::cout<<"PASS Bonus\n";
#endif
    return 0;
} catch(const std::exception& e) {
    std::cerr<<"FAIL "<<e.what()<<"\n";
    return 1;
}
