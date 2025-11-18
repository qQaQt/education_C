#include <iostream>
#include <cmath>
#include <numeric>
#include <cassert>
#include <vector>

int gcd (int a, int b)
{
    if (b == 0){
        return a;
    }
    return gcd(b, a%b);
}
int lcm (int a, int b)
{
    return a*b/gcd(a, b);
}
int main()
{
    assert(gcd(15, 25) == std::gcd(15,25));
}