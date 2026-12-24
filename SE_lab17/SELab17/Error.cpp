// Error.cpp
// Таблица и формирование ошибок лабораторной работы 17.

#include "Error.h"
#include <cstring>

namespace Error
{
    // Таблица всех ошибок (индекс = код ошибки)
    static ERROR errors[ERROR_MAX_ENTRY] =
    {
        ERROR_ENTRY(0,   "Недопустимый код ошибки"),
        ERROR_ENTRY(1,   "Системный сбой"),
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

        // ошибки лексического анализатора 
        ERROR_ENTRY(114, "Недопустимая лексема: последовательность символов не соответствует ни одному правилу языка SVV-2015"),
        ERROR_ENTRY(115, "Незакрытый строковый литерал: отсутствует закрывающая кавычка"),
        ERROR_ENTRY(116, "Переполнение целочисленного литерала (вне диапазона -2^31..2^31-1)"),
        ERROR_ENTRY(117, "Переполнение таблицы лексем (превышен LT_MAXSIZE)"),
        ERROR_ENTRY(118, "Переполнение таблицы идентификаторов (превышен TI_MAXSIZE)"),
        ERROR_ENTRY(119, "Слишком длинный строковый литерал (превышен TI_STR_MAXSIZE)"),
        ERROR_ENTRY(120, "Исходный файл слишком большой (превышен IN_MAX_LEN_TEXT)"),

        // 121 не используется: длинный идентификатор в ТИ по заданию 17-2
        // хранится усечённым до ID_MAXSIZE символов.
        ERROR_ENTRY_NODEF(121),
        ERROR_ENTRY_NODEF(122), ERROR_ENTRY_NODEF(123), ERROR_ENTRY_NODEF(124), ERROR_ENTRY_NODEF(125),
        ERROR_ENTRY_NODEF(126), ERROR_ENTRY_NODEF(127), ERROR_ENTRY_NODEF(128), ERROR_ENTRY_NODEF(129),
        ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),

        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),
        ERROR_ENTRY_NODEF100(600), ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

    // Создание ошибки по её коду из таблицы
    static ERROR makeFromTable(int id)
    {
        ERROR e;
        if (id < 0 || id >= ERROR_MAX_ENTRY)
            id = 0;

        e.id = errors[id].id;
        if (e.id < 0)
            e.id = id;

        strncpy_s(e.message, ERROR_MAXSIZE_MESSAGE,
            errors[id].message, ERROR_MAXSIZE_MESSAGE - 1);
        e.message[ERROR_MAXSIZE_MESSAGE - 1] = '\0';
        e.inext.line = -1;
        e.inext.col = -1;
        return e;
    }

    // Получить ошибку по коду
    ERROR geterror(int id)
    {
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
            return makeFromTable(0);

        return makeFromTable(id);
    }

    // Получить ошибку с координатами (строка, позиция)
    ERROR geterrorin(int id, int line, int col)
    {
        ERROR e;
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
            e = makeFromTable(0);
        else
            e = makeFromTable(id);

        e.inext.line = line;
        e.inext.col = col;
        return e;
    }
}
