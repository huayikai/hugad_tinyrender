#include "msaa.h"
#include <cstdlib>
using namespace lesson13;

static void check(bool ok,const char* message) {
    if(!ok) {
        std::cerr<<"FAIL "<<message<<'\n';
        std::exit(1);
    }
}
static bool near(vec3 a,vec3 b) { return norm(a-b)<1e-8; }
static Triangle left(double x) { return {{x,-5},{x,6},{-10,0}}; }
static void test_draw(Draw draw,bool perSample) {
    Pixel px{};
    int calls=0;
    Shader shader=[&](vec2 p){++calls; return vec3{p.x,p.y,1};};
    draw(px,left(-1),{},2,shader);
    check(!calls,"empty mask must skip shading");
    draw(px,left(.5),{},2,shader);
    check(calls==(perSample?2:1),"left half: shader count");
    draw(px,left(.5),{},1,shader);
    check(calls==(perSample?2:1),"fully occluded: shader count");
    draw(px,left(2),{},1,shader);
    check(calls==(perSample?4:2),"partial occlusion: shader count");
    for(int i=0;i<4;++i) {
        vec2 p=perSample?offsets[i]:vec2{.5,.5};
        check(px[i].z==(i%2?1:2) && near(px[i].rgb,{p.x,p.y,1}),"depth / shader position");
    }
    Pixel q{};
    draw(q,{{3.2,1},{3.2,4},{1,2}},{3,2},4,shader);
    check(near(q[2].rgb,perSample?vec3{3.125,2.625,1}:vec3{3.5,2.5,1}),"thin edge at nonzero origin");
    check(near(q[0].rgb,{}) && near(q[1].rgb,{}) && near(q[3].rgb,{}),"preserve background");
}
int main() {
    check(coverage(left(.5),{})==5,"A left half");
    check(coverage(left(-1),{})==0 && coverage(left(2),{})==15,"A empty / full");
    check(coverage({{3,2},{5,2},{3,2.55}},{3,2})==1,"A offset / bit order");
    check(coverage({{0,.7},{2,.7},{0,3}},{})==8,"A upper sample");
    std::cout<<"PASS A\n";
    Pixel px{};
    px[0]={3,{1,0,0}};
    px[1].z=2;
    check(depth_test(px,7,2)==4,"B strict depth comparison");
    check(px[0].z==3 && px[1].z==2 && px[2].z==2 && px[3].z< -1e20,"B depth writes");
    check(depth_test(px,9,4)==9 && near(px[0].rgb,{1,0,0}) && near(px[3].rgb,{}),"B preserve color");
    std::cout<<"PASS B\n";
    Pixel bg{};
    bg[1]={1,{1,0,0}};
    bg[2].rgb={0,.4,.8};
    check(near(resolve(bg),{.25,.1,.2}),"C include background in linear average");
    std::cout<<"PASS C\n";
    test_draw(msaa,false);
    std::cout<<"PASS D\n";
    render("02_msaa",msaa,resolve);
#ifdef WITH_BONUS
    test_draw(ssaa,true);
    std::cout<<"PASS bonus\n";
    render("03_ssaa",ssaa,resolve);
#endif
}
