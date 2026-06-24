#include "SE_Lab07.h"

namespace Call {

    int __cdecl cdecl_sum(int a, int b, int c) {
        return a + b + c;
    }

    int __stdcall stdcall_product(int& ref, int b, int c) {
        return ref * b * c;
    }

    int __fastcall fastcall_sum(int a, int b, int c, int d) {
        return a + b + c + d;
    }

}