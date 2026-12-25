#include "field.h"
using namespace lesson13A;
int main() {
    auto test=[](const char* name,Field f,vec3 p,double h,vec3 expected) {
        vec3 v=normal(f,p,h);
        bool ok=norm(v-expected)<1e-7;
        std::cout << name << (ok ? " PASS" : " FAIL") << "  got " << v << '\n';
        return ok;
    };
    auto plane=[](vec3 p){return 2*p.x-3*p.y+6*p.z;};
    vec3 c{1,2,3}, p{4,6,3}, n{.6,.8,0};
    Field sdf=[=](vec3 q){return norm(q-c)-5;};
    bool ok=test("A plane",plane,c,1e-4,vec3{2,-3,6}/7.);
    ok &= test("B sphere",sdf,p,1e-4,n);
    ok &= test("B squared",[=](vec3 q){return (q-c)*(q-c)-25;},p,1e-4,n);
    ok &= test("C flipped",[=](vec3 q){return -sdf(q);},p,1e-4,-1*n);
    ok &= test("D constant",[](vec3){return 5.;},p,1e-4,{});
    ok &= test("D rounded",plane,c,1e-20,{});
    ok &= test("D zero step",plane,c,0,{});
    ok &= test("D negative step",plane,c,-1,{});
    return ok?0:1;
}
