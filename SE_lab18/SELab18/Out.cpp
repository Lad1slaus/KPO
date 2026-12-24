#include "Out.h"
#include <cstdarg>
#include <cstdio>
#include <fstream>

namespace Out
{
    void writeConsole(const char* format, ...)
    {
        va_list args;
        va_start(args, format);
        std::vprintf(format, args);
        va_end(args);
        std::fflush(stdout);
    }

    void writeOut(const wchar_t* outFile, const In::IN& in, const Error::ERROR& error)
    {
        std::ofstream fout(outFile, std::ios::out | std::ios::trunc);
        if (!fout.is_open())
        {
            throw Error::getfileerror(113, outFile);
        }
        if (error.id == 0 && in.text != nullptr)
        {
            fout << in.text;
        }
        else
        {
            char message[ERROR_MAXSIZE_FORMATTED] = {};
            Error::format(error, message, sizeof(message));
            fout << message << std::endl;
        }
        fout.close();
        if (fout.fail())
        {
            throw Error::getfileerror(115, outFile);
        }
    }
}
