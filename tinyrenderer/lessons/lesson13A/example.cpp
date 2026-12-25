#include <iostream>
#include <iomanip>
int main() {
    std::cout << std::setprecision(17);
    for(double h : {1e-3,1e-8,1e-15,1e-20}) {
        double a=1+h, b=1-h;
        std::cout << "h=" << h << "  x+h=" << a << "  x-h=" << b
                  << "  derivative of x^2 at 1: " << (a*a-b*b)/(2*h) << '\n';
    }
}
