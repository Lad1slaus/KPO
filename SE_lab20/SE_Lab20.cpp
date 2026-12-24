#include "stdafx.h"
#include "PolishNotation.h"
#include <memory>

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
        const Parm::PARM parm = Parm::getparm(argc, argv);
        const In::IN in = In::getin(parm.in, In::svvTable);
        const std::unique_ptr<unsigned char, decltype(&free)> input(in.text, &free);

        Lex::Result result = Lex::analyze(in);
        const std::unique_ptr<Lex::Result, decltype([](Lex::Result* tables)
            { Lex::Delete(*tables); })> tables(&result);
        LT::Add(result.lt, LT::Entry('$', in.lines));
        LEX::LEX lex{result.lt, result.it};

        MFST::Mfst mfst(lex, GRB::getGreibach());
        const std::unique_ptr<GRBALPHABET[]> tape(mfst.lenta);
        bool success = mfst.start();

        if (success)
        {
            for (int i = 0; i + 1 < lex.lextable.size; ++i)
            {
                const char token = lex.lextable.table[i].lexema[0];
                if (token != LEX_ASSIGN && token != LEX_RETURN && token != LEX_PRINT)
                    continue;

                const int expression = i + 1;
                const bool converted = PolishNotation(expression, lex.lextable, lex.idtable);
                std::cout << expression << (converted
                    ? ": польская запись построена\n"
                    : ": польская запись не построена\n");
                success = success && converted;
            }
        }

        return success ? 0 : 1;
    }
    catch (const Error::ERROR& e)
    {
        std::cout << "Ошибка " << e.id << ": " << e.message << '\n';
        if (e.inext.line != -1)
            std::cout << "строка " << e.inext.line << ", позиция " << e.inext.col << '\n';
        return 1;
    }
}
