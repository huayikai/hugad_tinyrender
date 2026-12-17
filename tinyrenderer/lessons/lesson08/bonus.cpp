#include "mapping.h"
using namespace lesson08;
int main() {
    vec3 n=normalized(vec3{-3,4,5});
    for (double s : {0.,.5,1.,2.}) {
        if (!(norm(strength(n,s)-normalized(vec3{-3*s,4*s,5}))<1e-8)) {
            std::cerr<<"Check tilt, direction and unit length at scale "<<s<<'\n';
            return 1;
        }
    }
    std::cout<<"Strength PASS\n";
    render("04_zero.tga",derivatives,shade,strength,0);
    render("05_double.tga",derivatives,shade,strength,2);
}
