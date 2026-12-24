#include "stdafx.h"

namespace IT
{
    IdTable Create(int size)
    {
        if (size <= 0 || size > TI_MAXSIZE)
            throw ERROR_THROW(1);

        IdTable it;
        it.maxsize = size;
        it.size = 0;
        it.table = static_cast<Entry*>(malloc(sizeof(Entry) * size));
        if (!it.table)
            throw ERROR_THROW(1);

        return it;
    }

    void Add(IdTable& idtable, Entry entry)
    {
        if (idtable.size >= idtable.maxsize)
            throw ERROR_THROW(118);

        idtable.table[idtable.size] = entry;
        idtable.size++;
    }

    Entry GetEntry(IdTable& idtable, int n)
    {
        if (n < 0 || n >= idtable.size)
            throw ERROR_THROW(1);

        return idtable.table[n];
    }

    int IsId(IdTable& idtable, char id[ID_MAXSIZE])
    {
        for (int i = 0; i < idtable.size; i++)
        {
            if (idtable.table[i].idtype == V || idtable.table[i].idtype == F || idtable.table[i].idtype == P)
            {
                if (memcmp(idtable.table[i].id, id, ID_MAXSIZE) == 0)
                    return i;
            }
        }
        return static_cast<int>(TI_NULLIDX);
    }

    void Delete(IdTable& idtable)
    {
        if (idtable.table)
        {
            free(idtable.table);
            idtable.table = nullptr;
        }
        idtable.size = 0;
        idtable.maxsize = 0;
    }
}
