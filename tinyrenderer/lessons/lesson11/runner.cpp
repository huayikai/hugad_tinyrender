#include "pipeline.h"
using namespace lesson11;
using lesson09::check;
using lesson10::expect;
using lesson02::rgb;
void same(TGAColor a,TGAColor b,const char* label){
    for(int i=0;i<3;++i) expect(a[i],b[i],label);
}
int main() try {
    auto I=lesson05::identity();
    DepthBuffer map(3,3);
    map.test_and_set(1,1,.4);
    map.test_and_set(0,0,.003);
    expect(visibility(map,I,{0,0,0}),8./9,"A: PCF / bias");
    expect(visibility(map,I,{1.1,0,0}),1,"A: outside");
    expect(visibility(map,I,{-1,-1,0}),.75,"A: corner");
    std::cout<<"A PASS\n";
    DepthBuffer z(7,4);
    for(int y=0;y<4;++y) for(int x=1;x<7;++x)
        z.test_and_set(x,y,x==3&&y==1 ? -8 : (x+y)%3);
    for(int r:{1,4}){
        auto a=make_access(z,r,2);
        check(a.size()==28,"B: dimensions");
        std::vector<double> raw;
        for(int y=0;y<4;++y) for(int x=0;x<7;++x)
            raw.push_back(lesson10::accessibility(z,x,y,r));
        for(int y=0;y<4;++y) for(int x=0;x<7;++x)
            expect(a[y*7+x],lesson10::smooth(z,raw,x,y,2),"B: indexing / filter");
    }
    std::cout<<"B PASS\n";
    auto c=rgb(200,100,40);
    same(compose(c,1,1,0,.6),rgb(30,15,6),"C: shadow");
    same(compose(c,1,0,1,0),rgb(150,75,30),"C: no ambient");
    same(compose(c,0,1,.5,0),rgb(38,38,38),"C: white highlight");
    same(compose(c,1,1,1,1),rgb(255,177,117),"C: clamp and round");
    std::cout<<"C PASS\n";
    Frame f(5,3,1,{0,0,1});
    Outputs out(5,3);
    for(int x:{1,2,3}){
        f.z.test_and_set(x,1,0);
        f.pixels[5+x]={{0,0,0},{0,0,1},c,x==2};
    }
    resolve(f,map,I,{0,0,1},out);
    same(out.final.get(0,0),rgb(0,0,0),"D: background");
    same(out.shadow.get(2,1),lesson03::grayscale(8./9),"D: shadow");
    same(out.ao.get(2,1),rgb(255,255,255),"D: access");
    for(int x:{1,2,3}) same(out.final.get(x,1),compose(c,1,x==2,8./9,1),"D: material");
    std::cout<<"D PASS\n";
#ifdef WITH_BONUS
    same(encode({2,0,6},.5),rgb(186,0,224),"Bonus: RGB / exposure");
    same(encode({1,1,1},0),rgb(0,0,0),"Bonus: zero");
    std::cout<<"Bonus PASS\n";
#endif
    render(resolve);
    return 0;
} catch(const std::exception& e){ std::cerr<<e.what()<<'\n'; return 1; }
