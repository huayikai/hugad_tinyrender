#include "mapping.h"
namespace lesson08 {
using namespace lesson05;
static void raster(TGAImage& image, DepthBuffer& depth, const lesson06::Vertex (&v)[3],
                   const TGAImage& tex, const TriangleUV& uv, const Normals& normals,
                   const TGAImage& map, const Basis& basis, decltype(&shade) shader,
                   Strength adjust, double scale) {
    lesson02::Triangle xy{};
    vec3 z, inv;
    TriangleUV original{};
    for (int i=0;i<3;++i) {
        ProjectedVertex p;
        if (!project_vertex(v[i].p,image.width(),image.height(),p)) return;
        xy[i]={p.screen.x,p.screen.y};
        z[i]=p.screen.z;
        inv[i]=p.inv_w;
        original[i]=v[i].uv;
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
        vec2 q=lesson04::interpolate_uv(original,perspective_weights(w,inv));
        vec3 weights{q.x,q.y,1-q.x-q.y};
        auto st=lesson04::interpolate_uv(uv,weights);
        auto n=lesson07::fragment_normal(normals,weights);
        image.set(x,y,shader(tex,map,st,basis,n,{-1,1,2},adjust,scale));
    }
}

void render(const std::string& name, decltype(&derivatives) build, decltype(&shade) shader,
            Strength adjust, double scale) {
    const Model model=lesson03::load_model();
    TGAImage image(640,640,TGAImage::RGB);
    DepthBuffer depth(640,640);
    auto m=model_matrix({0,0,0},radians(-18),1);
    m[1][1]=.9;
    auto mvp=perspective(radians(42),1,.2,12)*look_at({0,0,3},{0,0,0},{0,1,0})*m;
    TGAImage map;
    {
        lesson03::WorkingDirectory cwd(LESSON03_PROJECT_DIR);
        if (!map.read_tga_file("obj/african_head/african_head_nm_tangent.tga"))
            throw std::runtime_error("Missing tangent normal map");
    }
    for (int f=0;f<model.nfaces();++f) {
        Normals normals;
        Positions positions;
        TriangleUV uv;
        lesson06::Polygon poly;
        for (int i=0;i<3;++i) {
            positions[i]=(m*model.vert(f,i)).xyz();
            normals[i]=lesson07::world_normal(m,model.normal(f,i).xyz());
            uv[i]=model.uv(f,i);
            poly.push_back({mvp*model.vert(f,i),{double(i==0),double(i==1)}});
        }
        // 偏导在原三角形上只算一次。裁剪顶点的 uv 字段暂存原三角形的前两个权重。
        Basis basis=build ? build(positions,uv) : Basis{};
        poly=lesson06::clip_all(poly);
        for (size_t i=1;i+1<poly.size();++i) {
            lesson06::Vertex tri[]{poly[0],poly[i],poly[i+1]};
            raster(image,depth,tri,model.diffuse(),uv,normals,map,basis,shader,adjust,scale);
        }
    }
    std::filesystem::create_directories(LESSON08_DIR);
    lesson03::WorkingDirectory cwd(LESSON08_DIR);
    if (!image.write_tga_file(name,true,false)) throw std::runtime_error(name);
    std::cout<<"Saved lessons/lesson08/output/"<<name<<'\n';
}
}
