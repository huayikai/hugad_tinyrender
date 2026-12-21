#include "shadow.h"
using namespace lesson09;
static bool close_to(double a,double b) { return std::abs(a-b)<1e-9; }
int main() try {
    Positions p{vec3{2,-1,3},vec3{4,3,-1},vec3{-2,1,5}};
    check(norm(world_point(p,{.25,.5,.25})-vec3{2,1.5,1.5})<1e-9,"A: world position");
    check(norm(world_point(p,{0,0,1})-p[2])<1e-9,"A: vertex order");
    std::cout<<"A PASS\n";

    auto vp=lesson05::identity();
    vp[0][3]=1;
    vp[3][3]=2;
    Sample s{};
    check(locate(vp,{.25,-1.1,.5},9,5,s) && s.x==7 && s.y==1 && close_to(s.z,-.25),
          "B: translation, divide by w, rounding or depth sign");
    check(locate(vp,{-3,2,-2},9,5,s) && s.x==0 && s.y==4 && close_to(s.z,1),"B: boundary");
    for (vec3 q: {vec3{-3.01,0,0},vec3{1.01,0,0},vec3{0,2.01,0},vec3{0,-2.01,0},vec3{0,0,3}})
        check(!locate(vp,q,9,5,s) && s.x==0 && s.y==4 && close_to(s.z,1),"B: reject before rounding, preserve out");
    vp[3][3]=0;
    check(!locate(vp,{},9,5,s),"B: invalid w");
    std::cout<<"B PASS\n";

    DepthBuffer map(7,5);
    map.test_and_set(3,2,.5);
    check(visible(map,{3,2,.25},.125)==0,"C: occluded");
    check(visible(map,{3,2,.375},.125)==1 && visible(map,{3,2,.5},0)==1,"C: equality and bias");
    check(visible(map,{3,2,.75},0)==1 && visible(map,{2,3,-1},0)==1,"C: closer or empty");
    std::cout<<"C PASS\n";

    auto id=lesson05::identity();
    check(close_to(intensity(map,id,{},.8,0,visible),.15),"D: keep ambient");
    check(close_to(intensity(map,id,{},.8,.5,visible),.83),"D: pass bias");
    auto partial=[](const DepthBuffer&,Sample q,double b){
        check(q.x==3 && q.y==2 && close_to(q.z,0) && close_to(b,.1),"D: filter arguments");
        return .25;
    };
    check(close_to(intensity(map,id,{},.8,.1,partial),.32),"D: fractional visibility");
    check(close_to(intensity(map,id,{2,0,0},.8,0,partial),.83),"D: outside map");
    std::cout<<"D PASS\n";
    render("03_no_bias.tga",world_point,intensity,visible,0);
    render("04_hard.tga",world_point,intensity,visible);
} catch (const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
