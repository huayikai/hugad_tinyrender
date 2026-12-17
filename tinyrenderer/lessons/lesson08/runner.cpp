#include "mapping.h"
using namespace lesson08;
static void check(bool ok, const char* why) {
    if (!ok) throw std::runtime_error(why);
}
static bool close3(vec3 a, vec3 b) { return norm(a-b)<1e-8; }

int main() try {
    vec3 x{1,0,0}, y{0,1,0}, z{0,0,1};
    check(close3(decode(rgb(255,0,128)),normalized(vec3{255,-255,1})) &&
          close3(decode(rgb(128,128,255)),normalized(vec3{1,1,255})),
          "A: RGB order, signed range or normalization");
    std::cout<<"A PASS\n";

    Positions p{{{1,2,3},{3,3,4},{1,4,4}}};
    TriangleUV uv{{{.25,.25},{.75,.5},{.25,.75}}};
    auto d=derivatives(p,uv);
    check(d.valid && close3(d.du,{4,0,1}) && close3(d.dv,{0,4,2}),
          "B: solve both equations and keep derivative lengths");
    std::swap(uv[1],uv[2]);
    auto mirrored=derivatives(p,uv);
    check(mirrored.valid && close3(mirrored.du,{-2,3,1}) &&
          close3(mirrored.dv,{4,2,2}), "B: negative determinant");
    check(!derivatives(p,TriangleUV{{{0,0},{.5,.5},{1,1}}}).valid &&
          !derivatives(p,TriangleUV{{{0,0},{1,0},{0,1e-12}}}).valid,
          "B: degenerate UV");
    std::cout<<"B PASS\n";

    Basis b{{1,3,0},{0,1,2},true};
    check(close3(to_world(b,x*2,{2,3,4}),normalized(vec3{4,2,3})),
          "C: orthogonalize T and combine T, B, N as columns");
    b.dv=b.dv*(-1);
    check(close3(to_world(b,x,y),z*(-1)), "C: mirrored bitangent");
    check(close3(to_world({},x*2,y),x) && close3(to_world(b,{},x),{}) &&
          close3(to_world({x,y,true},x,z),x) && close3(to_world(b,x,{}),x) &&
          close3(to_world({x,x,true},z,x),z), "C: fallback normal");
    std::cout<<"C PASS\n";

    TGAImage tex(3,2,TGAImage::RGB), map(5,3,TGAImage::RGB);
    tex.set(1,1,rgb(200,120,80));
    map.set(2,2,rgb(255,0,255));
    for (vec3 L : {y,y*(-1)}) {
        auto result=shade(tex,map,{.5,1},b,x,L);
        auto expected=lesson04::modulate(rgb(200,120,80),L.y>0?.1+.9/std::sqrt(3.):.1);
        for (int i=0;i<3;++i) check(result[i]==expected[i],"D: sampling, world light or ambient");
    }
    std::cout<<"D PASS\n";
    render("03_mapped.tga",derivatives,shade);
    return 0;
} catch (const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}
