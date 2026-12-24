#include "stdafx.h"

namespace In
{
    static const int svvTable[256] = IN_CODE_TABLE_SVV2015;
}

int _tmain(int argc, _TCHAR* argv[])
{
    setlocale(LC_ALL, "rus");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);

        In::IN in = In::getin(parm.in, In::svvTable);

        Lex::Result result = Lex::analyze(in);

        LEX::LEX lex;
        lex.lextable = result.lt;
        lex.idtable = result.it;
        LT::Add(lex.lextable, LT::Entry('$', in.lines));

        MFST_TRACE_START
        MFST::Mfst mfst(lex, GRB::getGreibach());
        mfst.start();
    }
    catch (Error::ERROR e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << std::endl;
        if (e.inext.line != -1)
            std::cout << "строка " << e.inext.line << ", позиция " << e.inext.col << std::endl;
    }

    system("pause");
    return 0;
}
