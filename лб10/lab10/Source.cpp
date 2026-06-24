#include <algorithm>  
#include <iostream>   
#include <vector>     

int main()
{
    setlocale(LC_ALL, "Russian");

    std::vector<int> v{ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    // 1. Простой подсчёт: сколько раз число target1 встречается в векторе
    int target1 = 3;
    int num_items1 = std::count(v.begin(), v.end(), target1);
    std::cout << "число: " << target1 << " количество: " << num_items1 << '\n';

    // 2. Подсчёт элементов, удовлетворяющих условию (кратны 3)
    int num_items3 = std::count_if(v.begin(), v.end(), [](int i) {return i % 3 == 0; });
    std::cout << "количество элементов, кратных 3: " << num_items3 << '\n';
    std::cout << std::endl << " Лямбда, захват переменных" << std::endl;

    // 3. Лямбда ЗАХВАТЫВАЕТ i по значению [i] и сразу вызывается
    for (auto i : v)
        [i]() { if (i % 3 == 0) std::cout << i << " "; }();

    std::cout << std::endl << " Лямбда с параметрами" << std::endl;

    // 4. Лямбда принимает i как ПАРАМЕТР (пустой захват []), значение передаётся при вызове (i)
    for (auto i : v)
        [](auto i) { if (i % 3 == 0) std::cout << i << " "; }(i);

    std::cout << std::endl << " Лямбда без параметров" << std::endl;

    // 5. Если у лямбды нет параметров, круглые скобки () можно опустить
    for (auto i : v)
        [i] { if (i % 3 == 0) std::cout << i << " "; }();

}