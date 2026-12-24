#include "LT.h"
#include "Error.h"

namespace LT
{
    LexTable Create(int size)
    {
        if (size <= 0 || size > LT_MAXSIZE)
        {
            throw Error::geterrorf(125, -1, -1,
                "Ёмкость таблицы лексем: %d, допустимо от 1 до %d", size, LT_MAXSIZE);
        }

        LexTable table = {};
        table.maxsize = size;
        table.table = new Entry[size]();
        return table;
    }

    void Add(LexTable& table, Entry entry)
    {
        if (table.table == nullptr || table.size < 0)
        {
            throw Error::geterrorf(1, entry.sn, entry.column, "Таблица лексем не инициализирована");
        }
        if (table.size >= table.maxsize)
        {
            throw Error::geterrorf(125, entry.sn, entry.column,
                "В таблице лексем уже %d записей, лимит %d. Не добавлена лексема «%s»",
                table.size, table.maxsize, entry.spelling);
        }
        table.table[table.size++] = entry;
    }

    Entry GetEntry(LexTable& table, int index)
    {
        if (table.table == nullptr || index < 0 || index >= table.size)
        {
            throw Error::geterrorf(1, -1, -1,
                "Запрошена лексема с индексом %d, записей в таблице: %d", index, table.size);
        }
        return table.table[index];
    }

    void Delete(LexTable& table)
    {
        delete[] table.table;
        table = {};
    }
}
