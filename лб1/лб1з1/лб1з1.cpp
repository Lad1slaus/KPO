// лб1зд1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
using namespace std;

bool visokos(int god) {
    return (god % 4 == 0 && god % 100 != 0) || (god % 400 == 0);
}

bool dataKorrektna(int den, int mes, int god) {
    if (mes < 1 || mes > 12) return false;

    int dniVMesyace[] = { 31, visokos(god) ? 29 : 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31 };

    return (den >= 1 && den <= dniVMesyace[mes - 1]);
}

int main() {
    setlocale(LC_ALL, "Russian");

    string vvod;
    int den, mes, god;
    bool vseOk = false;

    while (!vseOk) {
        cout << "Введите дату в формате DDMMGGGG: ";
        cin >> vvod;

        if (vvod.length() != 8) {
            cout << "Ошибка!" << endl;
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
            cout << "Ошибка!" << endl;
            continue;
        }

        den = stoi(vvod.substr(0, 2));
        mes = stoi(vvod.substr(2, 2));
        god = stoi(vvod.substr(4, 4));

        if (dataKorrektna(den, mes, god)) {
            vseOk = true;
        }
        else {
            cout << "Ошибка!" << endl;
        }
    }

    if (visokos(god)) {
        cout << "Год " << god << " высокосный" << endl;
    }
    else {
        cout << "Год " << god << " не высокосный" << endl;
    }

    int dniVMesyace[] = { 31, visokos(god) ? 29 : 28, 31, 30, 31, 30,
                         31, 31, 30, 31, 30, 31 };

    int nomerDnya = 0;
    for (int i = 0; i < mes - 1; i++) {
        nomerDnya += dniVMesyace[i];
    }
    nomerDnya += den;

    cout << "Номер дня в году: " << nomerDnya << endl;

    int denRozhdeniya = 21;
    int mesRozhdeniya = 12;

    int nomerDnyaRozhdeniya = 0;
    for (int i = 0; i < mesRozhdeniya - 1; i++) {
        nomerDnyaRozhdeniya += dniVMesyace[i];
    }
    nomerDnyaRozhdeniya += denRozhdeniya;

    int dniDoRozhdeniya;

    if (nomerDnya <= nomerDnyaRozhdeniya) {
        dniDoRozhdeniya = nomerDnyaRozhdeniya - nomerDnya;
    }
    else {
        int dneiVGodu = visokos(god) ? 366 : 365;
        int dniPosleNovogoGoda = denRozhdeniya;
        for (int i = 0; i < mesRozhdeniya - 1; i++) {
            dniPosleNovogoGoda += 31;
        }
        dniDoRozhdeniya = (dneiVGodu - nomerDnya) + dniPosleNovogoGoda;
    }

    if (dniDoRozhdeniya == 0) {
        cout << "Сегодня день рождения!" << endl;
    }
    else {
        cout << "Дней до ближайшего др: " << dniDoRozhdeniya << endl;
    }

    return 0;
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
