#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <utility>

class Vector
{
private:
    int* m_array = nullptr;
    std::size_t m_size = 0;

public:
    Vector() : m_array(nullptr), m_size(0)
    {
        std::cout << "Vector:: Vector (1)\n";
    }

    Vector(std::initializer_list<int> list) : m_size(list.size())
    {
        std::cout << "Vector:: Vector (2)\n";
        m_array = m_size ? new int[m_size]{} : nullptr;
        std::copy(list.begin(), list.end(), m_array);
    }

    Vector(Vector const& other) : m_size(other.m_size)
    {
        std::cout << "Vector:: Vector (3)\n";
        m_array = m_size ? new int[m_size]{} : nullptr;
        std::copy(other.m_array, other.m_array + other.m_size, m_array);
    }

    Vector(Vector&& other) noexcept
        : m_array(std::exchange(other.m_array, nullptr)),
          m_size(std::exchange(other.m_size, 0))
    {
        std::cout << "Vector:: Vector (4)\n";
    }

    ~Vector()
    {
        std::cout << "Vector::~Vector\n";
        delete[] m_array;
    }

    auto& operator=(Vector other)
    {
        std::cout << "Vector::operator= (4)\n";
        swap(other);
        return *this;
    }

    void swap(Vector& other)
    {
        std::swap(m_array, other.m_array);
        std::swap(m_size, other.m_size);
    }
};

void swap(Vector& lhs, Vector& rhs)
{
    lhs.swap(rhs);
}

int main()
{
    Vector vector_1;
    Vector vector_2 = {1, 2, 3, 4, 5};
    Vector vector_3 = vector_2;
    Vector vector_4 = std::move(vector_3);

    vector_3 = vector_2;
    vector_4 = std::move(vector_3);

    swap(vector_1, vector_2);
}
