#include "raster/mesh.h"
#include <map>
#include <set>
#include <stdexcept>

namespace raster::mesh {
Topology build_topology(const Mesh& mesh) {
    const std::size_t n = mesh.vertices.size();
    Topology topo;
    topo.boundary.resize(n);
    std::vector<std::set<int>> rings(n);
    std::map<std::pair<int, int>, int> directed;

    for (int f = 0; f < int(mesh.faces.size()); ++f) {
        const auto& face = mesh.faces[f];
        for (int j = 0; j < 3; ++j) {
            int u = face[j], v = face[(j + 1) % 3], id = 3 * f + j;
            if (u < 0 || v < 0 || std::size_t(u) >= n || std::size_t(v) >= n || u == v)
                throw std::invalid_argument("Invalid face indices");
            if (!directed.emplace(std::pair{u, v}, id).second)
                throw std::invalid_argument("Repeated directed edge");
            rings[u].insert(v);
            rings[v].insert(u);
            topo.edges.push_back({u, v, f, 3 * f + (j + 1) % 3});
            auto opposite = directed.find({v, u});
            if (opposite != directed.end()) {
                topo.edges[id].twin = opposite->second;
                topo.edges[opposite->second].twin = id;
            }
        }
    }
    for (const auto& ring : rings) topo.neighbors.emplace_back(ring.begin(), ring.end());
    for (const auto& e : topo.edges) {
        if (e.twin >= 0) continue;
        topo.boundary[e.from].push_back(e.to);
        topo.boundary[e.to].push_back(e.from);
    }
    return topo;
}

namespace {
vec3 sum_neighbors(const Mesh& mesh, const std::vector<int>& neighbors) {
    vec3 sum{};
    for (int nb : neighbors) sum = sum + mesh.vertices[nb];
    return sum;
}
} // namespace

Mesh smooth(const Mesh& mesh, double lambda) {
    auto topo = build_topology(mesh);
    Mesh out = mesh;
    for (std::size_t i = 0; i < mesh.vertices.size(); ++i) {
        const auto& ring = topo.neighbors[i];
        if (ring.empty() || !topo.boundary[i].empty()) continue;
        vec3 average = sum_neighbors(mesh, ring) / double(ring.size());
        out.vertices[i] = (1 - lambda) * mesh.vertices[i] + lambda * average;
    }
    return out;
}

Mesh loop_subdivide(const Mesh& mesh) {
    auto topo = build_topology(mesh);
    Mesh out{mesh.vertices, {}};
    // 所有权重都读取旧坐标，旧点保持原编号。边界点在这里会移动。
    for (std::size_t i = 0; i < mesh.vertices.size(); ++i) {
        const auto& ring = topo.neighbors[i];
        const auto& boundary = topo.boundary[i];
        if (ring.empty()) continue;
        double n = double(ring.size());
        double beta = n == 3 ? 3. / 16 : 3. / (8 * n);
        vec3 p = mesh.vertices[i];
        out.vertices[i] = boundary.empty()
            ? (1 - n * beta) * p + beta * sum_neighbors(mesh, ring)
            : .75 * p + .125 * sum_neighbors(mesh, boundary);
    }
    // 一对 twin 共用边点。沿 next 前进一步即可找到这一面的对顶点。
    const auto& edges = topo.edges;
    std::vector<int> midpoint(edges.size(), -1);
    auto opposite = [&](const HalfEdge& e) { return mesh.vertices[edges[e.next].to]; };
    for (std::size_t i = 0; i < edges.size(); ++i) {
        if (midpoint[i] >= 0) continue;
        const auto& e = edges[i];
        vec3 sum = mesh.vertices[e.from] + mesh.vertices[e.to];
        vec3 p = .5 * sum;
        midpoint[i] = int(out.vertices.size());
        if (e.twin >= 0) {
            p = .375 * sum + .125 * (opposite(e) + opposite(edges[e.twin]));
            midpoint[e.twin] = midpoint[i];
        }
        out.vertices.push_back(p);
    }
    for (std::size_t f = 0; f < mesh.faces.size(); ++f) {
        auto [a, b, c] = mesh.faces[f];
        int x = midpoint[3 * f], y = midpoint[3 * f + 1], z = midpoint[3 * f + 2];
        out.faces.insert(out.faces.end(), {{a, x, z}, {b, y, x}, {c, z, y}, {x, y, z}});
    }
    return out;
}
} // namespace raster
