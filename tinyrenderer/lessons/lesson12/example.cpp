#include "mipmap.h"
#include <iostream>
using namespace lesson12;

int main() {
    Pyramid p{board()};
    auto base = [](const Pyramid& p,Footprint f){ return bilinear(p[0],f.uv); };
    render("01_bilinear.tga",p,base);
    render("02_supersample.tga",p,base,8);
    std::cout << "Saved 01 and 02 in lessons/lesson12/output\n";
}
