#include "mesh.h"
#include <stdexcept>
using namespace lesson13C;
void check(bool ok,const char* why) {
    if(!ok) throw std::runtime_error(why);
}
bool closeTo(vec3 a,vec3 b) {return norm(a-b)<1e-8;}
void valid(const Mesh& m,int v,int f) {
    check(m.vertices.size()==v && m.faces.size()==f,"D: V or F count");
    std::set<std::pair<int,int>> seen;
    for(auto tri:m.faces) for(int i=0;i<3;++i) {
        int a=tri[i],b=tri[(i+1)%3];
        check(a>=0 && a<v && a!=b && seen.emplace(a,b).second,"D: index / orientation / shared edge");
    }
}
int main() try {
    auto m=fan(),o=octahedron();
    Mesh extra=m;
    extra.vertices.push_back(m.vertices[0]);
    check(adjacency({}).empty(),"A: empty");
    check(adjacency(extra)==Rings{{1,3,4},{0,2,4},{1,3,4},{0,2,4},{0,1,2,3},{}},
          "A: sorted unique one-ring / isolated vertex");
    Mesh pair{{{0,0},{1,0},{0,1},{1,1}},{{0,1,2},{2,1,3}}};
    check(adjacency(pair)==Rings{{1,2},{0,2,3},{0,1,3},{1,2}},"A: two triangles");
    std::cout<<"A PASS\n";
    show("02_ring.tga",{m},4,adjacency(m)[4]);

    for(const Mesh* s:{&pair,&o}) {
        auto h=build(*s);
        check(h.size()==3*s->faces.size(),"B: need 3 half-edges per face");
        for(int i=0;i<int(h.size());++i) {
            int f=i/3,j=i%3,next=3*f+(j+1)%3;
            auto e=h[i];
            check(e.face==f && e.from==s->faces[f][j] && e.to==s->faces[f][(j+1)%3]
                  && e.next==next,"B: from / to / face / next");
            int twin=-1;
            for(int k=0;k<int(h.size());++k)
                if(h[k].from==e.to && h[k].to==e.from) twin=k;
            check(e.twin==twin,"B: reverse twin or -1");
        }
    }
    std::cout<<"B PASS\n";
    auto sm=smooth(extra,.5);
    check(sm.faces==extra.faces && sm.vertices.size()==6,"C: preserve topology");
    for(int i=0;i<6;++i)
        check(closeTo(sm.vertices[i],i==4?extra.vertices[i]*.5:extra.vertices[i]),"C: boundary / isolated / center");
    auto closed=smooth(o,.25);
    for(int i=0;i<6;++i)
        check(closeTo(closed.vertices.at(i),.75*o.vertices[i]),"C: synchronous update / z");
    std::cout<<"C PASS\n";
    show("03_smooth.tga",{m,smooth(m,.5),smooth(m,1)},4);
    auto split=loop(pair);
    valid(split,9,8);
    check(closeTo(split.vertices[0],{.125,.125,0}),"D: old boundary vertex");
    auto one=loop(o);
    valid(one,18,32);
    for(int i=0;i<6;++i) check(closeTo(one.vertices[i],.625*o.vertices[i]),"D: old interior vertex");
    auto has=[](const Mesh& s,vec3 p) {
        return std::any_of(s.vertices.begin(),s.vertices.end(),[&](vec3 q){return closeTo(p,q);});
    };
    check(has(split,{.5,0,0}) && has(one,{.375,.375,0}),"D: new edge weights");
    auto fanSplit=loop(m);
    valid(fanSplit,13,16);
    check(has(fanSplit,.375*(m.vertices[0]+m.vertices[4])+.125*(m.vertices[1]+m.vertices[3])),
          "D: opposite vertices");
    auto two=loop(one);
    valid(two,66,128);
    std::cout<<"D PASS\n";
    show("04_loop.tga",{o,one,two},-1,{},true);
#ifdef WITH_QEM
    check(std::abs(cost(pair,1,2,{.5,.5,2})-16)<1e-8,"E: shared faces counted twice");
    check(std::abs(cost(o,0,1,{.5,.5,0})-4./3)<1e-8,"E: unit normals");
    check(std::abs(cost(o,0,1,{0,0,0})-8./3)<1e-8,"E: plane offsets");
    simplifyDemo(cost);
    std::cout<<"E PASS\n";
#endif
    return 0;
} catch(const std::exception& e) {
    std::cerr<<"FAIL "<<e.what()<<'\n';
    return 1;
}
