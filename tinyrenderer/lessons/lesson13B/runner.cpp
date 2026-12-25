#include "plot.h"
#include <stdexcept>
using namespace lesson13B;
void check(const char* name,vec3 got,vec3 expected) {
    if(norm(got-expected)<1e-7) return;
    std::cerr<<name<<" expected "<<expected<<" got "<<got<<'\n';
    throw std::runtime_error("Review the current step");
}
void stroke(Canvas& c,const Points& p,Ink ink) {
    vec3 a=curve(p,0);
    for(int i=1;i<=160;++i) {
        vec3 b=curve(p,i/160.);
        c.line(a,b,ink,2); a=b;
    }
}
int main() try {
    check("A empty",curve({},.1),{});
    check("A single",curve({{1,2,3}},.6),{1,2,3});
    check("A segment",curve({{1,2,3},{5,6,-1}},.25),{2,3,2});
    check("A start",curve(controls,0),controls.front());
    check("A end",curve(controls,1),controls.back());
    check("A midpoint",curve(controls,.5),{400,335,0});
    check("A degree 4",curve({{},{},{},{},{16,32,48}},.25),{.0625,.125,.1875});
    std::cout<<"A PASS\n";
    Canvas c;
    c.polygon(controls); stroke(c,controls,mint);
    for(int i=0;i<=10;++i) c.dot(curve(controls,i/10.),gold,5);
    c.save("02_curve.tga");
    check("B empty",derivative({},0),{});
    check("B constant",derivative({{3,1,2}},.3),{});
    check("B line",derivative({{1,0,3},{3,1,-1}},.7),{2,1,-4});
    check("B endpoint",derivative(controls,1),{360,-1020,0});
    check("B quadratic",derivative({{},{2,0,1},{2,4,4}},.25),{3,2,3});
    check("B stationary",derivative({{},{1,2,3},{}},.5),{});
    std::cout<<"B PASS\n";
    for(int i=1;i<10;i+=2) {
        double t=i/10.;
        vec3 p=curve(controls,t),v=derivative(controls,t);
        c.line(p-.04*v,p+.04*v,coral); c.dot(p,white);
    }
    c.save("03_tangents.tga");
    check("C 3D",joinHandle({1,-3,4},{2,1,3}),{3,5,2});
    Points left{{50,100},{140,425},{310,345},{400,230}};
    Points right{left.back(),joinHandle(left[2],left[3]),{650,35},{750,340}};
    check("C derivative",derivative(right,0),derivative(left,1));
    std::cout<<"C PASS\n";
    Canvas joined;
    joined.polygon(left); joined.polygon(right);
    stroke(joined,left,mint); stroke(joined,right,gold);
    joined.dot(left.back(),coral,6); joined.save("04_join.tga");
#ifdef WITH_PATCH
    Patch grid{};
    for(int j=0;j<4;++j) for(int i=0;i<4;++i)
        grid[j][i]={double(i),double(j),double(i*j)};
    check("D corner",surface(grid,1,0),grid[0][3]);
    check("D mixed",surface(grid,.25,.75),{.75,2.25,1.6875});
    grid={}; grid[1][2]={64,0,0};
    check("D interior",surface(grid,.5,.5),{9,0,0});
    for(int j=0;j<4;++j) for(int i=0;i<4;++i)
        grid[j][i]={double(i),double(j),1.6*std::sin(i*1.6+j*1.2)};
    Canvas patch;
    auto project=[&](double u,double v) {
        vec3 p=surface(grid,u,v);
        return vec3{400+108*(p.x-p.y),220+35*(p.x+p.y-3)+58*p.z};
    };
    for(int i=0;i<=20;++i) for(int j=1;j<=80;++j) {
        double t=i/20.,a=(j-1)/80.,b=j/80.;
        patch.line(project(a,t),project(b,t),mint);
        patch.line(project(t,a),project(t,b),gold);
    }
    patch.save("05_patch.tga");
    std::cout<<"D PASS\n";
#endif
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
