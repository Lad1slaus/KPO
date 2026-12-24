// In.cpp
// Реализация функции getin, а также writeout/writeouterror (

#include "In.h"
#include "Error.h"
#include <fstream>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <windows.h>
#undef IN
#undef OUT
#undef ERROR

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

    // Читает входной файл побайтно, проверяет каждый символ по переданной
    // таблице и формирует обработанный текст.
    IN getin(const wchar_t infile[], const int table[256])
    {
        IN result{};
        result.text = nullptr;
        result.size = 0;
        result.lines = 0;
        result.ignor = 0;
        memcpy(result.code, table, sizeof(int) * 256);

        char path[PARM_MAX_SIZE * 2]{};
        int len = WideCharToMultiByte(
            1251, 0, infile, -1, path, static_cast<int>(sizeof(path)),
            nullptr, nullptr);

        if (len <= 0 || len > static_cast<int>(sizeof(path)))
            throw ERROR_THROW(110);

        FILE* f = nullptr;
        fopen_s(&f, path, "rb");
        if (!f)
            throw ERROR_THROW(110);

        unsigned char* buffer = static_cast<unsigned char*>(malloc(IN_MAX_LEN_TEXT));
        if (!buffer)
        {
            fclose(f);
            throw ERROR_THROW(1);
        }

        int bufLen = 0;
        int line = 0;
        int col = 0;
        bool lastWasEndl = false;

        int ch;
        while ((ch = fgetc(f)) != EOF)
        {
            unsigned char uch = static_cast<unsigned char>(ch);
            int verdict = result.code[uch];

            if (verdict == IN::F)
            {
                free(buffer);
                fclose(f);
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
                    fclose(f);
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

        fclose(f);

        if (bufLen > 0 && !lastWasEndl)
            result.lines++;

        buffer[bufLen] = '\0';
        result.text = buffer;
        result.size = bufLen;

        return result;
    }

    // Обёртка для регрессионной совместимости с лаб. 14/15.
    IN getin(const wchar_t infile[])
    {
        static const int legacyTable[256] = IN_CODE_TABLE;
        return getin(infile, legacyTable);
    }

    // Записывает преобразованный текст в выходной файл.
    // Дополнительно убирает лишние пробелы: вне строковых литералов
    // последовательность пробелов превращается в один пробел, ведущие и
    // завершающие пробелы строки удаляются. Пробелы внутри '...' сохраняются.
    // Нормализация выполняется только при выводе, поэтому позиции ошибок
    // лексического анализатора остаются привязаны к тексту, который он разбирает.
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

    // Записывает в выходной файл информацию об ошибке.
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
