#include <iostream>
#include <cmath>
#include <vector>


int main() {

    std::vector<unsigned long long int> numbers(100);
    
    int sum = 0;
    int fres = 0;
    for (int i = 1; i <= 100; i++){
        sum = 0;
        int res = i;
        while (res != 1){
            if (res <= 100 && numbers[res - 1] != 0) {
                sum += numbers[res - 1];
                res = 1;
            }
            else{
                if (res % 2 == 0){
                    res = res/2;
                }
                else {
                    res = res*3 + 1;
                }
                sum += 1;
            }
        }
        numbers[i-1] = sum;
        if (fres < sum){
            fres = sum;
        }
    }
    std::cout << fres << std::endl;
     for (int num : numbers) {
    //    std::cout << num << " ";
    }
}