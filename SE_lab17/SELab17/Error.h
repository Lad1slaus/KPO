#pragma once

// Макросы для создания исключений
#define ERROR_THROW(id)            Error::geterror(id)              // Ошибка по коду
#define ERROR_THROW_IN(id, l, c)   Error::geterrorin(id, l, c)      // Ошибка с координатами

// Макросы для заполнения таблицы ошибок
#define ERROR_ENTRY(id, m)         {id, m, {-1, -1}}                // Запись: код, сообщение, координаты
#define ERROR_MAXSIZE_MESSAGE 200                                    // Макс. длина сообщения

// Неопределённая ошибка (код отрицательный). Скобки вокруг id обязательны: -(id+1), а не -id+1
#define ERROR_ENTRY_NODEF(id)      ERROR_ENTRY(-(id), "Неопределенная ошибка")

// 10 неопределённых ошибок подряд (id, id+1, ..., id+9)
#define ERROR_ENTRY_NODEF10(id)    ERROR_ENTRY_NODEF(id+0),ERROR_ENTRY_NODEF(id+1),ERROR_ENTRY_NODEF(id+2),ERROR_ENTRY_NODEF(id+3), \
                                    ERROR_ENTRY_NODEF(id+4),ERROR_ENTRY_NODEF(id+5),ERROR_ENTRY_NODEF(id+6),ERROR_ENTRY_NODEF(id+7), \
                                    ERROR_ENTRY_NODEF(id+8),ERROR_ENTRY_NODEF(id+9)

// 100 неопределённых ошибок подряд (10 блоков по 10)
#define ERROR_ENTRY_NODEF100(id)   ERROR_ENTRY_NODEF10(id+ 0),ERROR_ENTRY_NODEF10(id+10),ERROR_ENTRY_NODEF10(id+20),ERROR_ENTRY_NODEF10(id+30), \
                                    ERROR_ENTRY_NODEF10(id+40),ERROR_ENTRY_NODEF10(id+50),ERROR_ENTRY_NODEF10(id+60),ERROR_ENTRY_NODEF10(id+70), \
                                    ERROR_ENTRY_NODEF10(id+80),ERROR_ENTRY_NODEF10(id+90)

#define ERROR_MAX_ENTRY 1000  // Макс. количество ошибок в таблице

namespace Error
{
    // Структура ошибки
    struct ERROR
    {
        int  id;                             // Код ошибки
        char message[ERROR_MAXSIZE_MESSAGE]; // Текст сообщения
        struct IN                            // Координаты ошибки
        {
            int line;  // Строка
            int col;   // Позиция
        } inext;
    };

    ERROR geterror(int id);                              // Ошибка по коду
    ERROR geterrorin(int id, int line = -1, int col = -1);  // Ошибка с координатами
}
