// лб4зд1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>

using namespace std;

typedef unsigned char day;
typedef unsigned char month;
typedef unsigned short year;

struct Date {
    day dd;
    month mm;
    year yyyy;

    bool operator==(const Date& other) const {
        return dd == other.dd && mm == other.mm && yyyy == other.yyyy;
    }

    bool operator<(const Date& other) const {
        if (yyyy != other.yyyy) return yyyy < other.yyyy;
        if (mm != other.mm) return mm < other.mm;
        return dd < other.dd;
    }

    bool operator>(const Date& other) const {
        return other < *this;
    }
};

int main() {
    setlocale(LC_ALL, "ru");

    Date date1 = { 7, 1, 1980 };
    Date date2 = { 7, 2, 1993 };
    Date date3 = { 7, 1, 1980 };

    if (date1 < date2) cout << "истина" << endl;
    else cout << "ложь" << endl;

    if (date1 > date2) cout << "истина" << endl;
    else cout << "ложь" << endl;

    if (date1 == date2) cout << "истина" << endl;
    else cout << "ложь" << endl;

    if (date1 == date3) cout << "истина" << endl;
    else cout << "ложь" << endl;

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
