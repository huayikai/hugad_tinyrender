#include "lighting.h"
using namespace lesson07;
static void check(bool ok,const char* why) {
    if (!ok) throw std::runtime_error(why);
}
static TGAColor vertex_shade(const TGAImage& tex,const TriangleUV& uv,
                             const Normals& ns,const vec3& w,const vec3& L) {
    auto color=lesson04::sample_nearest(tex,lesson04::interpolate_uv(uv,w));
    return lesson04::modulate(color,.1+.9*gouraud(ns,w,L));
}
int main() try {
    vec3 x{1,0,0},y{0,1,0},z{0,0,1};
    auto m=lesson05::identity();
    m[0][0]=2; m[1][3]=5;
    check(norm(world_normal(m,{1,1,0})-normalized(vec3{1,2,0}))<1e-8,
          "A: check nonuniform scale, translation and unit length");
    auto rot=lesson05::model_matrix({},lesson05::radians(90),1);
    check(norm(world_normal(rot,z)-x)<1e-8,"A: check rotation");
    std::cout<<"A PASS\n";
    auto near=[](double a,double b){return std::abs(a-b)<1e-8;};
    check(near(lambert(z*3,{0,3,4}),.8) && near(lambert(z,z*(-1)),0)
       && near(lambert({},x),0) && near(lambert(x,{}),0),"B: direction, normalization or zero");
    std::cout<<"B PASS\n";
    Normals ns{x,y,z};
    vec3 w{.2,.3,.5};
    check(near(gouraud(ns,w,z*2),.5) && near(gouraud(ns,w,{1,-1,0}),.2/std::sqrt(2.)),
          "C: clamp each vertex before interpolation");
    std::cout<<"C PASS\n";
    check(norm(fragment_normal(ns,w)-normalized(w))<1e-8 &&
          norm(fragment_normal({x,x*(-1),z},{.5,.5,0}))<1e-8,"D: normalize after interpolation or handle cancellation");
    std::cout<<"D PASS\n";
    TGAImage tex(3,3,TGAImage::RGB);
    tex.set(1,1,rgb(200,120,80));
    TriangleUV uv{{{0,0},{1,0},{0,1}}};
    for (vec3 light : {z,z*(-1)}) {
        auto c=shade(tex,uv,ns,w,light);
        auto expected=lesson04::modulate(rgb(200,120,80),light.z>0?.1+.45/std::sqrt(.38):.1);
        for (int i=0;i<3;++i) check(c[i]==expected[i],"E: UV, fragment diffuse or ambient");
    }
    std::cout<<"E PASS\n";
    render(vertex_shade,"gouraud.tga",{-1,1,2});
    render(shade,"phong.tga",{-1,1,2});
    return 0;
} catch (const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}

