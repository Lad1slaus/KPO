#include <iostream>
#include "SE_Lab07.h"
#include <Windows.h>
using namespace std;
int main() {
    using namespace Call;
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);

    // cdecl
    int sum1 = cdecl_sum(2, 3, 4);
    std::cout << "__cdecl сумма (2+3+4) = " << sum1 << std::endl;
    int x = 2;
    // stdcall первый параметр по ссылке
    int prod = stdcall_product(x, 3, 4);  
    std::cout << "__stdcall произведение (2*3*4) = " << prod << std::endl;

    // fastcall
    int sum2 = fastcall_sum(2, 3, 4, 5);
    std::cout << "__fastcall сумма (2+3+4+5) = " << sum2 << std::endl;

    return 0;   
}