#include "stdafx.h"
#include "main.h"

int main() {
    setlocale(LC_ALL, "Russian");

    const int denRozhdeniya = 29;
    const int mesRozhdeniya = 02;

    string vvod;
    int den, mes, god, data;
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

        if (dataKorrektna(den, mes, god)) {
            vseOk = true;
        }
        else {
            cout << "Ошибка, Некорректная дата." << endl;
        }
    }

    if (visokos(god)) {
        cout << "Год " << god << " високосный" << endl;
    }
    else {
        cout << "Год " << god << " не високосный" << endl;
    }

    int dniVMesyace[] = { 31, visokos(god) ? 29 : 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31 };

    string nazvanieMesyaca[] = {
        "Январь","Февраль","Март","Апрель","Май","Июнь",
        "Июль","Август","Сентябрь","Октябрь","Ноябрь","Декабрь"
    };

    int nomerDnya = 0;
    for (int i = 0; i < mes - 1; i++) {
        nomerDnya += dniVMesyace[i];
    }
    nomerDnya += den;

    cout << "Номер текущего дня в году: " << nomerDnya << endl;

    cout << "Порядковый номер месяца: " << mes
        << " (" << nazvanieMesyaca[mes - 1] << ")" << endl;

    cout << "День рождения: " << denRozhdeniya << "." << mesRozhdeniya << endl;

    int dniDoRozhdeniya;
    int godRozhdeniya = god;

    if (den == denRozhdeniya && mes == mesRozhdeniya) {
        cout << "Сегодня день рождения!" << endl;
        dniDoRozhdeniya = 0;
    }
    else {

        int nomerDnyaRozhdeniya = 0;

        for (int i = 0; i < mesRozhdeniya - 1; i++) {
            nomerDnyaRozhdeniya += dniVMesyace[i];
        }

        nomerDnyaRozhdeniya += denRozhdeniya;

        if (nomerDnya < nomerDnyaRozhdeniya) {
            dniDoRozhdeniya = nomerDnyaRozhdeniya - nomerDnya;
        }
        else {
            int dneiVGodu = visokos(god) ? 366 : 365;
            int ostalosDnei = dneiVGodu - nomerDnya;

            int dniVMesyaceSledGod[] = { 31, visokos(god + 1) ? 29 : 28, 31, 30, 31, 30,
                                        31, 31, 30, 31, 30, 31 };

            int nomerDnyaRozhdeniyaSledGod = 0;

            for (int i = 0; i < mesRozhdeniya - 1; i++) {
                nomerDnyaRozhdeniyaSledGod += dniVMesyaceSledGod[i];
            }

            nomerDnyaRozhdeniyaSledGod += denRozhdeniya;

            dniDoRozhdeniya = ostalosDnei + nomerDnyaRozhdeniyaSledGod;
            godRozhdeniya = god + 1;
        }

        cout << "Дней до следующего дня рождения: " << dniDoRozhdeniya << endl;

        if (godRozhdeniya > god) {
            cout << "День рождения будет в " << godRozhdeniya << " году." << endl;
        }
    }


    cout << endl;
    cout << "Введите номер дня: " << endl;
    cin >> data;
    dataPoNomeruDnya(data, god);

    return 0;
}