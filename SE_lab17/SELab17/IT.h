#pragma once
// IT.h — таблица идентификаторов (лаб. 17-2, п.5).

#define ID_MAXSIZE       5
#define TI_MAXSIZE       4096
#define TI_INT_DEFAULT   0x00000000
#define TI_STR_DEFAULT   0x00
#define TI_NULLIDX       0xffffffff
#define TI_STR_MAXSIZE   255

namespace IT
{
    enum IDDATATYPE { INT = 1, STR = 2 };
    enum IDTYPE { V = 1, F = 2, P = 3, L = 4 };

    struct Entry
    {
        int        idxfirstLE;           // индекс первой лексемы в ТЛ
        char       id[ID_MAXSIZE];       // имя 
        IDDATATYPE iddatatype;           // тип данных
        IDTYPE     idtype;               // тип идентификатора
        union
        {
            int vint;                    // значение integer
            struct
            {
                unsigned char len;                   // длина строки
                char str[TI_STR_MAXSIZE - 1];        // символы строки
            } vstr;
        } value;
    };

    struct IdTable
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    IdTable Create(int size);
    void    Add(IdTable& idtable, Entry entry);
    Entry   GetEntry(IdTable& idtable, int n);
    int     IsId(IdTable& idtable, char id[ID_MAXSIZE]);
    void    Delete(IdTable& idtable);
}