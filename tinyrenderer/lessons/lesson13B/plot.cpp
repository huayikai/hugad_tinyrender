#include "plot.h"
#include <filesystem>
#include <stdexcept>
#include <algorithm>
namespace lesson13B {
Canvas::Canvas(int w,int h):img(w,h,TGAImage::RGB,Ink{43,27,16}) {
    for(int x=0;x<w;x+=40) line({double(x),0},{double(x),double(h)},Ink{60,41,27},0);
    for(int y=0;y<h;y+=40) line({0,double(y)},{double(w),double(y)},Ink{60,41,27},0);
}
void Canvas::dot(vec3 p,Ink ink,int r) {
    for(int i=-r;i<=r;i++) for(int j=-r;j<=r;j++)
        if(i*i+j*j<=r*r) img.set(int(std::round(p.x))+i,int(std::round(p.y))+j,ink);
}
void Canvas::line(vec3 a,vec3 b,Ink ink,int r) {
    int n=std::max(1,int(std::ceil(norm(b-a))));
    for(int i=0;i<=n;i++) dot(a+(b-a)*(double(i)/n),ink,r);
}
void Canvas::polygon(const Points& p) {
    for(size_t i=1;i<p.size();++i) line(p[i-1],p[i],gray);
    for(auto q:p) dot(q,white,5);
}
void Canvas::save(const char* name) {
    namespace fs=std::filesystem;
    auto old=fs::current_path(),dir=fs::path(PLOT_DIR);
    fs::create_directories(dir);
    fs::current_path(dir);
    bool ok=img.write_tga_file(name,true,false);
    fs::current_path(old);
    if(!ok) throw std::runtime_error("TGA write failed");
    std::cout<<"output/"<<name<<'\n';
}
}
