#pragma once
#include "geometry.h"
#include <array>
#include <vector>
#include <algorithm>
#include <set>
#include <map>
namespace lesson13C {
using Face = std::array<int,3>;
struct Mesh {
    std::vector<vec3> vertices;
    std::vector<Face> faces;
};
struct HalfEdge {
    int from, to, face, next, twin=-1;
};
using Rings = std::vector<std::vector<int>>;
Rings adjacency(const Mesh& m);
std::vector<HalfEdge> build(const Mesh& m);
Mesh smooth(const Mesh& m,double lambda);
Mesh loop(const Mesh& m);
double cost(const Mesh& m,int a,int b,vec3 candidate);

// 下面的接口由课件提供。
Mesh fan();
Mesh octahedron();
void show(const char* file,const std::vector<Mesh>& panels,int focus=-1,
          const std::vector<int>& neighbors={},bool spatial=false);
void simplifyDemo(double (*evaluate)(const Mesh&,int,int,vec3));
}
