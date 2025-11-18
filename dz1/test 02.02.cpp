#include <iostream>
#include <cmath>

const double epsilon = 1e-3;

//

int main() {
    double a = 0;
    double b = 0;
    double c = 0;
    std::cin >> a >> b >> c;
    if (std::abs(a) <= epsilon) {
        if (std::abs(b) > epsilon ){
            std::cout << "x = " << (-1)*c/b << std::endl;
        }
        else {
            throw std::runtime_error("невалидные аргументы");
        }
    }
    else {
        double D = b*b - 4*a*c;
        if (D < 0) {
            double xp = ((-1*b))/(2*a);
            double xq = (sqrt(-1*D))/(2*a);
            std::cout << "x1 = " << xp << " + " << xq << "i, x2 = " << xp << " - " << xq << "i" << std::endl; 
        }
        else {
            double x1 = 0;
            double x2 = 0;
            x1 = ((-1*b) + sqrt(D))/(2*a);
            x2 = ((-1*b) - sqrt(D))/(2*a);
            std::cout << "x1 = " << x1 << ", x2 = " << x2 << std::endl;
        }
    }

    return 0;
}

