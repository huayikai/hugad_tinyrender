#include "msaa.h"
#include "tgaimage.h"
#include <filesystem>
#include <stdexcept>
#include <vector>

namespace lesson13 {
bool inside(Triangle t,vec2 p) {
    auto edge=[&](vec2 a,vec2 b){
        return (b.x-a.x)*(p.y-a.y)-(b.y-a.y)*(p.x-a.x);
    };
    double a=edge(t.a,t.b),b=edge(t.b,t.c),c=edge(t.c,t.a);
    return (a>=0 && b>=0 && c>=0) || (a<=0 && b<=0 && c<=0);
}

struct Face { Triangle t; double z; vec3 color; bool stripes=false; };
static std::vector<Face> harbor() {
    std::vector<Face> faces;
    auto boat=[&](vec2 base,double scale,double z){
        auto add=[&](vec2 a,vec2 b,vec2 c,double layer,vec3 rgb,bool pattern=false){
            faces.push_back({{base+a*scale,base+b*scale,base+c*scale},z+layer,rgb,pattern});
        };
        vec3 ink{.009,.026,.062},cream{1,.84,.53},red{.97,.095,.027};
        add({-102,0},{86,0},{-55,-23},4,ink);
        add({86,0},{46,-17},{-55,-23},4,ink);
        add({-4,2},{-1,2},{-1,164},3,ink);
        add({-1,164},{-34,156},{-1,151},3,red);
        add({-8,148},{-94,8},{-8,8},2,cream);
        add({3,132},{3,8},{78,8},2,red,true);
        add({-99,1},{-97,1},{-4,159},1,ink);
        add({-70,-28},{78,-26},{-42,-32},1,cream);
        add({-37,-42},{51,-37},{-16,-38},1,red);
    };
    boat({296,87},1.31,10);
    boat({115,112},.55,1);
    return faces;
}

void render(const char* name,Draw draw,vec3(*finish)(const Pixel&)) {
    constexpr int W=512,H=336;
    TGAImage image(W,H,TGAImage::RGB);
    auto faces=harbor();
    long long calls=0;
    for(int y=0;y<H;++y) for(int x=0;x<W;++x) {
        vec2 o{double(x),double(y)};
        double h=(y-120.)/216;
        vec3 bg=(1-h)*vec3{1,.43,.16}+h*vec3{.19,.38,.62};
        if(norm(o-vec2{159,205})<49) bg={1,.91,.55};
        if(y<120) {
            double k=y/120.;
            bg=(1-k)*vec3{.006,.046,.103}+k*vec3{.033,.29,.38};
            if(y%7==2 && std::abs(x-159+12*std::sin(y))<9+31*k) bg={1,.55,.19};
        }
        Pixel px{};
        for(auto& s:px) s.rgb=bg;
        for(const auto& f:faces) {
            draw(px,f.t,o,f.z,[&](vec2 p){
                ++calls;
                if(f.stripes && std::sin(2.9*(p.x+.63*p.y))>0) return vec3{1,.67,.35};
                return f.color;
            });
        }
        vec3 color=finish(px);
        TGAColor out{};
        for(int i=0;i<3;++i)
            out[2-i]=std::lround(255*std::pow(std::clamp(color[i],0.,1.),1/2.2));
        image.set(x,y,out);
    }
    namespace fs=std::filesystem;
    auto dir=fs::path(LESSON13_DIR);
    fs::create_directories(dir);
    auto path=dir/(std::string(name)+".tga");
    auto old=fs::current_path();
    fs::current_path(dir);
    bool ok=image.write_tga_file(path.filename().string(),true,false);
    fs::current_path(old);
    if(!ok)
        throw std::runtime_error("Cannot write TGA");
    std::cout<<name<<"  shader calls = "<<calls<<'\n';
}
}

