#include "In.h"
#include "Error.h"
#include <fstream>
#include <memory>

int default_code[256];

static void init_table()
{
    static bool initialized = false;
    if (initialized)
    {
        return;
    }

    static const int source[256] = IN_CODE_TABLE;
    for (int i = 0; i < 256; ++i)
    {
        default_code[i] = source[i];
    }
    initialized = true;
}

namespace In
{
    IN getin(wchar_t infile[])
    {
        init_table();

        IN result = {};
        for (int i = 0; i < 256; ++i)
        {
            result.code[i] = default_code[i];
        }

        std::unique_ptr<char[]> text(new char[IN_MAX_LEN_TEXT]);
        std::unique_ptr<int[]> sourceColumns(new int[IN_MAX_LEN_TEXT]());
        std::ifstream file(infile, std::ios::binary);
        if (!file.is_open())
        {
            throw Error::getfileerror(110, infile);
        }

        int position = 0;
        int line = 0;
        int column = 1;
        bool insideString = false;
        bool lineHasContent = false;
        bool previousWasSpace = false;
        char value = 0;

        while (file.get(value))
        {
            unsigned char symbol = static_cast<unsigned char>(value);
            int code = result.code[symbol];

            if (code == IN::F)
            {
                if (symbol >= 0x20 && symbol <= 0x7E)
                {
                    throw Error::geterrorf(111, line, column, "Символ «%c» запрещён алфавитом языка", symbol);
                }
                throw Error::geterrorf(111, line, column, "Запрещённый байт 0x%02X", static_cast<unsigned int>(symbol));
            }

            if (symbol == '\r')
            {
                ++result.ignor;
                continue;
            }

            if (symbol == '\n')
            {
                if (!insideString)
                {
                    while (position > 0 && text[position - 1] == ' ')
                    {
                        --position;
                        ++result.ignor;
                    }
                }

                if (position >= IN_MAX_LEN_TEXT - 1)
                {
                    throw Error::geterrorf(128, line, column,
                        "Предел после удаления лишних пробелов: %d байт", IN_MAX_LEN_TEXT - 1);
                }
                sourceColumns[position] = column;
                text[position++] = '\n';
                ++result.lines;
                ++line;
                column = 1;
                lineHasContent = false;
                previousWasSpace = false;
                continue;
            }

            if (code == IN::I)
            {
                ++result.ignor;
                ++column;
                continue;
            }

            if (symbol == '\t' || symbol == 0xA0)
            {
                if (!insideString)
                {
                    symbol = ' ';
                }
            }

            if (!insideString && symbol == ' ')
            {
                if (!lineHasContent || previousWasSpace)
                {
                    ++result.ignor;
                    ++column;
                    continue;
                }
                previousWasSpace = true;
            }
            else
            {
                previousWasSpace = false;
            }

            if (position >= IN_MAX_LEN_TEXT - 1)
            {
                throw Error::geterrorf(128, line, column,
                    "Предел после удаления лишних пробелов: %d байт", IN_MAX_LEN_TEXT - 1);
            }

            sourceColumns[position] = column;
            text[position++] = static_cast<char>(symbol);
            if (symbol == '\'')
            {
                insideString = !insideString;
            }
            if (symbol != ' ' || insideString)
            {
                lineHasContent = true;
            }
            ++column;
        }

        if (file.bad())
        {
            throw Error::getfileerror(114, infile);
        }

        if (!insideString)
        {
            while (position > 0 && text[position - 1] == ' ')
            {
                --position;
                ++result.ignor;
            }
        }

        text[position] = '\0';
        result.size = position;
        result.endLine = line;
        result.endColumn = column;
        result.lines = position == 0 ? 0 : result.lines + (text[position - 1] == '\n' ? 0 : 1);
        result.text = text.release();
        result.sourceColumns = sourceColumns.release();
        file.close();
        return result;
    }
}
