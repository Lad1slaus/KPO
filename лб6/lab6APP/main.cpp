
#include <iostream>
#include <locale>
#include "Dictionary.h"
#include "stdafx.h"
#include <Windows.h>
#if defined(TEST_CREATE_01) + defined(TEST_CREATE_02) + defined(TEST_ADDENTRY_03) + \
    defined(TEST_ADDENTRY_04) + defined(TEST_GETENTRY_05) + defined(TEST_GETENTRY_06) + \
    defined(TEST_UPDENTRY_07) + defined(TEST_UPDENTRY_08) + defined(TEST_DICTIONARY) > 1
#error "Нельзя определять более одного макроса!"
#endif

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    try
    {
#ifdef TEST_CREATE_01
        Dictionary::Instance d1 = Dictionary::Create("ОченьОченьОченьДлинноеИмяСловаря", 5);
#endif

#ifdef TEST_CREATE_02
        Dictionary::Instance d1 = Dictionary::Create("Dict", 1000);
#endif

#ifdef TEST_ADDENTRY_03
        Dictionary::Instance d1 = Dictionary::Create("Dict", 2);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::AddEntry(d1, { 2, "Второй" });
        Dictionary::AddEntry(d1, { 3, "Третий" });
#endif

#ifdef TEST_ADDENTRY_04
        Dictionary::Instance d1 = Dictionary::Create("Dict", 5);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::AddEntry(d1, { 1, "Дубликат" });
#endif

#ifdef TEST_GETENTRY_05
        Dictionary::Instance d1 = Dictionary::Create("Dict", 5);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::GetEntry(d1, 999);
#endif

#ifdef TEST_GETENTRY_06
        Dictionary::Instance d1 = Dictionary::Create("Dict", 5);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::DelEntry(d1, 999);
#endif

#ifdef TEST_UPDENTRY_07
        Dictionary::Instance d1 = Dictionary::Create("Dict", 5);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::UpdEntry(d1, 999, { 999, "Новый" });
#endif

#ifdef TEST_UPDENTRY_08
        Dictionary::Instance d1 = Dictionary::Create("Dict", 5);
        Dictionary::AddEntry(d1, { 1, "Первый" });
        Dictionary::AddEntry(d1, { 2, "Второй" });
        Dictionary::UpdEntry(d1, 1, { 2, "Дубликат" });
#endif

#ifdef TEST_DICTIONARY
        Dictionary::Instance d1 = Dictionary::Create("Преподаватели", 10);

        Dictionary::AddEntry(d1, { 1, "Гладкий" });
        Dictionary::AddEntry(d1, { 2, "Веялкин" });
        Dictionary::AddEntry(d1, { 3, "Смелов" });
        Dictionary::AddEntry(d1, { 4, "Урбанович" });
        Dictionary::AddEntry(d1, { 5, "Пацей" });
        Dictionary::AddEntry(d1, { 6, "Гурин" });
        Dictionary::AddEntry(d1, { 7, "Иванов" });

        Dictionary::Print(d1);

        Dictionary::Instance d2 = Dictionary::Create("Студенты", 10);

        Dictionary::AddEntry(d2, { 1, "Иванов" });
        Dictionary::AddEntry(d2, { 2, "Петров" });
        Dictionary::AddEntry(d2, { 3, "Сидоров" });
        Dictionary::AddEntry(d2, { 4, "Алексеев" });
        Dictionary::AddEntry(d2, { 5, "Смирнов" });
        Dictionary::AddEntry(d2, { 6, "Кузнецов" });
        Dictionary::AddEntry(d2, { 7, "Попов" });

        Dictionary::Print(d2);

        Dictionary::Delete(d1);
        Dictionary::Delete(d2);
#endif
    }
    catch (const char* e)
    {
        std::cout << e << std::endl;
    }

    return 0;
}