#include "stdafx.h"

namespace LT
{
    LexTable Create(int size)
    {
        if (size <= 0 || size > LT_MAXSIZE)
            throw ERROR_THROW(1);

        LexTable lt;
        lt.maxsize = size;
        lt.size = 0;
        lt.table = new Entry[size];
        if (!lt.table)
            throw ERROR_THROW(1);

        return lt;
    }

    void Add(LexTable& lextable, Entry entry)
    {
        if (lextable.size >= lextable.maxsize)
            throw ERROR_THROW(117);

        lextable.table[lextable.size] = entry;
        lextable.size++;
    }

    Entry GetEntry(LexTable& lextable, int n)
    {
        if (n < 0 || n >= lextable.size)
            throw ERROR_THROW(1);

        return lextable.table[n];
    }

    void Delete(LexTable& lextable)
    {
        if (lextable.table)
        {
            delete[] lextable.table;
            lextable.table = nullptr;
        }
        lextable.size = 0;
        lextable.maxsize = 0;
    }
}
