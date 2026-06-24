#include "denPoNomeru.h"
#include "visokos.h"
#include <iostream>

using namespace std;

void dataPoNomeruDnya(int nomerDnya, int god)
{
    int dniVMesyace[] = {
        31,
        visokos(god) ? 29 : 28,
        31,30,31,30,
        31,31,30,31,30,31
    };

    string nazvanieMesyaca[] = {
        "Январь","Февраль","Март","Апрель","Май","Июнь",
        "Июль","Август","Сентябрь","Октябрь","Ноябрь","Декабрь"
    };

    int mes = 0;

    while (mes < 12 && nomerDnya > dniVMesyace[mes]) {
        nomerDnya -= dniVMesyace[mes];
        mes++;
    }

    if (mes >= 12) {
        cout << "Ошибка: неверный номер дня" << endl;
        return;
    }

    cout << "Дата: " << nomerDnya << " "
        << nazvanieMesyaca[mes] << " "
        << god << endl;
}