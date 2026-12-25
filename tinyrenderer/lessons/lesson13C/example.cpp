#include "mesh.h"
using namespace lesson13C;
int main() {
    Mesh m=fan();
    for(int i=0;i<int(m.vertices.size());++i)
        std::cout<<"v"<<i<<" = "<<m.vertices[i]<<'\n';
    for(auto f:m.faces)
        std::cout<<"face "<<f[0]<<" "<<f[1]<<" "<<f[2]<<'\n';
    // 黄色为查询顶点，青色为与它直接相连的边。示例只查询一个点。
    show("01_index.tga",{m},1,{0,2,4});
}
