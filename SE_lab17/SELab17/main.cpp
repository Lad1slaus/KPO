// main.cpp

#include <iostream>
#include <locale>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <exception>

#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "LT.h"
#include "IT.h"
#include "Lex.h"


#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef IN
#undef OUT
#undef ERROR

namespace In
{
    static const int svvTable[256] = IN_CODE_TABLE_SVV2015;
}

// wchar_t -> std::string 
// Буфер сначала создаётся с учётом '\0', после чего терминатор удаляется.

static std::string narrow(const wchar_t* src)
{
    if (!src)
        return std::string();

    int len = WideCharToMultiByte(
        1251, 0, src, -1, nullptr, 0, nullptr, nullptr);

    if (len <= 0)
        return std::string();

    std::string result(static_cast<size_t>(len), '\0');

    int converted = WideCharToMultiByte(
        1251, 0, src, -1, &result[0], len, nullptr, nullptr);

    if (converted <= 0)
        return std::string();

    if (!result.empty() && result.back() == '\0')
        result.pop_back();

    return result;
}

static void printError(const Error::ERROR& e)
{
    std::cout << "Ошибка " << e.id << ": " << e.message;

    if (e.inext.line >= 0 || e.inext.col >= 0)
        std::cout << ", строка " << e.inext.line
        << ", позиция " << e.inext.col;

    std::cout << std::endl;
}

static void tryWriteErrorFile(
    const Parm::PARM& parm,
    const Error::ERROR& e)
{
    try
    {
        In::writeouterror(parm.out, e);
        std::cout << "Информация об ошибке записана в файл: "
            << narrow(parm.out) << std::endl;
    }
    catch (Error::ERROR e2)
    {
        std::cout << "Дополнительно: не удалось записать файл ошибки ("
            << e2.id << ": " << e2.message << ")" << std::endl;
    }
}

int wmain(int argc, wchar_t* argv[])
{
    setlocale(LC_ALL, ".1251");
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Log::LOG log = Log::INITLOG;
    Parm::PARM parm{};
    bool haveParm = false;

    try
    {
        parm = Parm::getparm(argc, argv);
        haveParm = true;

        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        //  полная таблица символов SVV-2015.
        In::IN in = In::getin(parm.in, In::svvTable);
        Log::WriteIn(log, in);

        Lex::Result lex{};
        bool haveLex = false;

        try
        {
            lex = Lex::analyze(in);
            haveLex = true;

            Log::WriteLT(log, lex.lt);
            Log::WriteLTDetailed(log, lex.lt, lex.it);
            Log::WriteIT(log, lex.it);

            In::writeout(parm.out, in);

            std::cout << "Готово. Символов: " << in.size
                << ", строк: " << in.lines
                << ", пропущено: " << in.ignor
                << ", лексем: " << lex.lt.size
                << ", идентификаторов/литералов: " << lex.it.size
                << std::endl;
            std::cout << "Результат записан в файл: "
                << narrow(parm.out) << std::endl;
            std::cout << "Протокол записан в файл: "
                << narrow(parm.log) << std::endl;

            Lex::Delete(lex);
            free(in.text);
            Log::Close(log);
        }
        catch (Error::ERROR e)
        {
            Log::WriteError(log, e);

            if (haveLex)
                Lex::Delete(lex);

            free(in.text);

            printError(e);
            tryWriteErrorFile(parm, e);

            Log::Close(log);
        }
        catch (...)
        {
            if (haveLex)
                Lex::Delete(lex);

            free(in.text);
            throw;
        }
    }
    catch (Error::ERROR e)
    {
        Log::WriteError(log, e);
        Log::Close(log);

        printError(e);

        if (haveParm)
            tryWriteErrorFile(parm, e);
    }
    catch (const std::exception& ex)
    {
        std::cout << "Системная ошибка: " << ex.what() << std::endl;
        Log::Close(log);
    }
    catch (...)
    {
        std::cout << "Неизвестная ошибка" << std::endl;
        Log::Close(log);
    }

    system("pause");
    return 0;
}
