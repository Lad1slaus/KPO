#pragma once



#include "In.h"

#include "LT.h"

#include "IT.h"



namespace Lex

{

    struct Result

    {

        LT::LexTable lt;

        IT::IdTable  it;

    };



    Result analyze(const In::IN& in);

    void Delete(Result& result);

}



namespace LEX

{

    struct LEX

    {

        LT::LexTable lextable;

        IT::IdTable  idtable;

    };

}

