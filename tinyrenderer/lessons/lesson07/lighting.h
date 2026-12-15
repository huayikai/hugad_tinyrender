#pragma once
#include "lessons/lesson06/clip.h"
namespace lesson07 {
using Normals = std::array<vec3,3>;
using lesson05::Mat4;
using lesson05::TriangleUV;
using lesson02::rgb;
vec3 world_normal(const Mat4& model, const vec3& local);
double lambert(const vec3& n, const vec3& L);
double gouraud(const Normals& normals, const vec3& weights, const vec3& L);
vec3 fragment_normal(const Normals& normals, const vec3& weights);
TGAColor shade(const TGAImage&, const TriangleUV&, const Normals&, const vec3&, const vec3&);
double specular(const vec3& n, const vec3& L, const vec3& V, double exponent);
void save(const TGAImage& image, const std::string& name);
using Shader = decltype(&shade);
void render(Shader shader, const std::string& name, const vec3& light);
}
