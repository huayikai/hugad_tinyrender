#include "ray.h"
#include "tgaimage.h"
#include <filesystem>
#include <stdexcept>
namespace rt {
namespace {
const Scene balls{
    {{-.95,-.10,-4.5},.90,{.92,.16,.06}},
    {{.98,-.25,-5.6},.75,{.045,.46,.54}},
    {{.28,-.60,-3.4},.40,{1,.56,.065}},
    {{-.08,-.47,-6.8},.53,{.46,.26,.78}}
};
const vec3 light{-3,5,-2};
vec3 color(Ray r, Pipeline pipe) {
    // 地面 y=-1 单独求交。反射最多一次。
    double floorT = r.d.y < -1e-9 ? (-1-r.o.y)/r.d.y : inf;
    if(floorT<=0) floorT=inf;
    Result hit=pipe.trace(r,balls,0,floorT);
    if(!hit && !std::isfinite(floorT)) {
        double a=.5*(1+r.d.y);
        return (1-a)*vec3{.75,.87,1}+a*vec3{.07,.19,.41};
    }
    vec3 p,n,base;
    if(hit) {
        p=hit->p;
        n=hit->n;
        base=balls.at(hit->id).color;
    } else {
        p=r.at(floorT);
        n={0,1,0};
        double tile=std::floor(p.x)+std::floor(p.z);
        base=std::fmod(tile,2)==0 ? vec3{.68,.72,.74} : vec3{.15,.21,.29};
    }
    double diffuse=std::max(0.,n*normalized(light-p));
    if(diffuse>0 && pipe.shadow && pipe.shadow(p,n,light,balls)) diffuse=0;
    vec3 rgb=(.14+.86*diffuse)*base;
    if(hit && hit->id==0 && pipe.mirror) {
        Ray next=pipe.mirror(r,*hit);
        // pipe 按值传递，只关掉这一条反射路径的下一次反射。
        pipe.mirror=nullptr;
        rgb=.22*rgb+.78*color(next,pipe);
    }
    return rgb;
}
}
void render(const char* name,Pipeline pipe) {
    constexpr int w=800,h=480;
    TGAImage image(w,h,TGAImage::RGB);
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        vec3 rgb=color(pipe.primary(x,y,w,h,std::acos(-1.)/3),pipe);
        TGAColor pixel{};
        for(int k=0;k<3;++k)
            pixel[2-k]=std::lround(255*std::pow(std::clamp(rgb[k],0.,1.),1/2.2));
        image.set(x,y,pixel);
    }
    namespace fs=std::filesystem;
    auto dir=fs::path(LESSON14_DIR);
    fs::create_directories(dir);
    auto old=fs::current_path();
    fs::current_path(dir);
    bool ok=image.write_tga_file(name,true,false);
    fs::current_path(old);
    if(!ok) throw std::runtime_error("TGA write failed");
    std::cout<<"output/"<<name<<std::endl;
}
}
