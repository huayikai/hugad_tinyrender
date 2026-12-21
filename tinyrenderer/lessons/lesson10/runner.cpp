#include "ao.h"
using namespace lesson10;
int main() try {
    expect(elevation(2,2),pi/4,"A: uphill");
    expect(elevation(-1,std::sqrt(3.0)),-pi/6,"A: downhill");
    expect(elevation(0,3),0,"A: level");
    std::cout<<"A PASS\n";
    DepthBuffer z(6,3);
    z.test_and_set(1,1,10);
    z.test_and_set(0,1,9);
    z.test_and_set(3,1,12);
    z.test_and_set(4,1,12.5);
    z.test_and_set(5,1,50);
    z.test_and_set(2,2,10+std::sqrt(2.0));
    expect(horizon(z,1,1,{1,0},3),pi/4,"B: skip holes, maximize angle within radius");
    expect(horizon(z,1,1,{-1,0},4),-pi/4,"B: negative horizon");
    expect(horizon(z,1,1,{1,1},1),-pi/2,"B: circular radius");
    expect(horizon(z,1,1,{1,1},2),pi/4,"B: diagonal distance");
    expect(horizon(z,0,1,{-1,0},5),-pi/2,"B: border");
    std::cout<<"B PASS\n";
    DepthBuffer plane(5,5), bowl(5,5), saddle(5,5);
    for(int y=-2;y<=2;++y) for(int x=-2;x<=2;++x) {
        plane.test_and_set(x+2,y+2,2*x-y);
        bowl.test_and_set(x+2,y+2,std::hypot(x,y));
        saddle.test_and_set(x+2,y+2,std::abs(x)-std::abs(y));
    }
    expect(accessibility(plane,2,2,2),1,"C: inclined plane");
    expect(accessibility(bowl,2,2,2),.5,"C: conical pit");
    expect(accessibility(saddle,2,2,2),.875,"C: clamp per axis");
    expect(accessibility(bowl,2,2,0),1,"C: zero radius");
    expect(accessibility(z,2,1,3),1,"C: background");
    std::cout<<"C PASS\n";
    expect(lighting(1,0),.6,"D: preserve direct light");
    expect(lighting(0,.5),.2,"D: ambient only");
    expect(lighting(.5,.75),.6,"D: combine");
    std::cout<<"D PASS\n";
    for(int r : {5,24}) render(r,accessibility,lighting);
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }
