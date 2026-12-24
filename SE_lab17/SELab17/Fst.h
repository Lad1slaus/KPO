#pragma once
#include <cstddef>

namespace FST
{
    struct RELATION
    {
        char  symbol;   // символ перехода
        short nnode;    // номер смежной вершины

        RELATION(char c = 0x00, short ns = 0);
    };

    struct NODE
    {
        short     n_relation;   // число рЄбер
        RELATION* relations;    // массив рЄбер

        NODE();
        NODE(short n, RELATION rel, ...);
    };

    struct FST
    {
        char* string;    // цепочка (0x00-терминированна€)
        short  position;  // текуща€ позици€
        short  nstates;   // число состо€ний
        NODE* nodes;     // граф: [0] Ч начальное, [nstates-1] Ч конечное
        short* rstates;   // возможные состо€ни€ на текущей позиции

        FST(char* s, short ns, NODE n, ...);
    };

    bool execute(FST& fst);
}