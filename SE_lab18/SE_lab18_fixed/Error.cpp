#include "stdafx.h"

namespace Error
{
    static ERROR errors[ERROR_MAX_ENTRY] =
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
        ERROR_ENTRY(114, "Недопустимая лексема: последовательность символов не соответствует ни одному правилу языка SVV-2015"),
        ERROR_ENTRY(115, "Незакрытый строковый литерал: отсутствует закрывающая кавычка"),
        ERROR_ENTRY(116, "Переполнение целочисленного литерала (вне диапазона -2^31..2^31-1)"),
        ERROR_ENTRY(117, "Переполнение таблицы лексем (превышен LT_MAXSIZE)"),
        ERROR_ENTRY(118, "Переполнение таблицы идентификаторов (превышен TI_MAXSIZE)"),
        ERROR_ENTRY(119, "Слишком длинный строковый литерал (превышен TI_STR_MAXSIZE)"),
        ERROR_ENTRY(120, "Исходный файл слишком большой (превышен IN_MAX_LEN_TEXT)"),
        ERROR_ENTRY_NODEF(121), ERROR_ENTRY_NODEF(122), ERROR_ENTRY_NODEF(123), ERROR_ENTRY_NODEF(124),
        ERROR_ENTRY_NODEF(125), ERROR_ENTRY_NODEF(126), ERROR_ENTRY_NODEF(127), ERROR_ENTRY_NODEF(128),
        ERROR_ENTRY_NODEF(129),
        ERROR_ENTRY_NODEF10(130), ERROR_ENTRY_NODEF10(140), ERROR_ENTRY_NODEF10(150),
        ERROR_ENTRY_NODEF10(160), ERROR_ENTRY_NODEF10(170), ERROR_ENTRY_NODEF10(180), ERROR_ENTRY_NODEF10(190),

        ERROR_ENTRY_NODEF100(200), ERROR_ENTRY_NODEF100(300), ERROR_ENTRY_NODEF100(400), ERROR_ENTRY_NODEF100(500),

        ERROR_ENTRY(600, "Неверная структура программы"),
        ERROR_ENTRY(601, "Ошибочный оператор"),
        ERROR_ENTRY(602, "Ошибка в выражении"),
        ERROR_ENTRY(603, "Ошибка в параметрах функции"),
        ERROR_ENTRY(604, "Ошибка в параметрах вызываемой функции"),
        ERROR_ENTRY_NODEF(605), ERROR_ENTRY_NODEF(606), ERROR_ENTRY_NODEF(607), ERROR_ENTRY_NODEF(608), ERROR_ENTRY_NODEF(609),
        ERROR_ENTRY_NODEF10(610), ERROR_ENTRY_NODEF10(620), ERROR_ENTRY_NODEF10(630), ERROR_ENTRY_NODEF10(640),
        ERROR_ENTRY_NODEF10(650), ERROR_ENTRY_NODEF10(660), ERROR_ENTRY_NODEF10(670), ERROR_ENTRY_NODEF10(680),
        ERROR_ENTRY_NODEF10(690),

        ERROR_ENTRY_NODEF100(700), ERROR_ENTRY_NODEF100(800), ERROR_ENTRY_NODEF100(900)
    };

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

    ERROR geterror(int id)
    {
        if (id <= 0 || id >= ERROR_MAX_ENTRY)
            return makeFromTable(0);

        return makeFromTable(id);
    }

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
