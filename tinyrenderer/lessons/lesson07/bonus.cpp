#include "lighting.h"
int main() {
    using namespace lesson07;
    vec3 n{0,0,1};
    auto check=[](double a,double b){return std::abs(a-b)<1e-8;};
    if (!check(specular(n*3,n,n*2,32),1)
        || !check(specular(n,{3,0,3},n,4),std::pow(std::cos(lesson05::radians(22.5)),4))
        || !check(specular(n,{1,0,-.1},n,8),0)
        || !check(specular(n,n,{1,0,-.1},8),0)
        || !check(specular(n,n,n*(-1),16),0)
        || !check(specular(n,{},n,8),0)) {
        std::cerr<<"Check half-vector, exponent and facing tests.\n";
        return 1;
    }
    TGAImage image(900,300,TGAImage::RGB);
    int powers[]{4,32,128};
    for (int x=0;x<300;++x) for (int y=0;y<300;++y) {
        double u=(x-150)/140., v=(y-150)/140., r=u*u+v*v;
        if (r>1) continue;
        for (int i=0;i<3;++i)
            image.set(x+300*i,y,lesson03::grayscale(.12+.88*specular(
                {u,v,std::sqrt(1-r)},{-1,1,2},n,powers[i])));
    }
    save(image,"specular.tga");
    std::cout<<"PASS: exponents 4, 32, 128\n";
    return 0;
}
