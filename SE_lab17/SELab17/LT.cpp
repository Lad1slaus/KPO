// LT.cpp
// Реализация таблицы лексем (лаб. 17-2).

#include "LT.h"
#include <cstdlib>
#include <cstring>

namespace LT
{
    // Создать таблицу лексем ёмкостью size
    LexTable Create(int size)
    {
        if (size <= 0 || size > LT_MAXSIZE)
            throw ERROR_THROW(1);  

        LexTable lt;
        lt.maxsize = size;
        lt.size = 0;
        lt.table = static_cast<Entry*>(malloc(sizeof(Entry) * size));
        if (!lt.table)
            throw ERROR_THROW(1);  

        return lt;
    }

    // Добавить строку в конец таблицы лексем
    void Add(LexTable& lextable, Entry entry)
    {
        if (lextable.size >= lextable.maxsize)
            throw ERROR_THROW(117); 

        lextable.table[lextable.size] = entry;
        lextable.size++;
    }

    // Получить строку таблицы лексем по номеру n (0-based)
    Entry GetEntry(LexTable& lextable, int n)
    {
        if (n < 0 || n >= lextable.size)
            throw ERROR_THROW(1);

        return lextable.table[n];
    }

    // Освободить память, занятую таблицей лексем
    void Delete(LexTable& lextable)
    {
        if (lextable.table)
        {
            free(lextable.table);
            lextable.table = nullptr;
        }
        lextable.size = 0;
        lextable.maxsize = 0;
    }
}
