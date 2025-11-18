#include <iostream>
#include <cmath>
#include <vector>
#include <iostream>
#include <cmath>




int main() {
    int size;
    std::cout << "Введите размер массива: ";
    std::cin >> size;
    
    double* arr = new double[size];
    
    std::cout << "Введите " << size << " чисел: ";
    for (int i = 0; i < size; i++) {
        std::cin >> arr[i];
    }
    double max_ = arr[0];
    double min_ = arr[0];

    double sum = 0;
    double flux = 0;
    for (int i = 0; i < size; i++){
        if (max_ < arr[i]){
            max_ = arr[i];
        }
        if (min_ > arr[i]){
            min_ = arr[i];
        }

        sum += arr[i];
    }
    sum = sum/size;
    double dis = 0;
    for (int i = 0; i < size; i++){
        dis += (arr[i] - sum) * (arr[i] - sum); 
    }
    dis = dis/size;
    dis = sqrt(dis);

    std::cout << max_ << "\n";
    std::cout << min_ << "\n";
    std::cout << sum << "\n";
    std::cout << dis << "\n";

    std::cout << std::endl;
    
    delete[] arr;
    
    return 0;
}



