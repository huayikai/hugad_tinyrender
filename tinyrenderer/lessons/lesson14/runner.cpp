#include "ray.h"
#include <stdexcept>
using namespace lesson14;
namespace {
bool near(double a,double b) { return std::abs(a-b)<1e-7; }
bool same(vec3 a,vec3 b) { return norm(a-b)<1e-7; }
void check(bool ok,const char* why) {
    if(!ok) throw std::runtime_error(why);
}
}
int main() try {
    double f=std::acos(-1.)/2;
    Ray mid=camera(2,1,5,3,f);
    check(same(mid.o,{}) && same(mid.d,{0,0,-1}),"A: center ray");
    check(same(camera(0,0,4,2,f).d,normalized(vec3{-1.5,-.5,-1})),"A: lower left / aspect");
    check(same(camera(1,2,2,3,f/2).d,normalized(vec3{1.,2.,-3/std::tan(f/4)})),"A: vertical FOV");
    std::cout<<"A PASS\n";

    Sphere s{{0,0,-4},1,{}};
    Ray r{{},{0,0,-2}};
    auto root=[&](Ray ray,double a,double b,double expected) {
        return near(intersect(ray,s,a,b).value_or(inf),expected);
    };
    check(root(r,0,inf,1.5),"B: non-unit direction");
    check(root(r,1.5,inf,2.5),"B: skip excluded near root");
    check(!intersect(r,s,1.5,2.5),"B: open interval");
    check(root({s.center,{0,1,0}},0,inf,1),"B: inside");
    check(root({{1,0,0},r.d},0,inf,2),"B: tangent");
    check(!intersect({{2,0,0},r.d},s,0,inf) && !intersect({{},-1*r.d},s,0,inf),"B: miss / behind");
    std::cout<<"B PASS\n";

    Scene scene{{{0,0,-8},2,{}},s,s};
    auto hit=closest(r,scene,0,inf);
    check(hit && hit->id==1 && near(hit->t,1.5),"C: nearest / tie");
    check(same(hit->p,{0,0,-3}) && same(hit->n,{0,0,1}),"C: position / outward normal");
    auto farHit=closest(r,scene,2.5,inf);
    check(farHit && farHit->id==0 && same(farHit->n,{0,0,1}),"C: lower bound / unit normal");
    check(!closest(r,scene,0,1.5) && !closest(r,{},0,inf),"C: upper bound / empty");
    std::cout<<"C PASS\n";
    render("02_primary.tga",{camera,closest});

    vec3 up{0,1,0},lamp{0,4,0};
    check(blocked({},up,lamp,{{{0,2,0},.3,{}}}),"D: blocker between surface and light");
    check(!blocked({},up,lamp,{{{0,5,0},.5,{}}}),"D: behind light");
    check(!blocked({},up,lamp,{{{0,-1+eps/2,0},1,{}}}),"D: offset ray origin");
    check(blocked({},up,{3,4,0},{{{1.5,2,0},.2,{}}}),"D: oblique light");
    std::cout<<"D PASS\n";
    render("03_shadow.tga",{camera,closest,blocked});
#ifdef WITH_BONUS
    auto reflected=bounce({{},{2,-2,0}},{1,0,{2,-2,0},up});
    check(same(reflected.o,{2,-2+eps,0}) && same(reflected.d,normalized(vec3{1,1,0})),"Bonus: offset / unit reflection");
    vec3 n=normalized(vec3{1,1,0});
    check(same(bounce({{},{-1,0,0}},{1,0,{},n}).d,{0,1,0}),"Bonus: tilted normal");
    std::cout<<"Bonus PASS\n";
    render("04_mirror.tga",{camera,closest,blocked,bounce});
#endif
    return 0;
} catch(const std::exception& e) {
    std::cerr<<"FAIL "<<e.what()<<std::endl;
    return 1;
}
