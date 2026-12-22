#pragma once
#include "shadow.h"
#include "../lesson10/ao.h"
namespace lesson11 {
using lesson09::DepthBuffer;
using lesson05::Mat4;
struct Pixel { vec3 world{},n{}; TGAColor color{}; bool glossy{}; };
struct Frame {
    DepthBuffer z;
    double scale;
    vec3 V;
    std::vector<Pixel> pixels;
    Frame(int w,int h,double s,vec3 v):z(w,h),scale(s),V(v),pixels(w*h){}
};
struct Outputs {
    TGAImage shadow,ao,final;
    Outputs(int w,int h):shadow(w,h,TGAImage::RGB),ao(w,h,TGAImage::RGB),final(w,h,TGAImage::RGB){}
};
using Resolve=void(*)(const Frame&,const DepthBuffer&,const Mat4&,vec3,Outputs&);
void render(Resolve);
double visibility(const DepthBuffer&,const Mat4&,vec3);
std::vector<double> make_access(const DepthBuffer&,int,double);
TGAColor compose(TGAColor,double,double,double,double);
void resolve(const Frame&,const DepthBuffer&,const Mat4&,vec3,Outputs&);
TGAColor encode(vec3 linearRGB,double exposure);
}
