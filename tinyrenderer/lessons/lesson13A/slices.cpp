#include "shapes.h"
#include "tgaimage.h"
#include <filesystem>
#include <stdexcept>
using namespace lesson13A;
namespace {
void check(const char* name,double value,double expected) {
    if(std::abs(value-expected)<1e-8) return;
    std::cerr<<name<<" expected "<<expected<<", got "<<value<<'\n';
    throw std::runtime_error(name[0]=='D' ? "Check handwritten.cpp" : "Check shapes.cpp");
}
void draw(const char* file,const std::vector<Field>& fields) {
    constexpr int size=320;
    TGAImage image(size*int(fields.size()),size,TGAImage::RGB);
    const vec3 light=normalized(vec3{-.6,1,0});
    for(int i=0;i<int(fields.size());++i)
        for(int y=0;y<size;++y) for(int x=0;x<size;++x) {
            vec3 p{(x+.5-160)/100,(y+.5-160)/100,0};
            const auto& f=fields[i];
            double d=f(p);
            double level=.55+.35*std::cos(10*std::acos(-1.)*d);
            vec3 color=level*(d<0?vec3{.13,.75,.78}:vec3{.15,.23,.39});
            if(std::abs(d)<.014) {
                double diffuse=std::max(0.,normal(f,p,1e-4)*light);
                color=vec3{1,.57,.2}+diffuse*vec3{0,.43,.8};
            }
            TGAColor c{};
            for(int k=0;k<3;++k) c[2-k]=std::lround(255*color[k]);
            image.set(i*size+x,y,c);
        }
    namespace fs=std::filesystem;
    auto old=fs::current_path(), dir=fs::path(SLICES_DIR);
    fs::create_directories(dir);
    fs::current_path(dir);
    bool ok=image.write_tga_file(file,true,false);
    fs::current_path(old);
    if(!ok) throw std::runtime_error("TGA write failed");
    std::cout<<"output/"<<file<<'\n';
}
}
int main() try {
    vec3 c{1,-2,3};
    check("B1 center",sphere(c,c,2),-2);
    check("B1 surface",sphere({1,-2,1},c,2),0);
    check("B1 outside",sphere({4,2,3},c,2),3);
    Field a=[](vec3 p){return sphere(p,{-.32,.08,0},.91);};
    std::cout<<"B1 PASS\n";
    draw("01_sphere.tga",{a});
    auto testBox=[&](vec3 q){return box(c+q,c,{1,2,3});};
    check("B2 center",testBox({}),-1);
    check("B2 inside",testBox({.1,-1.8,1}),-.2);
    check("B2 surface",testBox({-1,2,3}),0);
    check("B2 face",testBox({0,0,-5}),2);
    check("B2 edge",testBox({-4,6,0}),5);
    check("B2 corner",testBox({3,-5,9}),7);
    Field b=[](vec3 p){return box(p,{.4,-.12,0},{.72,.64,.85});};
    std::cout<<"B2 PASS\n";
    draw("02_box.tga",{b});
    check("C union",unite(-2,3),-2);
    check("C union overlap",unite(-1,-3),-3);
    check("C intersection",intersect(2,-3),2);
    check("C intersection overlap",intersect(-4,-2),-2);
    check("C cut",subtract(-2,-1),1);
    check("C keep",subtract(-3,2),-2);
    check("C outside",subtract(4,2),4);
    std::cout<<"C PASS\n";
    draw("03_csg.tga",{[&](vec3 p){return unite(a(p),b(p));},
        [&](vec3 p){return intersect(a(p),b(p));},
        [&](vec3 p){return subtract(a(p),b(p));}});
#ifdef WITH_SMOOTH
    auto pairField=[](double k)->Field {
        return [k](vec3 p) {
            double left=sphere(p,{-.58,0,0},.72);
            double right=sphere(p,{.58,0,0},.72);
            return smoothMin(left,right,k);
        };
    };
    draw("04_smooth.tga",{pairField(0),pairField(.25),pairField(.65)});
    check("D zero",smoothMin(0,0,0),0);
    check("D negative",smoothMin(.2,-.1,-1),-.1);
    check("D far",smoothMin(-1,1,.5),-1);
    check("D boundary",smoothMin(.25,-.25,.5),-.25);
    check("D equal",smoothMin(.1,.1,.4),0);
    check("D blend",smoothMin(-.2,0,.4),-.225);
    check("D symmetry",smoothMin(0,-.2,.4),-.225);
    std::cout<<"D PASS\n";
#endif
    return 0;
} catch(const std::exception& e) {
    std::cerr<<e.what()<<'\n';
    return 1;
}


