#include <iostream>
#include <cstddef>   // для std::size_t
#include <utility>   // для std::exchange
#include <algorithm> // для std::swap и std::copy
#include <initializer_list>

template<typename T>
class Vector {
private:
    T* m_array = nullptr;
    std::size_t m_capacity = 0;
    std::size_t m_size = 0;

public:
    Vector() = default;

    Vector(std::initializer_list<T> list)
        : m_capacity(list.size()), m_size(list.size())
    {
        m_array = m_capacity ? new T[m_capacity]{} : nullptr;
        std::copy(list.begin(), list.end(), m_array);
    }

    Vector(const Vector& other)
        : m_capacity(other.m_size), m_size(other.m_size)
    {
        m_array = m_capacity ? new T[m_capacity]{} : nullptr;
        std::copy(other.m_array, other.m_array + other.m_size, m_array);
    }

    Vector(Vector&& other)
        : m_array(std::exchange(other.m_array, nullptr)),
          m_capacity(std::exchange(other.m_capacity, 0)),
          m_size(std::exchange(other.m_size, 0))
    {}

    ~Vector() { delete[] m_array; }

    Vector& operator=(Vector other)
    {
        swap(other);
        return *this;
    }

    void swap(Vector& other)
    {
        std::swap(m_array, other.m_array);
        std::swap(m_capacity, other.m_capacity);
        std::swap(m_size, other.m_size);
    }

    void push_back(const T& value)
    {
        if (m_size >= m_capacity)
        {
            std::size_t new_capacity = m_capacity == 0 ? 1 : m_capacity * 2;
            T* new_array = new T[new_capacity]{};
            if (m_array && m_size > 0)
            {
                std::copy(m_array, m_array + m_size, new_array);
                delete[] m_array;
            }
            m_array = new_array;
            m_capacity = new_capacity;
        }
        m_array[m_size++] = value;
    }

    void clear() { m_size = 0; }
    std::size_t size() const { return m_size; }
    std::size_t capacity() const { return m_capacity; }
    bool empty() const { return m_size == 0; }
};


int main() {
    Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    std::cout << "Vector size: " << v.size() << "\n";
}