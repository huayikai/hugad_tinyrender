#include "clip.h"
namespace lesson06 {
int draw(const Polygon& poly, const std::string& name) {
    using namespace lesson05;
    TGAImage image(601,601,TGAImage::RGB), tex(128,128,TGAImage::RGB);
    DepthBuffer depth(601,601);
    for(int x=0;x<128;++x) for(int y=0;y<128;++y)
        tex.set(x,y,((x/16+y/16)%2)?rgb(239,194,100):rgb(37,123,146));
    int count=0;
    for(size_t i=1;i+1<poly.size();++i) {
        Vertex v[]{poly[0],poly[i],poly[i+1]};
        ProjectedTriangle tri{};
        TriangleUV uv{};
        bool ok=true;
        for(int j=0;j<3;++j) {
            uv[j]=v[j].uv;
            if(!project_vertex(v[j].p,601,601,tri[j])) ok=false;
        }
        if(!ok) continue;
        fill_projected_triangle(image,depth,tri,uv,tex);
        ++count;
    }
    std::filesystem::create_directories(LESSON06_DIR);
    const lesson03::WorkingDirectory wd(LESSON06_DIR);
    if(!image.write_tga_file(name,true,false)) throw std::runtime_error(name);
    std::cout<<name<<" triangles="<<count<<'\n';
    return count;
}
}
