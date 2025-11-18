#include <iostream>      
#include <array>         
#include <cmath>         
#include <numbers>        



consteval double calculating_pi(int n) {
    double result = 1;
    for (int i = 1; i <= n; ++i) {
        result += (i % 2 == 0 ? 1.0 : -1.0) / (2 * i + 1);
    }
    return result * 4;
}

consteval double calculating_e(double eps) {
    double result = 1;
    double fact = 1;
    int i = 1;
    while (std::abs(1/fact) > eps) {
        fact *= i;
        result += 1/fact;
        i++;
    }
    return result;
}


int main() {
    std::cout  << calculating_pi(1000) << std::endl;
    std::cout  << calculating_e(0.1) << std::endl;
    return 0;
}
