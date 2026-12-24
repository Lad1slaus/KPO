// Parm.cpp
// Реализация функции getparm.

#include "Parm.h"
#include "Error.h"
#include <cwchar>
#include <tchar.h>

namespace Parm
{
    // Безопасное копирование строки
    static void safe_copy(wchar_t* dst, size_t dstSize, const wchar_t* src)
    {
        wcscpy_s(dst, dstSize, src);
    }

    // Безопасное добавление строки в конец
    static void safe_cat(wchar_t* dst, size_t dstSize, const wchar_t* src)
    {
        wcsncat_s(dst, dstSize, src, _TRUNCATE);
    }

    // Проверка ключа в НАЧАЛЕ аргумента, возврат значения после ключа
    static const wchar_t* matchKey(const wchar_t* arg, const wchar_t* key)
    {
        size_t klen = wcslen(key);
        if (wcsncmp(arg, key, klen) == 0)
            return arg + klen;
        return nullptr;
    }

    // Формирование имени по умолчанию
    static void makeDefaultName(wchar_t* dst, size_t dstSize,
        const wchar_t* infile, const wchar_t* ext)
    {
        if (wcslen(infile) + wcslen(ext) >= dstSize)
            throw ERROR_THROW(104);
        safe_copy(dst, dstSize, infile);  // Копируем имя входного файла
        safe_cat(dst, dstSize, ext);      // Добавляем расширение
    }

    // Разбор параметров командной строки
    PARM getparm(int argc, wchar_t* argv[])
    {
        PARM parm;
        parm.in[0] = L'\0';   
        parm.out[0] = L'\0'; 
        parm.log[0] = L'\0';  

        bool inSet = false;  
        bool outSet = false;  
        bool logSet = false;  

        for (int i = 1; i < argc; ++i)  // Пропускаем имя программы
        {
            const wchar_t* arg = argv[i];

            // Проверка длины аргумента
            if (wcslen(arg) >= PARM_MAX_SIZE)
                throw ERROR_THROW(104);

            const wchar_t* value;

            if ((value = matchKey(arg, PARM_IN)) != nullptr)  // -in
            {
                safe_copy(parm.in, PARM_MAX_SIZE, value);
                inSet = true;
            }
            else if ((value = matchKey(arg, PARM_OUT)) != nullptr)  // -out
            {
                safe_copy(parm.out, PARM_MAX_SIZE, value);
                outSet = true;
            }
            else if ((value = matchKey(arg, PARM_LOG)) != nullptr)  // -log
            {
                safe_copy(parm.log, PARM_MAX_SIZE, value);
                logSet = true;
            }
        }

        // -in обязателен
        if (!inSet || parm.in[0] == L'\0')
            throw ERROR_THROW(100);

        // -out по умолчанию: имя файла -in + ".out"
        if (!outSet || parm.out[0] == L'\0')
            makeDefaultName(parm.out, PARM_MAX_SIZE, parm.in, PARM_OUT_DEFAULT_EXT);

        // -log по умолчанию: имя файла -in + ".log"
        if (!logSet || parm.log[0] == L'\0')
            makeDefaultName(parm.log, PARM_MAX_SIZE, parm.in, PARM_LOG_DEFAULT_EXT);

        return parm;
    }
}