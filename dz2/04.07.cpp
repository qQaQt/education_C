//////////////////////////////////////////////////////////////////////////////////////////

#include <cassert>
#include <cmath>
#include <numbers>
#include <numeric>

//////////////////////////////////////////////////////////////////////////////////////////

template < int N = 0, int D = 1 > struct Ratio
{
	constexpr static auto num = N;
	
	constexpr static auto den = D;
};

//////////////////////////////////////////////////////////////////////////////////////////

template < typename R1, typename R2 > struct Sum
{
	constexpr static auto gcd = std::gcd(R1::num * R2::den + R2::num * R1::den, R1::den * R2::den);
	constexpr static auto num = (R1::num * R2::den + R2::num * R1::den)/gcd;

	constexpr static auto den = (R1::den * R2::den)/gcd;

//  ------------------------------------------------------------------
	
	using type = Ratio < num, den > ;
};

template <typename R1, typename R2>
struct Sub
{
    using sum_type = typename Sum<R1, Ratio<-R2::num, R2::den>>::type;
    
    constexpr static auto num = sum_type::num;
    constexpr static auto den = sum_type::den;
    using type = sum_type;
};


template < typename R1, typename R2 > struct Mul
{
	constexpr static auto num = R1::num * R2::num;

	constexpr static auto den = R1::den * R2::den;

//  ------------------------------------------------------------------
	
	using type = Ratio < num, den > ;
};

template <typename R1, typename R2>
struct Div
{
    static_assert(R2::num != 0, "division by zero");
    
    using mul_type = typename Mul<R1, Ratio<R2::den, R2::num>>::type;
    
    constexpr static auto num = mul_type::num;
    constexpr static auto den = mul_type::den;
    using type = mul_type;
};



//////////////////////////////////////////////////////////////////////////////////////////

template < typename R1, typename R2 > using sum = typename Sum < R1, R2 > ::type;
template < typename R1, typename R2 > using sub = typename Sub < R1, R2 > ::type;
template < typename R1, typename R2 > using mul = typename Mul < R1, R2 > ::type;
template < typename R1, typename R2 > using r_div = typename Div < R1, R2 > ::type;


//////////////////////////////////////////////////////////////////////////////////////////

template < typename T, typename R = Ratio < 1 > > struct Duration 
{
	T x = T();
};

//////////////////////////////////////////////////////////////////////////////////////////

template 
< 
	typename T1, typename R1, 
	
	typename T2, typename R2 
>
	constexpr auto operator+(Duration < T1, R1 > const & lhs, Duration < T2, R2 > const & rhs)
	{
		using ratio_t = Ratio < 1, sum < R1, R2 > ::den > ;

		auto x = 
		(
			lhs.x * ratio_t::den / R1::den * R1::num +

			rhs.x * ratio_t::den / R2::den * R2::num
		);

		return Duration < decltype(x), ratio_t > (x);
	}

	template 
	< 
		typename T1, typename R1, 
		
		typename T2, typename R2 
	>
	constexpr auto operator-(Duration < T1, R1 > const & lhs, Duration < T2, R2 > const & rhs)
	{
		using ratio_t = Ratio < 1, sub < R1, R2 > ::den > ;

		auto x = 
		(
			lhs.x * ratio_t::den / R1::den * R1::num -

			rhs.x * ratio_t::den / R2::den * R2::num
		);

		return Duration < decltype(x), ratio_t > (x);
	}

//////////////////////////////////////////////////////////////////////////////////////////


static_assert(Sum<Ratio<1, 2>, Ratio<1, 3>>::num == 5, "Sum test failed");
static_assert(Sum<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "Sum test failed");

static_assert(Sub<Ratio<1, 2>, Ratio<1, 3>>::num == 1, "Sub test failed");
static_assert(Sub<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "Sub test failed");

static_assert(Mul<Ratio<1, 2>, Ratio<1, 3>>::num == 1, "Mul test failed");
static_assert(Mul<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "Mul test failed");

static_assert(Div<Ratio<1, 2>, Ratio<1, 3>>::num == 3, "Div test failed");
static_assert(Div<Ratio<1, 2>, Ratio<1, 3>>::den == 2, "Div test failed");

// Тесты для псевдонимов
static_assert(sum<Ratio<1, 2>, Ratio<1, 3>>::num == 5, "sum alias test failed");
static_assert(sum<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "sum alias test failed");

static_assert(sub<Ratio<1, 2>, Ratio<1, 3>>::num == 1, "sub alias test failed");
static_assert(sub<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "sub alias test failed");

static_assert(mul<Ratio<1, 2>, Ratio<1, 3>>::num == 1, "mul alias test failed");
static_assert(mul<Ratio<1, 2>, Ratio<1, 3>>::den == 6, "mul alias test failed");

static_assert(r_div<Ratio<1, 2>, Ratio<1, 3>>::num == 3, "r_div alias test failed");
static_assert(r_div<Ratio<1, 2>, Ratio<1, 3>>::den == 2, "r_div alias test failed");

// Тест на сокращение дробей
static_assert(Sum<Ratio<2, 4>, Ratio<2, 6>>::num == 5, "Reduction test failed");
static_assert(Sum<Ratio<2, 4>, Ratio<2, 6>>::den == 6, "Reduction test failed");

// Тест на отрицательные числа
static_assert(Sum<Ratio<-1, 2>, Ratio<1, 2>>::num == 0, "Negative numbers test failed");
static_assert(Sum<Ratio<-1, 2>, Ratio<1, 2>>::den == 1, "Negative numbers test failed");


int main()
{
	auto x = 1, y = 2;

//  ----------------------------------------------------------------------

	Duration < int, Ratio < 1, 2 > > duration_1(x);

	Duration < int, Ratio < 1, 3 > > duration_2(y);

//  ----------------------------------------------------------------------

	Duration < int, Ratio < 1, 6 > > duration_3 = duration_1 + duration_2;

//  ----------------------------------------------------------------------

	assert(duration_3.x == 7);
}

//////////////////////////////////////////////////////////////////////////////////////////