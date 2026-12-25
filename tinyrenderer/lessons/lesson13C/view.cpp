#include "mesh.h"
#include "../lesson13B/plot.h"
#include <limits>
#include <stdexcept>
namespace lesson13C {
using namespace lesson13B;
Mesh fan() {
    return {{{-1,-1},{1,-1},{1,1},{-1,1},{.43,.34}},
            {{0,1,4},{1,2,4},{2,3,4},{3,0,4}}};
}
Mesh octahedron() {
    return {{{1,0,0},{0,1,0},{-1,0,0},{0,-1,0},{0,0,1},{0,0,-1}},
            {{0,1,4},{1,2,4},{2,3,4},{3,0,4},{1,0,5},{2,1,5},{3,2,5},{0,3,5}}};
}
void show(const char* file,const std::vector<Mesh>& panels,int focus,
          const std::vector<int>& neighbors,bool spatial) {
    Canvas c(360*int(panels.size()),360);
    for(int k=0;k<int(panels.size());++k) {
        auto& m=panels[k];
        auto pos=[&](int i) {
            vec3 p=m.vertices.at(i);
            if(spatial) p={.8*p.x-.6*p.y,.36*p.x+.48*p.y+.8*p.z,0};
            return vec3{180.+360*k,180,0}+138*p;
        };
        for(auto f:m.faces)
            for(int j=0;j<3;++j)
                c.line(pos(f[j]),pos(f[(j+1)%3]),gray);
        for(int i:neighbors) c.line(pos(focus),pos(i),mint,2);
        for(int i=0;i<int(m.vertices.size());++i) {
            bool near=std::find(neighbors.begin(),neighbors.end(),i)!=neighbors.end();
            c.dot(pos(i),i==focus?gold:(near?mint:white),i==focus?8:(m.vertices.size()>30?2:5));
        }
    }
    c.save(file);
}
void simplifyDemo(double (*evaluate)(const Mesh&,int,int,vec3)) {
    // 仅对这个八面体作一次合法边折叠，不作为通用拓扑编辑器。
    Mesh m=octahedron();
    m.vertices[4].z=1.35;
    int a=-1,b=-1;
    vec3 best{};
    double score=std::numeric_limits<double>::infinity();
    for(auto f:m.faces) for(int j=0;j<3;++j) {
        int i=f[j],l=f[(j+1)%3];
        if(i>l) continue;
        auto p=m.vertices[i],q=m.vertices[l];
        for(vec3 x:{p,q,(p+q)*.5}) {
            double e=evaluate(m,i,l,x);
            if(e<score) {score=e; a=i; b=l; best=x;}
        }
    }
    if(a<0) throw std::runtime_error("No finite candidate");
    Mesh reduced{m.vertices,{}};
    reduced.vertices[a]=best;
    reduced.vertices.erase(reduced.vertices.begin()+b);
    for(auto f:m.faces) {
        for(auto& i:f) {if(i==b) i=a; if(i>b) --i;}
        if(f[0]!=f[1]&&f[1]!=f[2]&&f[0]!=f[2]) reduced.faces.push_back(f);
    }
    std::cout<<"Collapse "<<a<<"-"<<b<<", cost = "<<score<<'\n';
    show("05_collapse.tga",{m,reduced},-1,{},true);
}
}
