#pragma once
#include "geometry.h"
#include <array>
#include <vector>

namespace raster::mesh {
struct Mesh {
    std::vector<vec3> vertices;
    std::vector<std::array<int, 3>> faces;
};
struct HalfEdge { int from, to, face, next, twin = -1; };
using Rings = std::vector<std::vector<int>>;
struct Topology {
    std::vector<HalfEdge> edges;
    Rings neighbors; // 所有一环邻居，按顶点编号升序
    Rings boundary;  // 仅保留沿边界相连的邻居
};

// 输入是绕序一致的三角流形，允许开边界和孤立点。
Topology build_topology(const Mesh& mesh);
Mesh smooth(const Mesh& mesh, double lambda);
Mesh loop_subdivide(const Mesh& mesh);
} // namespace raster::mesh
