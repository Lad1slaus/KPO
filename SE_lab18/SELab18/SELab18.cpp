#include <iostream>
#include <locale>
#include <memory>
#include <exception>
#include <new>
#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lex.h"
#include "GRB.h"
#include "MFST.h"

static void reportError(Log::LOG log, const Error::ERROR& error)
{
    Log::WriteError(log, error);
    char message[ERROR_MAXSIZE_FORMATTED] = {};
    Error::format(error, message, sizeof(message));
    std::cerr << message << std::endl;
}

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, "Russian");
    Log::LOG log = Log::INITLOG;
    int exitCode = 0;

    try
    {
        Parm::PARM parm = Parm::getparm(argc, argv);
        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        In::IN input = In::getin(parm.in);
        std::unique_ptr<char[]> inputOwner(input.text);
        std::unique_ptr<int[]> inputColumnOwner(input.sourceColumns);
        Out::writeOut(parm.out, input);
        Log::WriteIn(log, input);

        LT::LexTable lexicalTable = LT::Create(LT_MAXSIZE);
        std::unique_ptr<LT::Entry[]> lexicalTableOwner(lexicalTable.table);

        IT::IdTable identifierTable = IT::Create(TI_MAXSIZE);
        std::unique_ptr<IT::Entry[]> identifierTableOwner(identifierTable.table);

        Lexer::lexicalAnalysis(input, lexicalTable, identifierTable);
        GRB::Greibach grammar = GRB::getGreibach();
        LEX::LEX lexicalResult = { lexicalTable, identifierTable };
        bool syntaxValid = false;

        {
            MFST::Mfst parser(lexicalResult, grammar);
            syntaxValid = parser.start();
            if (!syntaxValid)
            {
                Log::WriteError(log, parser.getLastError());
            }
        }

        Log::WriteLexTable(log, lexicalTable);
        Log::WriteIdTable(log, identifierTable);

        lexicalTable.table = nullptr;
        identifierTable.table = nullptr;
        LT::Delete(lexicalTable);
        IT::Delete(identifierTable);

        if (!syntaxValid)
        {
            exitCode = 1;
        }
    }
    catch (const Error::ERROR& error)
    {
        reportError(log, error);
        exitCode = 1;
    }
    catch (const std::bad_array_new_length&)
    {
        reportError(log, Error::geterrorf(1, -1, -1, "Недопустимый размер динамического массива"));
        exitCode = 1;
    }
    catch (const std::bad_alloc&)
    {
        reportError(log, Error::geterrorf(1, -1, -1, "Не удалось выделить память"));
        exitCode = 1;
    }
    catch (const std::exception&)
    {
        reportError(log, Error::geterrorf(1, -1, -1, "При выполнении программы возникло непредвиденное исключение"));
        exitCode = 1;
    }

    Log::Close(log);
    return exitCode;
}
