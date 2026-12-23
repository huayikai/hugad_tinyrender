#pragma once
#include "geometry.h"
#include "tgaimage.h"
#include <algorithm>
#include <vector>

namespace lesson12 {
struct Level {
    int w, h;
    std::vector<vec3> data; // 线性 RGB，按行存储
    Level(int width,int height):w(width),h(height),data(w*h){}
    vec3& at(int x,int y) { return data.at(y*w+x); }
    vec3 at(int x,int y) const { return data.at(y*w+x); }
};
using Pyramid = std::vector<Level>;
struct Footprint { vec2 uv, dx, dy; }; // 均为未取模的 UV 单位，dx、dy 是增量

Level board();
vec3 bilinear(const Level&,vec2 uv); // 已实现，自动循环寻址
using Filter = vec3(*)(const Pyramid&,Footprint);
void render(const char* name,const Pyramid&,Filter,int samples=1);
void save(const Level&,const char* name);

Level reduce(const Level&);
Pyramid build(const Level&);
double lod(const Pyramid&,vec2 dx,vec2 dy);
vec3 trilinear(const Pyramid&,vec2 uv,double level);
vec3 anisotropic(const Pyramid&,Footprint);
}
