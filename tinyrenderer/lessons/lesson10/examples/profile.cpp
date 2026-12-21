#include "ao.h"
int main() {
    using namespace lesson10;
    // 三点的 x 坐标为 -2、0、2。先猜左右仰角的符号，再看输出。
    auto profile=[](const char* name, double left, double center, double right) {
        std::cout << name << "  left/right (degrees): "
                  << std::atan2(left-center,2.0)*180/pi << " / "
                  << std::atan2(right-center,2.0)*180/pi << '\n';
    };
    profile("flat  ",0,0,0);
    profile("slope ",-2,0,2);
    profile("valley",2,0,2);
    profile("ridge ",0,2,0);
    render();
}
