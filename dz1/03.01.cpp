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
struct rectangle {
    double left;
    double high;
    double right;
    double down;
};
double min(double a, double b){
    if (a < b){
        return a;
    };
    return b;
}
double square_two(rectangle rec1, rectangle rec2){
    double a = min((rec1.high - rec2.down), (rec2.high - rec1.down));
    double b = min((rec2.right - rec1.left), (rec1.right - rec2.left));
    if (a >=0 && b >= 0){
        return a * b;
    };
    return 0;
};

rectangle coord(rectangle rec1, rectangle rec2){
    //if ((rec1.left - rec2.left) * (rec1.high - rec2.high) < 0) {
        rectangle res_prom(std::max(rec1.left, rec2.left), std::min(rec1.high, rec2.high), std::min(rec1.right, rec2.right), std::max(rec1.down, rec2.down));
            
        return res_prom;
    //}
};

double square_of_intersection(std::vector <rectangle> rect){
    if (rect.size() == 0)
    {
        return 0;
    }
    else{
    double square = 1;
    rectangle sum = rect[0];
    for (int i = 1; i < rect.size(); i++){
        if (square_two(sum, rect[i]) > 0) {
            sum = coord(sum, rect[i]);
        }
        else
            return 0;
    }
    square = (sum.high - sum.down)*(sum.right - sum.left);
    return square;
    };
};

