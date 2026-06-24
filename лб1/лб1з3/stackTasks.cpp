#include "stdafx.h"
#include "stackTasks.h"
#include "visokos.h"
#include <ctime>

string nazvanieMesyaca(int mes)
{
    string m[12] =
    { "Январь","Февраль","Март","Апрель","Май","Июнь",
     "Июль","Август","Сентябрь","Октябрь","Ноябрь","Декабрь" };

    if (mes >= 1 && mes <= 12)
        return m[mes - 1];

    return "Ошибка";
}

void dataPoNomeryDnya(int nomer, int god, int& den, int& mes)
{
    int dni[] =
    { 31,visokos(god) ? 29 : 28,31,30,31,30,31,31,30,31,30,31 };

    mes = 1;

    while (nomer > dni[mes - 1])
    {
        nomer -= dni[mes - 1];
        mes++;
    }

    den = nomer;
}

int nomerDnyaVGodu(int den, int mes, int god)
{
    int dni[] =
    { 31,visokos(god) ? 29 : 28,31,30,31,30,31,31,30,31,30,31 };

    int n = den;

    for (int i = 0; i < mes - 1; i++)
        n += dni[i];

    return n;
}

int raznicaVDnyah(int d1, int m1, int g1, int d2, int m2, int g2)
{
    int n1 = nomerDnyaVGodu(d1, m1, g1);
    int n2 = nomerDnyaVGodu(d2, m2, g2);

    return abs(n1 - n2);
}

double raznicaVChasah(int den, int mes, int god)
{
    time_t now = time(0);

    tm data = {};
    data.tm_mday = den;
    data.tm_mon = mes - 1;
    data.tm_year = god - 1900;

    time_t vved = mktime(&data);

    double sec = difftime(now, vved);

    return sec / 3600.0;
}