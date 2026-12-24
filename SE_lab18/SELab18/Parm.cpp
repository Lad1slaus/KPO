#include "Parm.h"
#include "Error.h"
#include <cwchar>
namespace Parm
{
    static void copyPath(wchar_t* destination, const wchar_t* value, const char* option)
    {
        const size_t length = wcslen(value);
        if (length >= PARM_MAX_SIZE)
        {
            throw Error::geterrorf(104, -1, -1,
                "Параметр %s: длина пути %zu символов, максимум %d",
                option, length, PARM_MAX_SIZE - 1);
        }
        wcscpy_s(destination, PARM_MAX_SIZE, value);
    }

    static void copyDefaultPath(wchar_t* destination, const wchar_t* input,
        const wchar_t* extension, const char* option)
    {
        const size_t length = wcslen(input) + wcslen(extension);
        if (length >= PARM_MAX_SIZE)
        {
            throw Error::geterrorf(104, -1, -1,
                "Путь по умолчанию для %s содержит %zu символов, максимум %d. Задайте этот параметр явно",
                option, length, PARM_MAX_SIZE - 1);
        }
        wcscpy_s(destination, PARM_MAX_SIZE, input);
        wcscat_s(destination, PARM_MAX_SIZE, extension);
    }

    PARM getparm(int argc, wchar_t* argv[])
    {
        PARM parm;
        parm.in[0] = L'\0';
        parm.out[0] = L'\0';
        parm.log[0] = L'\0';
        bool in_found = false;
        for (int i = 1; i < argc; ++i)
        {
            if (wcsstr(argv[i], PARM_IN) == argv[i])
            {
                const wchar_t* value = argv[i] + wcslen(PARM_IN);
                copyPath(parm.in, value, "-in");
                in_found = true;
            }
            else if (wcsstr(argv[i], PARM_OUT) == argv[i])
            {
                const wchar_t* value = argv[i] + wcslen(PARM_OUT);
                copyPath(parm.out, value, "-out");
            }
            else if (wcsstr(argv[i], PARM_LOG) == argv[i])
            {
                const wchar_t* value = argv[i] + wcslen(PARM_LOG);
                copyPath(parm.log, value, "-log");
            }
        }
        if (!in_found)
        {
            throw Error::geterrorf(100, -1, -1, "Формат: -in:<путь к исходному файлу>");
        }
        if (parm.in[0] == L'\0')
        {
            throw Error::geterrorf(100, -1, -1, "После -in: отсутствует путь к исходному файлу");
        }
        if (parm.out[0] == L'\0')
        {
            copyDefaultPath(parm.out, parm.in, PARM_OUT_DEFAULT_EXT, "-out");
        }
        if (parm.log[0] == L'\0')
        {
            copyDefaultPath(parm.log, parm.in, PARM_LOG_DEFAULT_EXT, "-log");
        }
        return parm;
    }
}
