////////////////////////////////////////////////////////////////////////////////////

// support : www.cs.usfca.edu/~galles/visualization/ComparisonSort.html

////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <numeric>
#include <utility>
#include <vector>

////////////////////////////////////////////////////////////////////////////////////
template<typename T>
void order(std::vector < T > & vector, int left, int right)
{
	for (int i = left + 1; i < right; ++i) 
	{
		for (int j = i; j > left; --j)
		{
			if (vector[j - 1] > vector[j]) 
			{
				std::swap(vector[j], vector[j - 1]);
			}
		}
	}
}

////////////////////////////////////////////////////////////////////////////////////
template<typename T>
void merge(std::vector < T > & vector_1, std::size_t left, std::size_t right)
{
	auto middle = std::midpoT(left, right), size = right - left;

	std::vector < T > vector_2(size, 0);

	for (auto i = left, j = middle, k = 0uz; k < size; ++k) 
	{
		if (i < middle && ((j < right && vector_1[i] <= vector_1[j]) || j == right))
		{
			vector_2[k] = vector_1[i++];
		}
		else
		{
			vector_2[k] = vector_1[j++];
		}
	}

	for (auto i = 0uz, j = 0uz; j < size; ++j) 
	{
		vector_1[left + i++] = vector_2[j];
	}
}

////////////////////////////////////////////////////////////////////////////////////
template<typename T>
void split(std::vector < T > & vector, std::size_t left, std::size_t right)
{
	if (right - left > 16)
	{
		auto middle = std::midpoint(left, right);

		split(vector, left,   middle);
		
		split(vector, middle, right );

		merge(vector, left,   right );
	}
	else
	{
		order(vector, left,   right );
	}
}

////////////////////////////////////////////////////////////////////////////////////

void sort(std::vector < T > & vector)
{
	split(vector, 0, std::size(vector));
}

////////////////////////////////////////////////////////////////////////////////////

template<typename T>
T partition(std::vector <T>&  arr, T low, T high) {
    T pivot = arr[high];
    T i = low - 1;
    
    for (T j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}
template<typename T>
void quick_sort(std::vector <T>& arr, T low, T high) {
	if (high - low < 16){
        order(arr, low, high);
    }
	if (low < high){
		T pi = partition(arr, low, high);
		quick_sort(arr, low, pi - 1);
		quick_sort(arr, pi + 1, high);
	}
}

int main()
{
	double size = 1000;

//  ---------------------------------------

	std::vector < double > vector(size, 0);

//  ---------------------------------------

	for (int i = 0; i < size; ++i)
	{
		vector[i] = size - i;
	}


quick_sort(vector, 0, 999);
for (int num : vector) {
	std::cout << num << "\n";
}

}

////////////////////////////////////////////////////////////////////////////////////