#include <iostream>
#include <cassert>

template<int T> 
struct fibonacci 
{   
    static const int val = fibonacci<T - 1>::val + fibonacci<T - 2>::val;
};

template<>
struct fibonacci<0>
{
    static const int val = 0;
};

template<>
struct fibonacci<1>
{
    static const int val = 1;
};

template<int N>
constexpr int fibonacci_v = fibonacci<N>::val;

static_assert(fibonacci_v<0> == 0, "F(0) should be 0");
static_assert(fibonacci_v<1> == 1, "F(1) should be 1");
static_assert(fibonacci_v<2> == 1, "F(2) should be 1");
static_assert(fibonacci_v<3> == 2, "F(3) should be 2");
static_assert(fibonacci_v<4> == 3, "F(4) should be 3");
static_assert(fibonacci_v<5> == 5, "F(5) should be 5");
static_assert(fibonacci_v<6> == 8, "F(6) should be 8");
static_assert(fibonacci_v<7> == 13, "F(7) should be 13");
static_assert(fibonacci_v<8> == 21, "F(8) should be 21");
static_assert(fibonacci_v<9> == 34, "F(9) should be 34");
static_assert(fibonacci_v<10> == 55, "F(10) should be 55");
static_assert(fibonacci_v<20> == 6765, "F(20) should be 6765");
static_assert(fibonacci_v<45> == 1134903170, "F(45) should be 1134903170");
static_assert(fibonacci<0>::val == 0, "fibonacci<0>::value should be 0");
static_assert(fibonacci<1>::val == 1, "fibonacci<1>::value should be 1");

//template <int n>
//constexpr int fibonnaci_b = fibonacci<n>;
//static_assert(fibonnaci_b<5> == 5);

int main(){
    return 0;
}