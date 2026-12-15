#include "lighting.h"
namespace lesson07 {
using namespace lesson05;
// 裁剪时借用 uv 保存原三角形的前两个重心坐标，第三个可由和为 1 恢复。
// 真实纹理坐标与单位法线留在原顶点上，片元只需一套权重。
static void raster(TGAImage& image, DepthBuffer& depth, const lesson06::Vertex (&v)[3],
                   const TGAImage& tex, const TriangleUV& uv, const Normals& normals,
                   const vec3& light, Shader shader) {
    lesson02::Triangle xy{};
    vec3 z, inv;
    TriangleUV basis{};
    for (int i=0;i<3;++i) {
        ProjectedVertex p;
        if (!project_vertex(v[i].p,image.width(),image.height(),p)) return;
        xy[i]={p.screen.x,p.screen.y};
        z[i]=p.screen.z;
        inv[i]=p.inv_w;
        basis[i]=v[i].uv;
    }
    auto [a,b,c]=xy;
    int x0=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
    int x1=std::min(image.width()-1,int(std::ceil(std::max({a.x,b.x,c.x}))));
    int y0=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
    int y1=std::min(image.height()-1,int(std::ceil(std::max({a.y,b.y,c.y}))));
    for (int y=y0;y<=y1;++y) for (int x=x0;x<=x1;++x) {
        vec3 w;
        if (!lesson02::barycentric(xy,{double(x),double(y)},w)) return;
        if (std::min({w.x,w.y,w.z}) < -epsilon || !depth.test_and_set(x,y,w*z)) continue;
        vec2 q=lesson04::interpolate_uv(basis,perspective_weights(w,inv));
        image.set(x,y,shader(tex,uv,normals,{q.x,q.y,1-q.x-q.y},light));
    }
}

void render(Shader shader, const std::string& name, const vec3& light) {
    const Model model=lesson03::load_model();
    TGAImage image(640,640,TGAImage::RGB);
    DepthBuffer depth(640,640);
    auto m=model_matrix({0,0,0},radians(-18),1);
    m[1][1]=.9;
    auto mvp=perspective(radians(42),1,.2,12)*look_at({0,0,3},{0,0,0},{0,1,0})*m;
    int lit=0;
    for (int f=0;f<model.nfaces();++f) {
        Normals normals;
        TriangleUV uv;
        lesson06::Polygon poly;
        for (int i=0;i<3;++i) {
            normals[i]=world_normal(m,model.normal(f,i).xyz());
            uv[i]=model.uv(f,i);
            poly.push_back({mvp*model.vert(f,i),{double(i==0),double(i==1)}});
        }
        poly=lesson06::clip_all(poly);
        for (size_t i=1;i+1<poly.size();++i) {
            lesson06::Vertex tri[]{poly[0],poly[i],poly[i+1]};
            raster(image,depth,tri,model.diffuse(),uv,normals,light,shader);
        }
    }
    for (int y=0;y<640;++y) for (int x=0;x<640;++x)
        if (image.get(x,y)[2]>35) ++lit;
    if (lit<1000) throw std::runtime_error("Check texture, normals and lighting");
    save(image,name);
}
}

