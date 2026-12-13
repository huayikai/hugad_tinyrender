#include "clip.h"
using namespace lesson06;
bool same(const Vertex& a,const Vertex& b) {
    return norm(a.p-b.p)<1e-8 && norm(a.uv-b.uv)<1e-8;
}
bool cycle(const Polygon& p,const Polygon& q) {
    if(p.size()!=q.size()) return false;
    for(size_t i=0;i<p.size();++i) {
        bool ok=true;
        for(size_t j=0;j<p.size();++j) ok &= same(p[(i+j)%p.size()],q[j]);
        if(ok) return true;
    }
    return false;
}
int main() {
    using enum Plane;
    double expected[]{3,5,6,2,1,7};
    int i=0;
    for(auto f:{Left,Right,Bottom,Top,Near,Far})
        if(!(std::abs(margin({-1,2,-3,4},f)-expected[i++])<1e-9))
            return std::cerr<<"A: check plane signs and w\n",1;
    std::cout<<"A PASS\n";
    Vertex a=scene[0],b=scene[1],c=scene[2];
    Vertex l{{-.32,.44,-1.2,1.2},{.4,.8}},r{{.32,.44,-1.2,1.2},{.6,.8}};
    if(!same(crossing(c,a,-.5,2),l)||!same(crossing(b,c,2,-.5),r)
        ||!same(crossing(l,c,0,-.5),l))
        return std::cerr<<"B: check t, w and UV\n",1;
    std::cout<<"B PASS\n";
    if(!cycle(clip_plane(scene,Near),{a,b,r,l}) ||
       !cycle(clip_plane({c,b,a},Near),{l,r,b,a}) ||
       !cycle(clip_plane({l,b,c},Near),{l,b,r}) ||
       !cycle(clip_plane(scene,Right),scene) ||
       !clip_plane({},Near).empty() || !clip_plane({l,r,c},Near).empty())
        return std::cerr<<"C: check closing edge, winding and boundary duplicates\n",1;
    std::cout<<"C PASS\n";
    Polygon big{{{-4,-3,0,1},{}},{{4,-3,0,1},{}},{{0,5,0,1},{}}};
    Polygon box{{{-1,-1,0,1},{}},{{1,-1,0,1},{}},{{1,1,0,1},{}},{{-1,1,0,1},{}}};
    auto q=clip_all(scene);
    if(!cycle(q,{a,b,r,l})||!cycle(clip_all(big),box)||!clip_all({}).empty())
        return std::cerr<<"D: check successive planes and enclosing triangle\n",1;
    for(auto& v:big) v.p.z=2;
    if(!clip_all(big).empty()) return std::cerr<<"D: far rejection\n",1;
    if(draw(q,"result.tga")!=2) return 1;
    std::cout<<"D PASS\n";
}
