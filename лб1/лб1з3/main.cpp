#include "stdafx.h"
#include "main.h"
#include "stackTasks.h"

int main() {
    setlocale(LC_ALL, "Russian");

    const int denRozhdeniya = 21;
    const int mesRozhdeniya = 12;

    string vvod;
    int den, mes, god;
    bool vseOk = false;

    while (!vseOk) {

        cout << "Введите дату в формате DDMMGGGG: ";
        cin >> vvod;

        if (vvod.length() != 8) {
            cout << "Ошибка, Неверная длина строки." << endl;
            continue;
        }

        bool tolkoCifri = true;

        for (int i = 0; i < 8; i++) {
            if (vvod[i] < '0' || vvod[i] > '9') {
                tolkoCifri = false;
                break;
            }
        }

        if (!tolkoCifri) {
            cout << "Ошибка, В строке должны быть только цифры." << endl;
            continue;
        }

        den = stoi(vvod.substr(0, 2));
        mes = stoi(vvod.substr(2, 2));
        god = stoi(vvod.substr(4, 4));

        if (dataKorrektna(den, mes, god))
            vseOk = true;
        else
            cout << "Ошибка, Некорректная дата." << endl;
    }

    if (visokos(god))
        cout << "Год " << god << " високосный" << endl;
    else
        cout << "Год " << god << " не високосный" << endl;

    int dniVMesyace[] =
    { 31,visokos(god) ? 29 : 28,31,30,31,30,31,31,30,31,30,31 };

    int nomerDnya = 0;

    for (int i = 0; i < mes - 1; i++)
        nomerDnya += dniVMesyace[i];

    nomerDnya += den;

    cout << "Номер текущего дня в году: " << nomerDnya << endl;

    cout << "День рождения: " << denRozhdeniya << "." << mesRozhdeniya << endl;

    int dniDoRozhdeniya;

    int nomerRozhdeniya = nomerDnyaVGodu(denRozhdeniya, mesRozhdeniya, god);

    if (nomerDnya < nomerRozhdeniya)
        dniDoRozhdeniya = nomerRozhdeniya - nomerDnya;
    else
        dniDoRozhdeniya = (visokos(god) ? 366 : 365) - nomerDnya + nomerRozhdeniya;

    if (dniDoRozhdeniya == 0)
        cout << "Сегодня день рождения!" << endl;
    else
        cout << "Дней до следующего дня рождения: " << dniDoRozhdeniya << endl;

    cout << endl;
    cout << "Название месяца: " << nazvanieMesyaca(mes) << endl;

    int nomer;

    cout << "Введите номер дня в году: ";
    cin >> nomer;

    int d, m;

    dataPoNomeryDnya(nomer, god, d, m);

    cout << "Дата по номеру дня: " << d << "." << m << "." << god << endl;

    int d2, m2, g2;

    cout << "Введите вторую дату (день месяц год): ";
    cin >> d2 >> m2 >> g2;

    cout << "Разница между датами: "
        << raznicaVDnyah(den, mes, god, d2, m2, g2)
        << " дней" << endl;

    cout << "Часов между введенной датой и текущим моментом: "
        << raznicaVChasah(den, mes, god) << endl;

    return 0;
}