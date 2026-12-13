#include "clip.h"
int main() {
    using namespace lesson06;
    Vertex a{{-2,0,0,1},{0,0}},b{{2,0,0,1},{1,0}};
    if(!visible_segment(a,b)||std::abs(a.p.x+1)>1e-9||std::abs(b.p.x-1)>1e-9
        ||std::abs(a.uv.x-.25)>1e-9||std::abs(b.uv.x-.75)>1e-9)
        return std::cerr<<"Check both endpoints and UV\n",1;
    a.p.z=b.p.z=2;
    if(visible_segment(a,b)||a.p.x!=-1||b.p.x!=1) return std::cerr<<"Parallel outside\n",1;
    a=scene[2]; b=scene[0];
    if(!visible_segment(a,b)||std::abs(a.p.w-1.2)>1e-9||std::abs(a.uv.y-.8)>1e-9)
        return std::cerr<<"Near intersection\n",1;
    std::cout<<"Bonus PASS\n";
}
