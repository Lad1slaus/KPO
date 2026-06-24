#include "stdafx.h"
#include <iostream>
#include <locale>
#include "Dictionary.h"

#if defined(TEST_CREATE_01) + defined(TEST_CREATE_02) + defined(TEST_ADDENTRY_03) + \
    defined(TEST_ADDENTRY_04) + defined(TEST_GETENTRY_05) + defined(TEST_DELENTRY_06) + \
    defined(TEST_UPDENTRY_07) + defined(TEST_UPDENTRY_08) + defined(TEST_DICTIONARY) > 1
#error "Превышено количество макросов"
#endif

int main()
{
    setlocale(LC_ALL, "RU");

    try
    {
#ifdef TEST_CREATE_01
        Dictionary::Instance d1 = Dictionary::Create("ОченьОченьОченьДлинноеИмяСловаря", 5);
#endif

#ifdef TEST_CREATE_02
        Dictionary::Instance d1 = Dictionary::Create("Dict", 1000);
#endif

#ifndef TEST_CREATE_01
#ifndef TEST_CREATE_02
        Dictionary::Instance d1 = Dictionary::Create("Преподаватели", 5);
#endif
#endif

        Dictionary::Entry e1 = { 1, "Гладкий" };
        Dictionary::Entry e2 = { 2, "Веялкин" };
        Dictionary::Entry e3 = { 3, "Смелов" };
        Dictionary::Entry e4 = { 4, "Урбанович" };

#ifdef TEST_ADDENTRY_04
        Dictionary::Entry e5 = { 2, "Пацей" };
#else
        Dictionary::Entry e5 = { 5, "Пацей" };
#endif

        Dictionary::AddEntry(d1, e1);
        Dictionary::AddEntry(d1, e2);
        Dictionary::AddEntry(d1, e3);
        Dictionary::AddEntry(d1, e4);
        Dictionary::AddEntry(d1, e5);

#ifdef TEST_ADDENTRY_03
        Dictionary::AddEntry(d1, e5);
#endif

#ifdef TEST_GETENTRY_05
        Dictionary::Entry ex = Dictionary::GetEntry(d1, 999);
#else
        Dictionary::Entry ex = Dictionary::GetEntry(d1, 4);
#endif

#ifdef TEST_DELENTRY_06
        Dictionary::DelEntry(d1, 999);
#else
        Dictionary::DelEntry(d1, 2);
#endif

#ifdef TEST_UPDENTRY_08
        Dictionary::Entry newEntry = { 1, "Гурин" };
#else
        Dictionary::Entry newEntry = { 6, "Гурин" };
#endif

#ifdef TEST_UPDENTRY_07
        Dictionary::UpdEntry(d1, 999, newEntry);
#else
        Dictionary::UpdEntry(d1, 3, newEntry);
#endif

        Dictionary::Print(d1);

#ifdef TEST_DICTIONARY
        Dictionary::Instance d2 = Dictionary::Create("Студенты", 5);

        Dictionary::AddEntry(d2, { 1, "Иванов" });
        Dictionary::AddEntry(d2, { 2, "Петров" });
        Dictionary::AddEntry(d2, { 3, "Сидоров" });

        Dictionary::UpdEntry(d2, 3, { 3, "Николаев" });

        Dictionary::Print(d2);

        Dictionary::Delete(d2);
#endif

        Dictionary::Delete(d1);
    }
    catch (const char* e)
    {
        std::cout << e << std::endl;
    }

    return 0;
}