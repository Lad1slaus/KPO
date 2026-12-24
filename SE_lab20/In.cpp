#include "stdafx.h"

namespace In
{
    static std::string wtos(const wchar_t* src)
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

    IN getin(const wchar_t infile[])
    {
        static const int codetable[256] = IN_CODE_TABLE;
        return getin(infile, codetable);
    }

    IN getin(const wchar_t infile[], const int table[256])
    {
        IN result{};
        result.text = nullptr;
        result.size = 0;
        result.lines = 0;
        result.ignor = 0;
        memcpy(result.code, table, sizeof(int) * 256);

        FILE* f = nullptr;
        _wfopen_s(&f, infile, L"rb");
        if (!f)
            throw ERROR_THROW(110);

        // UTF-8 и Windows-1251 приводятся к кодировке языка SVV-2015.
        std::string source;
        int byte;
        while ((byte = fgetc(f)) != EOF)
            source.push_back(static_cast<char>(byte));
        fclose(f);

        if (source.compare(0, 3, "\xEF\xBB\xBF") == 0)
            source.erase(0, 3);

        if (!source.empty())
        {
            int wideLength = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS,
                source.data(), static_cast<int>(source.size()), nullptr, 0);
            if (wideLength > 0)
            {
                std::wstring wide(static_cast<size_t>(wideLength), L'\0');
                MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source.data(),
                    static_cast<int>(source.size()), &wide[0], wideLength);
                BOOL substituted = FALSE;
                int length = WideCharToMultiByte(1251, WC_NO_BEST_FIT_CHARS,
                    wide.data(), wideLength, nullptr, 0, nullptr, &substituted);
                if (length == 0 || substituted)
                    throw ERROR_THROW(111);
                std::string converted(static_cast<size_t>(length), '\0');
                WideCharToMultiByte(1251, WC_NO_BEST_FIT_CHARS, wide.data(),
                    wideLength, &converted[0], length, nullptr, &substituted);
                source = converted;
            }
        }

        unsigned char* buffer = static_cast<unsigned char*>(malloc(IN_MAX_LEN_TEXT));
        if (!buffer)
        {
            throw ERROR_THROW(1);
        }

        int bufLen = 0;
        int line = 0;
        int col = 0;
        bool lastWasEndl = false;

        for (unsigned char uch : source)
        {
            int verdict = result.code[uch];

            if (verdict == IN::F)
            {
                free(buffer);
                throw ERROR_THROW_IN(111, line + 1, col);
            }
            else if (verdict == IN::I)
            {
                result.ignor++;

                if (uch == static_cast<unsigned char>(IN_CODE_ENDL))
                {
                    line++;
                    col = 0;
                }
                else
                {
                    col++;
                }
            }
            else
            {
                unsigned char out = (verdict == IN::T)
                    ? uch
                    : static_cast<unsigned char>(verdict);

                if (bufLen >= IN_MAX_LEN_TEXT - 1)
                {
                    free(buffer);
                    throw ERROR_THROW_IN(120, line + 1, col);
                }

                buffer[bufLen++] = out;

                if (uch == static_cast<unsigned char>(IN_CODE_ENDL))
                {
                    result.lines++;
                    line++;
                    col = 0;
                }
                else
                {
                    col++;
                }
            }

            lastWasEndl = (uch == static_cast<unsigned char>(IN_CODE_ENDL));
        }

        if (bufLen > 0 && !lastWasEndl)
            result.lines++;

        buffer[bufLen] = '\0';
        result.text = buffer;
        result.size = bufLen;

        return result;
    }

    void writeout(const wchar_t outfile[], IN in)
    {
        std::string path = wtos(outfile);
        std::ofstream stream(
            path,
            std::ios::out | std::ios::binary | std::ios::trunc);

        if (!stream.is_open())
            throw ERROR_THROW(113);

        bool inString = false;
        bool pendingSpace = false;
        bool lineHasContent = false;

        for (int i = 0; i < in.size; i++)
        {
            unsigned char c = in.text[i];

            if (c == '|')
            {
                pendingSpace = false;
                stream.put('|');
                lineHasContent = false;
                continue;
            }

            if (c == '\'')
            {
                if (!inString && pendingSpace && lineHasContent)
                    stream.put(' ');

                pendingSpace = false;
                stream.put('\'');
                inString = !inString;
                lineHasContent = true;
                continue;
            }

            if (!inString && c == ' ')
            {
                if (lineHasContent)
                    pendingSpace = true;
                continue;
            }

            if (!inString && pendingSpace)
            {
                stream.put(' ');
                pendingSpace = false;
            }

            stream.put(static_cast<char>(c));
            lineHasContent = true;
        }

        stream.close();
    }

    void writeouterror(const wchar_t outfile[], Error::ERROR error)
    {
        std::string path = wtos(outfile);
        std::ofstream stream(
            path,
            std::ios::out | std::ios::binary | std::ios::trunc);

        if (!stream.is_open())
            throw ERROR_THROW(113);

        stream << "Ошибка " << error.id << ": " << error.message;

        if (error.inext.line >= 0 || error.inext.col >= 0)
            stream << ", строка " << error.inext.line
            << ", позиция " << error.inext.col;

        stream << "\n";
        stream.close();
    }
}
