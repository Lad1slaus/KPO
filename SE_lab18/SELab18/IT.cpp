#include "IT.h"
#include "Error.h"
#include <cstring>
#include <algorithm>

namespace IT
{
    IdTable Create(int size)
    {
        if (size <= 0 || size > TI_MAXSIZE)
        {
            throw Error::geterrorf(125, -1, -1,
                "Ёмкость таблицы идентификаторов: %d, допустимо от 1 до %d", size, TI_MAXSIZE);
        }

        IdTable table = {};
        table.maxsize = size;
        table.table = new Entry[static_cast<size_t>(size)]();
        return table;
    }

    void Add(IdTable& idtable, Entry entry)
    {
        if (idtable.table == nullptr || idtable.size < 0)
        {
            throw Error::geterrorf(1, -1, -1, "Таблица идентификаторов не инициализирована");
        }
        if (idtable.size >= idtable.maxsize)
        {
            throw Error::geterrorf(125, -1, -1,
                "В таблице идентификаторов уже %d записей, лимит %d. Не добавлена запись «%.*s»",
                idtable.size, idtable.maxsize, ID_MAXSIZE, entry.id);
        }
        idtable.table[idtable.size++] = entry;
    }

    Entry GetEntry(IdTable& idtable, int n)
    {
        if (idtable.table == nullptr || n < 0 || n >= idtable.size)
        {
            throw Error::geterrorf(1, -1, -1,
                "Запрошен идентификатор с индексом %d, записей в таблице: %d", n, idtable.size);
        }
        return idtable.table[n];
    }

    int IsId(IdTable& idtable, const char* id)
    {
        if (id == nullptr || idtable.table == nullptr)
        {
            return TI_NULLIDX;
        }

        char normalized[ID_MAXSIZE] = {};
        size_t length = (std::min)(strlen(id), static_cast<size_t>(ID_MAXSIZE));
        memcpy(normalized, id, length);

        for (int i = 0; i < idtable.size; ++i)
        {
            if (idtable.table[i].idtype != L &&
                memcmp(idtable.table[i].id, normalized, ID_MAXSIZE) == 0)
            {
                return i;
            }
        }
        return TI_NULLIDX;
    }

    void Delete(IdTable& idtable)
    {
        delete[] idtable.table;
        idtable.table = nullptr;
        idtable.size = 0;
        idtable.maxsize = 0;
    }
}
