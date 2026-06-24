#include <iostream>
#include <string>
#include <locale>

using namespace std;

typedef string code;
typedef string prov;
typedef string num;
typedef string owner;
typedef string tariff;
typedef bool internet;
typedef unsigned short minutes;
typedef double price; 


struct Phone {
    code c;
    prov p;
    num n;
};


struct Mobile {
    Phone phone;
    owner o;
    tariff t;
    internet i;
    minutes m;
    price pr; 

   
    bool operator==(const Mobile& other) const {
        return phone.c == other.phone.c &&
            phone.p == other.phone.p &&
            phone.n == other.phone.n;
    }


    bool operator<(const Mobile& other) const {
        return m < other.m;
    }


    bool operator>(const Mobile& other) const {
        return m > other.m;
    }

 
    bool operator<=(const Mobile& other) const {
        return pr <= other.pr;
    }
};


int main() {
    setlocale(LC_ALL, "rus");

    Mobile user1 = { {"+375", "МТС", "296123456"}, "Чел1", "Супер", true, 40, 10.5 };
    Mobile user2 = { {"+375", "Лайф", "337654321"}, "Чел2", "Все включено", false, 15, 8.0 };
    Mobile user3 = { {"+375", "А1", "259876543"}, "Чел3", "Включайся", true, 35, 12.0 };

    cout << "user1 == user2: " << (user1 == user2 ? "истина" : "ложь") << endl;

    cout << "user1 < user2: " << (user1 < user2 ? "истина" : "ложь") << endl;

    cout << "user1 > user2: " << (user1 > user2 ? "истина" : "ложь") << endl;

    cout << "user1 <= user2 (по цене): " << (user1 <= user2 ? "истина" : "ложь") << endl;

    cout << "user2 <= user3 (по цене): " << (user2 <= user3 ? "истина" : "ложь") << endl;

    return 0;
}