int main() {
    // Тест 1: Обычное пересечение
    std::cout << "=== Тест 1: Обычное пересечение ===" << std::endl;
    rectangle r1(0, 4, 4, 0);
    rectangle r2(2, 6, 6, 2);
    std::vector<rectangle> test1 = {r1, r2};
    double area1 = square_of_intersection(test1);
    std::cout << "Площадь пересечения: " << area1 << " (ожидается: 4.0)" << std::endl;
    std::cout << std::endl;
    

    std::cout << "2. Три прямоугольника: ";
    rectangle r3(1, 5, 5, 1);
    std::vector<rectangle> test2 = {r1, r2, r3};
    double area2 = square_of_intersection(test2);
    std::cout << area2 << " (ожидается: 4.0)" << std::endl;
    assert(std::abs(area2 - 4.0) < 1e-9);


    std::cout << "3. Нет пересечения: ";
    rectangle r4(0, 2, 2, 0);
    rectangle r5(3, 5, 5, 3);
    std::vector<rectangle> test3 = {r4, r5};
    double area3 = square_of_intersection(test3);
    std::cout << area3 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area3 - 0.0) < 1e-9);


     // Тест 4: Касание границ
    std::cout << "4. Касание границ: ";
    rectangle r6(0, 4, 4, 0);
    rectangle r7(4, 8, 8, 4);
    std::vector<rectangle> test4 = {r6, r7};
    double area4 = square_of_intersection(test4);
    std::cout << area4 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area4 - 0.0) < 1e-9);
    
    // Тест 5: Один внутри другого
    std::cout << "5. Один внутри другого: ";
    rectangle r8(0, 6, 6, 0);
    rectangle r9(1, 5, 5, 1);
    std::vector<rectangle> test5 = {r8, r9};
    double area5 = square_of_intersection(test5);
    std::cout << area5 << " (ожидается: 16.0)" << std::endl;
    assert(std::abs(area5 - 16.0) < 1e-9);
    

    // Тест 6: Полное совпадение прямоугольников
    std::cout << "6. Полное совпадение: ";
    rectangle r10(0, 4, 4, 0);
    rectangle r11(0, 4, 4, 0);
    std::vector<rectangle> test6 = {r10, r11};
    double area6 = square_of_intersection(test6);
    std::cout << area6 << " (ожидается: 16.0)" << std::endl;
    assert(std::abs(area6 - 16.0) < 1e-9);

    // Тест 7: Частичное пересечение по углу
    std::cout << "7. Пересечение по углу: ";
    rectangle r12(0, 4, 4, 0);
    rectangle r13(2, 6, 6, 2);
    std::vector<rectangle> test7 = {r12, r13};
    double area7 = square_of_intersection(test7);
    std::cout << area7 << " (ожидается: 4.0)" << std::endl;
    assert(std::abs(area7 - 4.0) < 1e-9);

    // Тест 8: Три прямоугольника с маленьким общим пересечением
    std::cout << "8. Три прямоугольника маленькое пересечение: ";
    rectangle r14(0, 5, 5, 0);
    rectangle r15(1, 4, 4, 1);
    rectangle r16(2, 3, 3, 2);
    std::vector<rectangle> test8 = {r14, r15, r16};
    double area8 = square_of_intersection(test8);
    std::cout << area8 << " (ожидается: 1.0)" << std::endl;
    assert(std::abs(area8 - 1.0) < 1e-9);



    // Тест 10: Цепочка пересечений
    std::cout << "10. Цепочка пересечений: ";
    rectangle r19(0, 3, 3, 0);
    rectangle r20(2, 5, 5, 2);
    rectangle r21(4, 7, 7, 4);
    std::vector<rectangle> test10 = {r19, r20, r21};
    double area10 = square_of_intersection(test10);
    std::cout << area10 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area10 - 0.0) < 1e-9);

    // Тест 11: Один прямоугольник (должна вернуться его площадь)
    std::cout << "11. Один прямоугольник: ";
    rectangle r22(0, 5, 5, 0);
    std::vector<rectangle> test11 = {r22};
    double area11 = square_of_intersection(test11);
    std::cout << area11 << " (ожидается: 25.0)" << std::endl;
    assert(std::abs(area11 - 25.0) < 1e-9);

    // Тест 12: Пустой вектор
    std::cout << "12. Пустой вектор: ";
    std::vector<rectangle> test12;
    double area12 = square_of_intersection(test12);
    std::cout << area12 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area12 - 0.0) < 1e-9);

    // Тест 13: Четыре прямоугольника с общим пересечением
    std::cout << "13. Четыре прямоугольника: ";
    rectangle r23(0, 6, 6, 0);
    rectangle r24(1, 5, 5, 1);
    rectangle r25(2, 4, 4, 2);
    rectangle r26(3, 3, 3, 3); // вырожденный
    std::vector<rectangle> test13 = {r23, r24, r25, r26};
    double area13 = square_of_intersection(test13);
    std::cout << area13 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area13 - 0.0) < 1e-9);

    // Тест 14: Прямоугольники с дробными координатами
    std::cout << "14. Дробные координаты: ";
    rectangle r27(0.5, 3.5, 3.5, 0.5);
    rectangle r28(1.5, 4.5, 4.5, 1.5);
    std::vector<rectangle> test14 = {r27, r28};
    double area14 = square_of_intersection(test14);
    std::cout << area14 << " (ожидается: 4.0)" << std::endl;
    assert(std::abs(area14 - 4.0) < 1e-9);

    // Тест 15: Большое количество прямоугольников
    std::cout << "15. Пять прямоугольников: ";
    rectangle r29(0, 10, 10, 0);
    rectangle r30(2, 8, 8, 2);
    rectangle r31(3, 7, 7, 3);
    rectangle r32(4, 6, 6, 4);
    rectangle r33(5, 5, 5, 5); // вырожденный
    std::vector<rectangle> test15 = {r29, r30, r31, r32, r33};
    double area15 = square_of_intersection(test15);
    std::cout << area15 << " (ожидается: 0.0)" << std::endl;
    assert(std::abs(area15 - 0.0) < 1e-9);


    // Тест 9: Пересечение крестом (исправленный)
std::cout << "9. Пересечение крестом: ";
rectangle r17(1, 4, 2, 0);   // вертикальный: ширина=2, высота=4  
rectangle r18(0, 2, 5, 1);   // горизонтальный: ширина=5, высота=1
std::vector<rectangle> test9 = {r17, r18};
double area9 = square_of_intersection(test9);
std::cout << area9 << " (ожидается: 1.0)" << std::endl;

    return 0;
}

////////////////////////////////////////////////////////////////////////////////////