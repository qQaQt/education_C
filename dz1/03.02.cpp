#include <iostream>
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>
#include <cmath>
#include <numbers>

class Triangle {
    private:
        double a = 0;
        double b = 0;
        double c = 0;
    public:
        Triangle (const double a_, const double b_, const double c_) : a(a_), b(b_), c(c_){}
        
        double perim_calc(){
            return a + b + c;
        }

        double Square_calc(){
            auto p2 = perim_calc()/2;
            return (sqrt(p2 * (p2 - a) * (p2 - b) * (p2 - c)));
        }
    };
class Square {
    private:
        double a = 0;
    public:
        Square (const double a_) : a(a_){}
        
        double perim_calc(){
            return a * 4;
        }

        double Square_calc(){
            return (a * a);
        }
    };
class Circle {
    private:
        double r = 0;
    public:
        Circle (const double r_) : r(r_){}
        
        double perim_calc(){
            return 2 * std::numbers::pi * r;
        }

        double Square_calc(){
            return std::numbers::pi * r * r;
        }
    };

int main() {
    Triangle a(3, 5, 4);
    std::cout << a.perim_calc() << std::endl;
    std::cout << a.Square_calc() << std::endl;

    
    Square b(335);
    std::cout << b.perim_calc() << std::endl;
    std::cout << b.Square_calc() << std::endl;

    
    Circle c(4);
    std::cout << c.perim_calc() << std::endl;
    std::cout << c.Square_calc() << std::endl;
    
    return 0;
}

////////////////////////////////////////////////////////////////////////////////////