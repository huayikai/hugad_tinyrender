#pragma once
#include "lessons/lesson05/pipeline.h"
#include <vector>
namespace lesson06 {
struct Vertex { vec4 p; vec2 uv; };
using Polygon = std::vector<Vertex>;
enum class Plane { Left, Right, Bottom, Top, Near, Far };
double margin(const vec4& p, Plane plane);
Vertex crossing(const Vertex& a, const Vertex& b, double da, double db);
Polygon clip_plane(const Polygon& input, Plane plane);
Polygon clip_all(const Polygon& input);
bool visible_segment(Vertex& a, Vertex& b);

inline const Polygon scene{
    {{-1.6,-1.4,0,2},{0,0}}, {{1.6,-1.4,0,2},{1,0}},
    {{0,.9,-1.5,1},{.5,1}}
};
int draw(const Polygon& poly, const std::string& name);
}
