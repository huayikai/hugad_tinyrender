#include "lighting.h"
namespace lesson07 {
using namespace lesson05;
void save(const TGAImage& image, const std::string& name) {
    std::filesystem::create_directories(LESSON07_DIR);
    const lesson03::WorkingDirectory wd(LESSON07_DIR);
    if (!image.write_tga_file(name,true,false)) throw std::runtime_error(name);
    std::cout << "Saved lessons/lesson07/output/" << name << '\n';
}

}
