#include "mesh.h"
namespace lesson13C {
Rings adjacency(const Mesh& m) {
    // A 每个顶点一行，存放升序、去重的一环邻居下标。保留孤立点。
    int n = m.vertices.size();
    // 共享边会重复出现。set 按编号去重，编号顺序不代表绕顶点的空间顺序。
    std::vector<std::set<int>> temp(n);
    for (const auto& face : m.faces)
    {
        for (int i = 0; i < 3; ++i)
        {
            int u = face[i];
            int v = face[(i + 1) % 3];
            temp[u].insert(v);
            temp[v].insert(u);
        }
    }
    Rings res(n);
    for (int i = 0; i < n; ++i)
        res[i] = std::vector<int>(temp[i].begin(), temp[i].end());
    return res;
}

std::vector<HalfEdge> build(const Mesh& m) {
    // B 每个面按输入绕序生成三条半边，边界 twin = -1。
    std::vector<HalfEdge> half(3 * m.faces.size());
    std::map<std::pair<int, int>, int> map;
    for (int f = 0 ; f < m.faces.size() ; ++f)
    {
        for (int j = 0; j < 3; ++j)
        {
            int id = 3 * f + j;
            int u = m.faces[f][j];
            int v = m.faces[f][(j + 1) % 3];
            // 仅对局部下标取模，末边回到本面的首边。
            int next_id = 3 * f + (j + 1) % 3;
            half[id].from = u;
            half[id].to = v;
            half[id].face = f;
            half[id].next = next_id;
            half[id].twin = -1;
            // 相邻面沿共享边反向行走。找到反向键后同时补齐两侧的 twin。
            auto it = map.find({ v, u });
            if (it != map.end()) {
                int twin_id = it->second;
                half[it->second].twin = id;
                half[id].twin = twin_id;
            }
            else
            {
                map[{u, v}] = id;
            }
        }
    }
    return half;
}

Mesh smooth(const Mesh& m,double lambda) {
    // C 均匀拉普拉斯平滑一步。固定边界和孤立点，同步更新。
    Mesh res = m;
    std::vector<HalfEdge> halfedge = build(m);
    Rings ad = adjacency(m);
    // 没有反向半边的边属于边界。本次平滑固定它的两个端点。
    std::vector<bool> flag(m.vertices.size(), false);
    for (const auto& edge : halfedge)
    {
        if (edge.twin == -1)
        {
            flag[edge.from] = true;
            flag[edge.to] = true;
        }
    }
    for (int i = 0; i < m.vertices.size(); ++i)
    {
        if (flag[i] || ad[i].empty())
            continue;
        // 只读旧网格 m，避免刚更新的点影响同一轮的其他顶点。
        vec3 tot{};
        for (const auto& nb : ad[i])
        {
            tot = tot + m.vertices[nb];
        }
        tot = tot / ad[i].size();
        res.vertices[i] = (1 - lambda) * m.vertices[i] + tot * lambda;
    }
    return res;
}

Mesh loop(const Mesh& m) {
    // D 一轮 Loop 细分，权重和编号约定见 README。
    Mesh res{};
    res.vertices = m.vertices;
    std::vector<HalfEdge> halfedge = build(m);
    Rings ring = adjacency(m);
    // Loop 会移动边界旧点。这里只收集沿边界相连的两个邻居。
    std::vector<std::set<int>> boundary(m.vertices.size());
    for (const auto& e : halfedge)
    {
        if (e.twin == -1)
        {
            boundary[e.from].insert(e.to);
            boundary[e.to].insert(e.from);
        }
    }
    for (int i = 0; i < m.vertices.size(); ++i)
    {
        if (ring[i].size() == 0)
            continue;
        else if (boundary[i].size() != 0)
        {
            vec3 p = m.vertices[i];
            vec3 sum{};
            for (int nb : boundary[i]) {
                sum = sum + m.vertices[nb];
            }
            res.vertices[i] = 0.75 * p + 0.125 * sum;
        }
        else
        {
            int n = ring[i].size();
            vec3 p = m.vertices[i];
            // 简化 Loop 权重。度数为 3 时单独处理，其余内部点的邻居总权重为 3/8。
            double beta = n == 3 ? 0.1875 : 3.0 / (8.0 * n);
            vec3 sum{};
            for (int nb : ring[i]) {
                sum = sum + m.vertices[nb];
            }
            res.vertices[i] = (1 - n * beta) * p + beta * sum;
        }
    }
    // 半边编号映射到新增顶点编号。两侧共用同一下标，避免在共享边处断开。
    // 旧顶点的位置可变，但下标仍是原来的 0…V−1。新边点从 V 起按首次遇到的顺序追加。
    std::vector<int> edgeVertex(halfedge.size(), -1);
    for (int i = 0; i < halfedge.size(); ++i)
    {
        if (edgeVertex[i] != -1)
            continue;
        vec3 A = m.vertices[halfedge[i].from];
        vec3 B = m.vertices[halfedge[i].to];
        vec3 pos{};
        if (halfedge[i].twin == -1)
            pos = 0.5 * (A + B);
        else
        {
            // 两侧各沿 next 走一次，终点就是该面的对顶点。坐标仍取自旧网格。
            vec3 C = m.vertices[halfedge[halfedge[i].next].to];
            int t = halfedge[i].twin;
            vec3 D = m.vertices[halfedge[halfedge[t].next].to];
            pos = 0.375 * (A + B) + 0.125 * (C + D);
        }
        int new_id = res.vertices.size();
        res.vertices.push_back(pos);
        edgeVertex[i] = new_id;
        if (halfedge[i].twin != -1)
            edgeVertex[halfedge[i].twin] = new_id;
    }
    for (int f = 0; f < m.faces.size(); ++f)
    {
        int a = m.faces[f][0];
        int b = m.faces[f][1];
        int c = m.faces[f][2];
        // x、y、z 依次对应 ab、bc、ca。四个子面都沿用原面的绕序。
        int x = edgeVertex[3 * f + 0];
        int y = edgeVertex[3 * f + 1];
        int z = edgeVertex[3 * f + 2];
        res.faces.push_back({ a,x,z });
        res.faces.push_back({ b,y,x });
        res.faces.push_back({ c,z,y });
        // 三个角各占一个子面，最后一面只连接新边点，补上中央的三角形。
        res.faces.push_back({ x,y,z });
    }
    return res;
}
}
