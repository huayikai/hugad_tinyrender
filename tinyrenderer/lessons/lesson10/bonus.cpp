#include "ao.h"
using namespace lesson10;
int main() try {
    DepthBuffer z(4,2);
    z.test_and_set(0,0,5);
    z.test_and_set(1,0,7);
    z.test_and_set(0,1,2);
    z.test_and_set(1,1,4);
    z.test_and_set(2,0,5);
    std::vector<double> a{.2,.4,1,1,0,.9,0,0};
    expect(smooth(z,a,0,0,2),.5,"Filter: border, inclusive cutoff, diagonal");
    expect(smooth(z,a,0,0,0),.2,"Filter: center");
    expect(smooth(z,a,2,1,4),1,"Filter: background");
    expect(smooth(z,a,2,0,2),(.4+.9+1)/3,"Filter: skip empty pixels");
    expect(accessibility(z,0,0,2),1,"Complete C first");
    expect(lighting(1,1),1,"Complete D first");
    std::cout<<"Filter PASS\n";
    render(24,accessibility,lighting,smooth);
} catch(const std::exception& e) { std::cerr<<e.what()<<'\n'; return 1; }

