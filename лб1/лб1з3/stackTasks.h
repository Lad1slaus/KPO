#pragma once
#include <string>

using namespace std;

string nazvanieMesyaca(int mes);

void dataPoNomeryDnya(int nomer, int god, int& den, int& mes);

int nomerDnyaVGodu(int den, int mes, int god);

int raznicaVDnyah(int d1, int m1, int g1, int d2, int m2, int g2);

double raznicaVChasah(int den, int mes, int god);