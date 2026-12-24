#pragma once
// Lex.h

#include "In.h"
#include "LT.h"
#include "IT.h"

namespace Lex
{
    struct Result
    {
        LT::LexTable lt;   // таблица лексем
        IT::IdTable  it;   // таблица идентификаторов
    };

    // Выполнить лексический анализ предобработанного текста in.text/in.size.
    Result analyze(const In::IN& in);

    // Освободить память результата (таблицы ЛТ и ТИ)
    void Delete(Result& result);
}
