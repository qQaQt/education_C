#include <iostream>
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>
#include <cmath>
#include <numbers>

class Shape{
    public:
        virtual double perimeter() const = 0;
        virtual double area() const = 0;
        virtual ~Shape() = default;
};



class Triangle : public Shape{
    private:
        double a = 0;
        double b = 0;
        double c = 0;
    public:
        Triangle (const double a_, const double b_, const double c_) : a(a_), b(b_), c(c_){}
        
        virtual double perimeter() const override{
            return a + b + c;
        }


        virtual double area() const override{
            auto p2 = perimeter ()/2;
            return (sqrt(p2 * (p2 - a) * (p2 - b) * (p2 - c)));
        }
    };
class Square : public Shape{
    private:
        double a = 0;
    public:
        Square (const double a_) : a(a_){}
        
        virtual double perimeter()const override{
            return a * 4;
        }

        virtual double area()const override{
            return (a * a);
        }
    };
class Circle : public Shape {
    private:
        double r = 0;
    public:
        Circle (const double r_) : r(r_){}
        
        double perimeter() const override {
            return 2 * std::numbers::pi * r;
        }

        double area() const override {
            return std::numbers::pi * r * r;
        }
    };

int main() {
    Triangle a(3, 5, 4);
    std::cout << a.perimeter() << std::endl;
    std::cout << a.area() << std::endl;

    
    Square b(335);
    std::cout << b.perimeter() << std::endl;
    std::cout << b.area() << std::endl;

    
    Circle c(4);
    std::cout << c.perimeter() << std::endl;
    std::cout << c.area() << std::endl;
    
    return 0;
}

////////////////////////////////////////////////////////////////////////////////////