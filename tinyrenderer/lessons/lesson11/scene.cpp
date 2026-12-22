#include "pipeline.h"
namespace lesson11 { using namespace lesson09;
using namespace lesson05;
using lesson08::Normals;
namespace {
struct Face {
    Positions p;
    Normals n;
    TriangleUV uv;
    bool floor = false;
};
vec4 position(vec3 p) { return {p.x,p.y,p.z,1}; }

void save(const TGAImage& image, const std::string& name) {
    std::filesystem::create_directories(LESSON11_DIR);
    lesson03::WorkingDirectory cwd(LESSON11_DIR);
    check(image.write_tga_file(name,true,false),"Cannot save image");
    std::cout << "Saved lessons/lesson11/output/" << name << '\n';
}

// 两遍共用同一套裁剪和光栅化。光源只写深度，相机还需要恢复原三角形权重。
template<class Shader>
void draw(const Face& face, const Mat4& vp, DepthBuffer& depth, bool depthOnly, Shader shade) {
    lesson06::Polygon poly;
    for (int i=0;i<3;++i)
        poly.push_back({vp*position(face.p[i]), {double(i==0), double(i==1)}});
    poly=lesson06::clip_all(poly);
    for (size_t k=2;k<poly.size();++k) {
        lesson06::Vertex tri[]{poly[0],poly[k-1],poly[k]};
        lesson02::Triangle xy{};
        TriangleUV original{};
        vec3 z{}, inv{};
        bool valid=true;
        for (int i=0;i<3;++i) {
            ProjectedVertex v;
            if (!project_vertex(tri[i].p,depth.width(),depth.height(),v)) { valid=false; break; }
            xy[i]={v.screen.x,v.screen.y};
            z[i]=v.screen.z;
            inv[i]=v.inv_w;
            original[i]=tri[i].uv;
        }
        if (!valid) continue;
        auto [a,b,c]=xy;
        int left=std::max(0,int(std::floor(std::min({a.x,b.x,c.x}))));
        int right=std::min(depth.width()-1,int(std::ceil(std::max({a.x,b.x,c.x}))));
        int bottom=std::max(0,int(std::floor(std::min({a.y,b.y,c.y}))));
        int top=std::min(depth.height()-1,int(std::ceil(std::max({a.y,b.y,c.y}))));
        for (int y=bottom;y<=top;++y) for (int x=left;x<=right;++x) {
            vec3 w;
            if (!lesson02::barycentric(xy,{double(x),double(y)},w)) continue;
            if (std::min({w.x,w.y,w.z}) < -epsilon || !depth.test_and_set(x,y,w*z)) continue;
            if (depthOnly) continue;
            vec2 q=lesson04::interpolate_uv(original,perspective_weights(w,inv));
            shade(x,y,vec3{q.x,q.y,1-q.x-q.y});
        }
    }
}
}

void render(Resolve resolve) {
    const Model model=lesson03::load_model();
    TGAImage normalMap;
    {
        lesson03::WorkingDirectory cwd(LESSON03_PROJECT_DIR);
        check(normalMap.read_tga_file("obj/african_head/african_head_nm_tangent.tga"),
              "Missing tangent normal map");
    }
    auto m=model_matrix({0,0,0},radians(-12),1);
    std::vector<Face> faces;
    for (int f=0;f<model.nfaces();++f) {
        Face face{};
        for (int i=0;i<3;++i) {
            face.p[i]=(m*model.vert(f,i)).xyz();
            face.n[i]=lesson07::world_normal(m,model.normal(f,i).xyz());
            face.uv[i]=model.uv(f,i);
        }
        faces.push_back(face);
    }
    vec3 a{-3,-1,-3}, b{3,-1,-3}, c{3,-1,3}, d{-3,-1,3};
    faces.push_back({{a,c,b},{},{},true});
    faces.push_back({{a,d,c},{},{},true});

    // 第一遍：从平行光方向观察，保留每个纹素最近的深度。
    const vec3 L=normalized(vec3{-1.2,1.6,0.8});
    auto lightVP=orthographic(-2.5,2.5,-2.5,2.5,.1,10)*look_at(5*L,{0,0,0},{0,1,0});
    DepthBuffer map(512,512);
    for (const auto& face: faces)
        draw(face,lightVP,map,true,[](int,int,vec3){});
    constexpr int W=641,H=513;
    const vec3 target{0,-.15,0}, eye{1.2,1.05,3.7};
    const auto view=look_at(eye,target,{0,1,0});
    const auto vp=orthographic(-1.6,1.6,-1.28,1.28,.1,14)*view;
    DepthBuffer camera(W,H);
    Frame frame(W,H,200,normalized(eye-target));
    for (const auto& face: faces) {
        auto basis=lesson08::derivatives(face.p,face.uv);
        draw(face,vp,camera,false,[&](int x,int y,vec3 w){
            vec3 n{0,1,0};
            auto color=lesson02::rgb(192,185,169);
            if (!face.floor) {
                auto uv=lesson04::interpolate_uv(face.uv,w);
                auto local=lesson08::decode(lesson04::sample_nearest(normalMap,uv));
                n=lesson08::to_world(basis,lesson07::fragment_normal(face.n,w),local);
                color=lesson04::sample_nearest(model.diffuse(),uv);
            }
            auto world=world_point(face.p,w);
            frame.pixels[y*W+x]={world,n,color,!face.floor};
            frame.z.test_and_set(x,y,(view*position(world)).z*frame.scale);
        });
    }
    if (!resolve) {
        TGAImage base(W,H,TGAImage::RGB), normals(W,H,TGAImage::RGB);
        for(int y=0;y<H;++y) for(int x=0;x<W;++x) {
            if(!std::isfinite(frame.z.at(x,y))) continue;
            auto& p=frame.pixels[y*W+x];
            base.set(x,y,lesson04::modulate(p.color,.25+.75*lesson07::lambert(p.n,L)));
            auto n=p.n;
            normals.set(x,y,lesson02::rgb(int(127.5*(1+n.x)),int(127.5*(1+n.y)),int(127.5*(1+n.z))));
        }
        save(lesson03::depth_to_image(map),"01_light.tga");
        save(lesson03::depth_to_image(frame.z),"02_camera.tga");
        save(normals,"03_normal.tga");
        save(base,"04_base.tga");
        return;
    }
    Outputs out(W,H);
    resolve(frame,map,lightVP,L,out);
    save(out.shadow,"05_visibility.tga");
    save(out.ao,"06_access.tga");
    save(out.final,"07_final.tga");
}
}

