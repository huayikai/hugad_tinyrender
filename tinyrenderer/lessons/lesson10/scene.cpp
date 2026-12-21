#include "ao.h"
namespace lesson10 {
static void save(const TGAImage& image, const std::string& name) {
    std::filesystem::create_directories(LESSON10_DIR);
    lesson03::WorkingDirectory cwd(LESSON10_DIR);
    if (!image.write_tga_file(name,true,false)) throw std::runtime_error("Cannot save "+name);
    std::cout << "Saved lessons/lesson10/output/" << name << '\n';
}

void render(int radius, decltype(&accessibility) ao, decltype(&lighting) shade, decltype(&smooth) filter) {
    constexpr int size=480;
    DepthBuffer z(size,size);
    TGAImage diffuse(size,size,TGAImage::RGB);
    const Model model=lesson03::load_model();
    // 正交投影保留线性高差。三个分量采用相同的比例，避免把 NDC 深度当成像素。
    for (int f=0; f<model.nfaces(); ++f) {
        lesson03::Triangle3 tri;
        for (int i=0;i<3;++i)
            tri[i]=222.0*model.vert(f,i).xyz()+vec3{239.5,239.5,0};
        double d=lesson03::face_intensity(tri,normalized(vec3{-.6,.8,1}));
        lesson03::fill_triangle(diffuse,z,tri,lesson03::grayscale(d));
    }
    if (!ao) save(lesson03::depth_to_image(z),"01_depth.tga");
    std::vector<double> access(size*size,1);
    if (ao) {
        for (int y=0;y<size;++y) for (int x=0;x<size;++x)
            access[y*size+x]=ao(z,x,y,radius);
    }
    TGAImage mask(size,size,TGAImage::RGB), result(size,size,TGAImage::RGB);
    for (int y=0;y<size;++y) for (int x=0;x<size;++x) {
        if (!std::isfinite(z.at(x,y))) continue;
        double a=filter ? filter(z,access,x,y,3.0) : access[y*size+x];
        double d=diffuse.get(x,y)[0]/255.0;
        mask.set(x,y,lesson03::grayscale(a));
        result.set(x,y,lesson03::grayscale(shade ? shade(d,a) : .4+.6*d));
    }
    if (!ao) { save(result,"02_no_ao.tga"); return; }
    std::string suffix=(filter ? "_filtered_r" : "_r")+std::to_string(radius)+".tga";
    save(mask,"access"+suffix);
    save(result,"shaded"+suffix);
}
}
