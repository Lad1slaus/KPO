#ifndef CALL_H
#define CALL_H

namespace Call {

    // cdecl все по значению, 3 параметра, возвращает сумму
    int __cdecl cdecl_sum(int a, int b, int c);

    // stdcall 1 по ссылке, 2 по значению, возвращает произведение
    int __stdcall stdcall_product(int& ref, int b, int c);

    // fastcall все по значению, 4 параметра, возвращает сумму
    int __fastcall fastcall_sum(int a, int b, int c, int d);

}

#endif