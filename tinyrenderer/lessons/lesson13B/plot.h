#pragma once
#include "bezier.h"
#include "tgaimage.h"
namespace lesson13B {
using Ink=TGAColor;
constexpr Ink white{240,246,248}, gold{68,190,255}, mint{192,223,67}, coral{118,104,255}, gray{132,106,86};
struct Canvas {
    TGAImage img;
    Canvas(int w=800,int h=460);
    void dot(vec3 p,Ink ink,int r=4);
    void line(vec3 a,vec3 b,Ink ink,int r=1);
    void polygon(const Points& p);
    void save(const char* name);
};
inline const Points controls{{60,80,0},{180,420,0},{620,420,0},{740,80,0}};
}
