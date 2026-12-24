#include "stdafx.h"

namespace Parm
{
    static void safe_copy(wchar_t* dst, size_t dstSize, const wchar_t* src)
    {
        wcscpy_s(dst, dstSize, src);
    }

    static void safe_cat(wchar_t* dst, size_t dstSize, const wchar_t* src)
    {
        wcsncat_s(dst, dstSize, src, _TRUNCATE);
    }

    static const wchar_t* matchKey(const wchar_t* arg, const wchar_t* key)
    {
        size_t klen = wcslen(key);
        if (wcsncmp(arg, key, klen) == 0)
            return arg + klen;
        return nullptr;
    }

    static void makeDefaultName(wchar_t* dst, size_t dstSize,
        const wchar_t* infile, const wchar_t* ext)
    {
        if (wcslen(infile) + wcslen(ext) >= dstSize)
            throw ERROR_THROW(104);
        safe_copy(dst, dstSize, infile);
        safe_cat(dst, dstSize, ext);
    }

    PARM getparm(int argc, wchar_t* argv[])
    {
        PARM parm;
        parm.in[0] = L'\0';
        parm.out[0] = L'\0';
        parm.log[0] = L'\0';

        bool inSet = false;
        bool outSet = false;
        bool logSet = false;

        for (int i = 1; i < argc; ++i)
        {
            const wchar_t* arg = argv[i];

            if (wcslen(arg) >= PARM_MAX_SIZE)
                throw ERROR_THROW(104);

            const wchar_t* value;

            if ((value = matchKey(arg, PARM_IN)) != nullptr)
            {
                safe_copy(parm.in, PARM_MAX_SIZE, value);
                inSet = true;
            }
            else if ((value = matchKey(arg, PARM_OUT)) != nullptr)
            {
                safe_copy(parm.out, PARM_MAX_SIZE, value);
                outSet = true;
            }
            else if ((value = matchKey(arg, PARM_LOG)) != nullptr)
            {
                safe_copy(parm.log, PARM_MAX_SIZE, value);
                logSet = true;
            }
        }

        if (!inSet || parm.in[0] == L'\0')
            throw ERROR_THROW(100);

        if (!outSet || parm.out[0] == L'\0')
            makeDefaultName(parm.out, PARM_MAX_SIZE, parm.in, PARM_OUT_DEFAULT_EXT);

        if (!logSet || parm.log[0] == L'\0')
            makeDefaultName(parm.log, PARM_MAX_SIZE, parm.in, PARM_LOG_DEFAULT_EXT);

        return parm;
    }
}
