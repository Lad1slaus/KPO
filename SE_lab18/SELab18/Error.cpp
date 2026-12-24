#include "Error.h"
#include <cstring>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <string>
namespace Error
{
    ERROR errors[ERROR_MAX_ENTRY] =
    {
        ERROR_ENTRY(0, "Недопустимый код ошибки"),
        ERROR_ENTRY(1, "Системный сбой"),
        ERROR_ENTRY_NODEF(2), ERROR_ENTRY_NODEF(3), ERROR_ENTRY_NODEF(4), ERROR_ENTRY_NODEF(5),
        ERROR_ENTRY_NODEF(6), ERROR_ENTRY_NODEF(7), ERROR_ENTRY_NODEF(8), ERROR_ENTRY_NODEF(9),
        ERROR_ENTRY_NODEF10(10), ERROR_ENTRY_NODEF10(20), ERROR_ENTRY_NODEF10(30), ERROR_ENTRY_NODEF10(40), ERROR_ENTRY_NODEF10(50),
        ERROR_ENTRY_NODEF10(60), ERROR_ENTRY_NODEF10(70), ERROR_ENTRY_NODEF10(80), ERROR_ENTRY_NODEF10(90),
        ERROR_ENTRY(100, "Параметр -in должен быть задан"),
        ERROR_ENTRY_NODEF(101), ERROR_ENTRY_NODEF(102), ERROR_ENTRY_NODEF(103),
        ERROR_ENTRY(104, "Превышена длина входного параметра"),
        ERROR_ENTRY_NODEF(105), ERROR_ENTRY_NODEF(106), ERROR_ENTRY_NODEF(107),
        ERROR_ENTRY_NODEF(108), ERROR_ENTRY_NODEF(109),
        ERROR_ENTRY(110, "Ошибка при открытии файла с исходным кодом (-in)"),
        ERROR_ENTRY(111, "Недопустимый символ в исходном файле (-in)"),
        ERROR_ENTRY(112, "Ошибка при создании файла протокола (-log)"),
        ERROR_ENTRY(113, "Ошибка при создании выходного файла (-out)"),
        ERROR_ENTRY(114, "Ошибка при чтении файла с исходным кодом (-in)"),
        ERROR_ENTRY(115, "Ошибка при записи выходного файла (-out)"),
        ERROR_ENTRY_NODEF(116), ERROR_ENTRY_NODEF(117), ERROR_ENTRY_NODEF(118), ERROR_ENTRY_NODEF(119),
        ERROR_ENTRY(120, "Неизвестная лексема"),
        ERROR_ENTRY(121, "Слишком длинный идентификатор"),
        ERROR_ENTRY(122, "Идентификатор совпадает с ключевым словом"),
        ERROR_ENTRY(123, "Недопустимый символ в исходном файле"),
        ERROR_ENTRY(124, "Незакрытая строка"),
        ERROR_ENTRY(125, "Превышен допустимый размер таблицы"),
        ERROR_ENTRY(126, "Переполнение целочисленного литерала"),
        ERROR_ENTRY(127, "Слишком длинная строка (максимум 255 символов)"),
        ERROR_ENTRY(128, "Слишком большой входной файл"), ERROR_ENTRY_NODEF(129),
        ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),
        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
        ERROR_ENTRY(600, "Неверная структура программы"),
        ERROR_ENTRY(601, "Ошибочный оператор"),
        ERROR_ENTRY(602, "Ошибка в выражении"),
        ERROR_ENTRY(603, "Ошибка в параметрах функции"),
        ERROR_ENTRY(604, "Ошибка в арифметическом выражении"),
        ERROR_ENTRY(605, "Ошибка в аргументах вызова функции"),
        ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607), ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
        ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640),
        ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680),
        ERROR_ENTRY_NODEF10(690),
        ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

    ERROR geterror(int id)
    {
        ERROR err;
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
        {
            id = 0;
        }
        bool found = false;
        for (size_t i = 0; i < sizeof(errors) / sizeof(errors[0]); ++i)
        {
            if (errors[i].id == id)
            {
                err.id = id;
                strcpy_s(err.message, errors[i].message);
                err.inext.line = -1;
                err.inext.col = -1;
                found = true;
                break;
            }
        }
        if (!found)
        {
            err.id = 0;
            strcpy_s(err.message, errors[0].message);
            err.inext.line = -1;
            err.inext.col = -1;
        }
        return err;
    }
    ERROR geterrorin(int id, int line, int col)
    {
        ERROR err = geterror(id);
        err.inext.line = line;
        err.inext.col = col;
        return err;
    }

    ERROR geterrorf(int id, int line, int col, const char* format, ...)
    {
        ERROR error = geterrorin(id, line, col);
        const size_t length = std::strlen(error.message);
        if (length + 2 < sizeof(error.message))
        {
            error.message[length] = '.';
            error.message[length + 1] = ' ';
            va_list args;
            va_start(args, format);
            std::vsnprintf(error.message + length + 2, sizeof(error.message) - length - 2, format, args);
            va_end(args);
        }
        return error;
    }

    ERROR getfileerror(int id, const wchar_t* path)
    {
        char name[ERROR_MAXSIZE_MESSAGE] = {};
        size_t converted = 0;
        if (path == nullptr || wcstombs_s(&converted, name, sizeof(name), path, _TRUNCATE) != 0)
        {
            return geterror(id);
        }
        return geterrorf(id, -1, -1, "Файл: «%s»", name);
    }

    static std::string tokenName(char code)
    {
        switch (code)
        {
        case '\0':
        case '$': return "конец файла";
        case 'm': return "«main»";
        case 'f': return "«function»";
        case 'd': return "«declare»";
        case 'r': return "«return»";
        case 'p': return "«print»";
        case 't': return "тип данных («integer» или «string»)";
        case 'i': return "идентификатор";
        case 'l': return "литерал (число или строка)";
        case 'v': return "арифметический оператор (+, -, * или /)";
        default: return std::string("«") + code + "»";
        }
    }

    ERROR getsyntaxerror(int id, int line, int col, char actual,
        const char* spelling, const char* expected)
    {
        const std::string actualText = actual != '\0' && spelling[0] != '\0'
            ? std::string("«") + spelling + "»"
            : tokenName(actual);
        if (expected[0] == '\0')
        {
            return geterrorf(id, line, col, "Не найдено допустимое продолжение, получено %s", actualText.c_str());
        }

        std::string expectedText;
        for (const char* token = expected; *token != '\0'; ++token)
        {
            if (token != expected)
            {
                expectedText += token[1] == '\0' ? " или " : ", ";
            }
            expectedText += tokenName(*token);
        }
        return geterrorf(id, line, col, "Ожидалось: %s. Получено: %s", expectedText.c_str(), actualText.c_str());
    }

    void format(const ERROR& error, char* buffer, size_t capacity)
    {
        if (error.inext.line < 0)
        {
            std::snprintf(buffer, capacity, "Ошибка %d: %s", error.id, error.message);
        }
        else if (error.inext.col > 0)
        {
            std::snprintf(buffer, capacity, "Ошибка %d, строка %d, столбец %d: %s",
                error.id, error.inext.line + 1, error.inext.col, error.message);
        }
        else
        {
            std::snprintf(buffer, capacity, "Ошибка %d, строка %d: %s",
                error.id, error.inext.line + 1, error.message);
        }
    }
}
