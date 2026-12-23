#include "mipmap.h"
#include <filesystem>
#include <stdexcept>

namespace lesson12 {
Level board() {
    Level t(512,512);
    for(int y=0;y<t.h;++y) for(int x=0;x<t.w;++x) {
        bool light = ((x/16 + y/16)%2)==0;
        vec3 c = light ? vec3{.84,.75,.54} : vec3{.025,.062,.10};
        if(x%128<3) c={.98,.23,.045}; // 沿纵深的橙线
        t.at(x,y)=c;
    }
    return t;
}

vec3 bilinear(const Level& t,vec2 uv) {
    // 纹素中心位于 (i+0.5)/size，接缝两侧也需要插值。
    double x=(uv.x-std::floor(uv.x))*t.w-.5;
    double y=(uv.y-std::floor(uv.y))*t.h-.5;
    int i=int(std::floor(x)), j=int(std::floor(y));
    double a=x-i, b=y-j;
    auto read=[&](int u,int v){ return t.at((u+t.w)%t.w,(v+t.h)%t.h); };
    return (1-b)*((1-a)*read(i,j)+a*read(i+1,j))
             + b*((1-a)*read(i,j+1)+a*read(i+1,j+1));
}

void save(const Level& t,const char* name) {
    namespace fs=std::filesystem;
    fs::create_directories(LESSON12_DIR);
    TGAImage image(t.w,t.h,TGAImage::RGB);
    for(int y=0;y<t.h;++y) for(int x=0;x<t.w;++x) {
        TGAColor c{};
        for(int k=0;k<3;++k) {
            double v=t.at(x,y)[k];
            if(!std::isfinite(v)) throw std::runtime_error("Non-finite color");
            c[2-k]=std::uint8_t(std::round(255*std::pow(std::clamp(v,0.,1.),1./2.2)));
        }
        image.set(x,y,c);
    }
    // TGA 接口使用窄字符串，切换工作目录以兼容中文路径。
    auto old=fs::current_path();
    fs::current_path(LESSON12_DIR);
    bool ok=image.write_tga_file(name,false,false);
    fs::current_path(old);
    if(!ok) throw std::runtime_error("Cannot save TGA");
}

// 屏幕 y 向下。相机看向水平地面，地平线在 y=-28。
static vec2 ground(double x,double y) {
    return {(x-384)/(y+28), 480/(y+28)};
}

void render(const char* name,const Pyramid& p,Filter filter,int samples) {
    Level frame(768,480);
    for(int y=0;y<frame.h;++y) for(int x=0;x<frame.w;++x) {
        vec3 sum{};
        for(int j=0;j<samples;++j) for(int i=0;i<samples;++i) {
            double u=x+(i+.5)/samples, v=y+(j+.5)/samples;
            vec2 uv=ground(u,v);
            sum=sum+filter(p,{uv,ground(u+1,v)-uv,ground(u,v+1)-uv});
        }
        frame.at(x,y)=sum/double(samples*samples);
    }
    save(frame,name);
}
}
