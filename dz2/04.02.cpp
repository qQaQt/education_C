#include <iostream>
#include <type_traits>
#include <limits>
#include <algorithm>

// --------------------------------------------------------------
// Общий шаблон — для любых типов (ничего не делает)
template<typename T>
constexpr double get_double_value_max(T) {
    return -std::numeric_limits<double>::infinity(); // "нет значения"
}
template<typename T>
constexpr double get_double_value_min(T) {
    return std::numeric_limits<double>::infinity(); // "нет значения"
}

template<typename T>
constexpr double get_double_value(T value) {
    if constexpr (std::is_same_v<std::decay_t<T>, double>)
        return value;
    else
        return 0.0;
}
// --------------------------------------------------------------
// Полная специализация для типа double
template<>
constexpr double get_double_value_max(double value) {
    return value;
}


template<>
constexpr double get_double_value_min(double value) {
    return value;
}


// --------------------------------------------------------------
// Вариативный шаблон для поиска максимума среди double
template<typename... Args>
double max_value(Args... args) {
    std::initializer_list<double> values = { get_double_value_max(args)... };
    return *std::max_element(values.begin(), values.end());
}

template<typename... Args>
double min_value(Args... args) {
    std::initializer_list<double> values = { get_double_value_min(args)... };
    return *std::min_element(values.begin(), values.end());
}


template<typename... Args>
auto sum(Args... args) {
    return (args + ...); // левосторонняя свёртка
}


template<typename... Args>
double sum_double(Args... args) {
    return (get_double_value(args) + ... + 0.0); // fold expression
}


template<typename... Args>
double avg_double(Args... args) {
    double sum = (get_double_value(args) + ... + 0.0); // сумма всех double
    double count = ((std::is_same_v<std::decay_t<Args>, double> ? 1.0 : 0.0) + ... + 0.0); // количество double
    return sum / count;
}


// --------------------------------------------------------------
int main() {
    std::cout << max_value(1, 2.5, "text", 10.8, 4.3f, 9.7) << "\n";
    std::cout << min_value(1, 2.5, "text", 10.8, 4.3f, 9.7) << "\n";
    std::cout << sum_double(1, 2.5, "text", 10.8, 4.3f, 9.7) << "\n";
    std::cout << avg_double(1, 2.5, "text", 10.8, 4.3f, 9.7) << "\n";
}   
