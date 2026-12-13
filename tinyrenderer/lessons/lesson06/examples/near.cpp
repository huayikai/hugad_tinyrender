#include "clip.h"
int main() {
    using namespace lesson06;
    // 两个交点已手算，尝试从原始三角形推导它们。
    Polygon expected{scene[0],scene[1],
        {{.32,.44,-1.2,1.2},{.6,.8}},{{-.32,.44,-1.2,1.2},{.4,.8}}};
    draw(scene,"before.tga");
    draw(expected,"expected.tga");
}
