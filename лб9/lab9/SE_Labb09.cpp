#include <iostream>
#include "Varparm.h"
#include <cfloat>

int main() {
    using namespace Varparm;

    // Примеры для ivarparm (1, 2, 3, 7 параметров)
    std::cout << ivarparm(1, 5) << std::endl;
    std::cout << ivarparm(2, 5, 2) << std::endl;
    std::cout << ivarparm(3, 5, 2, 3) << std::endl;
    std::cout << ivarparm(7, 1, 2, 3, 4, 5, 6, 7) << std::endl;

    // Примеры для svarparm (1, 2, 3, 7 параметров)
    std::cout << svarparm(1, 2) << std::endl;
    std::cout << svarparm(2, 8, 2) << std::endl;
    std::cout << svarparm(3, 5, 2, 10) << std::endl;
    std::cout << svarparm(7, 1, 2, 3, 4, 5, 6, 7) << std::endl;

    // Для fvarparm (обязательно в конце FLT_MAX)
    std::cout << fvarparm(1.1f, FLT_MAX) << std::endl;
    std::cout << fvarparm(1.0f, 2.0f, 100.0f, FLT_MAX) << std::endl;

    // Для dvarparm (обязательно в конце DBL_MAX)
    std::cout << dvarparm(1.1f, DBL_MAX) << std::endl;
    std::cout << dvarparm(1.1f, 2.2f, DBL_MAX) << std::endl;

    return 0;
}
