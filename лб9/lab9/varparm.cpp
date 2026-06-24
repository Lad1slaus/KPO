#include "Varparm.h"
#include <climits>
#include <cfloat>

namespace Varparm {
    // Произведение параметров
    int ivarparm(int n, ...) {
        int* p = &n + 1; // Указываем на первый аргумент после n
        int res = 1;
        for (int i = 0; i < n; i++) {
            res *= *p;
            p++; // Переход к следующему аргументу
        }
        return res;
    }

    // Максимум из параметров
    int svarparm(short n, ...) {
        // Указатель на первый аргумент после n. 
        // Внимание: аргументы в стек кладутся с выравниванием (обычно по 4 или 8 байт)
        int* p = (int*)&n + 1; // Указатель на первый аргумент
        int max_val = *p++;
        for (int i = 1; i < n; i++) {
            int current = *p++;
            if (current > max_val) max_val = current;
        }
        return max_val;
    }

    // Сумма float до терминатора FLT_MAX
    double fvarparm(float f, ...) {
        double sum = (double)f;
        // Float при передаче в (...) всегда продвигается до double
        double* p = (double*)(&f + 1);

        while (*p != (double)FLT_MAX) {
            sum += *p++;
        }
        return sum;
    }

    // Сумма double до терминатора DBL_MAX
    double dvarparm(double d, ...) {
        double sum = d;
        double* p = &d + 1;

        while (*p != DBL_MAX) {
            sum += *p++;
        }
        return sum;
    }
}
