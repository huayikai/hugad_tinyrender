#include "shadow.h"
using namespace lesson09;
int main() try {
    DepthBuffer map(4,3);
    map.test_and_set(0,0,.75);
    map.test_and_set(1,1,.125);
    map.test_and_set(2,2,.5);
    check(std::abs(pcf(map,{1,1,0},.125)-7./9)<1e-9,"PCF: center, bias and empty pixels");
    check(std::abs(pcf(map,{0,0,0},.125)-.75)<1e-9,"PCF: corner");
    check(std::abs(pcf(map,{1,0,.25},0)-5./6)<1e-9,"PCF: edge and receiver depth");
    check(pcf(DepthBuffer(1,1),{0,0,0},0)==1,"PCF: single texel");
    std::cout<<"PCF PASS\n";
    render("05_pcf.tga",world_point,intensity,pcf);
} catch (const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
