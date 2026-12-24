#include "Log.h"
#include <cstdarg>
#include <cstring>
#include <cstdio>
#include <ctime>
#include <iostream>
#include <string>

#include <windows.h>
#undef IN
#undef OUT
#undef ERROR

namespace Log
{
    //Начало
    const LOG INITLOG{ L"", nullptr };

    //Преобразование
    static std::string wtos(const wchar_t* src)
    {
        if (!src)
            return std::string();

        int len = WideCharToMultiByte(
            1251, 0, src, -1,
            nullptr, 0, nullptr, nullptr);

        if (len <= 0)
            return std::string();

        std::string result(len, '\0');

        int written = WideCharToMultiByte(
            1251, 0, src, -1,
            &result[0], len, nullptr, nullptr);

        if (written <= 0)
            return std::string();

        result.resize(written - 1);
        return result;
    }

    //Открытие
    LOG getlog(const wchar_t logfile[])
    {
        LOG log{};

        wcsncpy_s(
            log.logfile,
            PARM_MAX_SIZE,
            logfile,
            PARM_MAX_SIZE - 1);

        log.logfile[PARM_MAX_SIZE - 1] = L'\0';

        std::string path = wtos(logfile);

        std::ofstream* stream = new std::ofstream(
            path,
            std::ios::out |
            std::ios::binary |
            std::ios::app);

        if (!stream->is_open())
        {
            delete stream;
            throw ERROR_THROW(112);
        }

        log.stream = stream;
        return log;
    }

    //Запись
    void WriteLine(LOG log, const char* c, ...)
    {
        std::string line;

        va_list args;
        va_start(args, c);

        const char* cur = c;

        while (cur != nullptr && cur[0] != '\0')
        {
            line += cur;
            cur = va_arg(args, const char*);
        }

        va_end(args);

        if (log.stream && log.stream->is_open())
            (*log.stream) << line;
    }

    //Запись
    void WriteLine(LOG log, const wchar_t* c, ...)
    {
        std::string line;

        va_list args;
        va_start(args, c);

        const wchar_t* cur = c;

        while (cur != nullptr && cur[0] != L'\0')
        {
            line += wtos(cur);
            cur = va_arg(args, const wchar_t*);
        }

        va_end(args);

        if (log.stream && log.stream->is_open())
            (*log.stream) << line;
    }

    //Заголовок
    void WriteLog(LOG log)
    {
        std::time_t t = std::time(nullptr);

        std::tm tmBuf{};
        localtime_s(&tmBuf, &t);

        char buf[64];

        strftime(
            buf,
            sizeof(buf),
            "%d.%m.%Y %H:%M:%S",
            &tmBuf);

        if (log.stream && log.stream->is_open())
        {
            (*log.stream)
                << "---- Протокол ------ "
                << buf
                << " -----------------\n";
        }
    }

    //Параметры
    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (!log.stream || !log.stream->is_open())
            return;

        (*log.stream) << "---- Параметры ------\n";
        (*log.stream) << "-in: " << wtos(parm.in) << "\n";
        (*log.stream) << "-out: " << wtos(parm.out) << "\n";
        (*log.stream) << "-log: " << wtos(parm.log) << "\n";
    }

    //Исходные данные
    void WriteIn(LOG log, In::IN in)
    {
        if (!log.stream || !log.stream->is_open())
            return;

        (*log.stream) << "---- Исходные данные ------\n";
        (*log.stream) << "Количество символов: " << in.size << "\n";
        (*log.stream) << "Проигнорировано    : " << in.ignor << "\n";
        (*log.stream) << "Количество строк   : " << in.lines << "\n";
    }

    //Таблица лексем
    void WriteLT(LOG log, LT::LexTable& lt)
    {
        if (!log.stream || !log.stream->is_open())
            return;

        (*log.stream) << "---- Таблица лексем ------\n";

        int i = 0;

        while (i < lt.size)
        {
            LT::Entry first = LT::GetEntry(lt, i);

            int sn = first.sn;

            char numbuf[16];

            snprintf(
                numbuf,
                sizeof(numbuf),
                "%02d ",
                sn);

            std::string line = numbuf;

            while (i < lt.size &&
                LT::GetEntry(lt, i).sn == sn)
            {
                LT::Entry e = LT::GetEntry(lt, i);

                line += e.lexema[0];

                i++;
            }

            (*log.stream) << line << "\n";
        }
    }

    //Подробная таблица
    void WriteLTDetailed(
        LOG log,
        LT::LexTable& lt,
        IT::IdTable& it)
    {
        if (!log.stream || !log.stream->is_open())
            return;

        (*log.stream) << "---- Таблица лексем (подробно) ------\n";
        (*log.stream) << "№     строка   значение\n";

        for (int i = 0; i < lt.size; i++)
        {
            LT::Entry e = LT::GetEntry(lt, i);

            std::string value;

            if (e.idxTI != static_cast<int>(LT_TI_NULLIDX))
            {
                IT::Entry ie =
                    IT::GetEntry(it, e.idxTI);

                if (ie.idtype == IT::L)
                {
                    if (ie.iddatatype == IT::INT)
                    {
                        value =
                            std::to_string(
                                ie.value.vint);
                    }
                    else
                    {
                        value = std::string(
                            ie.value.vstr.str,
                            static_cast<unsigned char>(
                                ie.value.vstr.len));
                    }
                }
                else
                {
                    char idbuf[ID_MAXSIZE + 1] = { 0 };

                    memcpy(
                        idbuf,
                        ie.id,
                        ID_MAXSIZE);

                    value = idbuf;
                }
            }
            else
            {
                value =
                    std::string(
                        1,
                        e.lexema[0]);
            }

            char line[300];

            snprintf(
                line,
                sizeof(line),
                "%-5d %-8d %s",
                i,
                e.sn,
                value.c_str());

            (*log.stream) << line << "\n";
        }
    }

    //Таблица идентификаторов
    void WriteIT(LOG log, IT::IdTable& it)
    {
        if (!log.stream || !log.stream->is_open())
            return;

        (*log.stream)
            << "---- Таблица идентификаторов ------\n";

        (*log.stream)
            << "№   idxLE  тип     данные   идентификатор/значение\n";

        for (int i = 0; i < it.size; i++)
        {
            IT::Entry e = IT::GetEntry(it, i);

            const char* typeName =
                (e.idtype == IT::V) ? "перем." :
                (e.idtype == IT::F) ? "функц." :
                (e.idtype == IT::P) ? "парам." :
                "литер.";

            const char* dataName =
                (e.iddatatype == IT::INT)
                ? "integer"
                : "string";

            char value[512] = { 0 };

            if (e.idtype == IT::L)
            {
                if (e.iddatatype == IT::INT)
                {
                    snprintf(
                        value,
                        sizeof(value),
                        "%d",
                        e.value.vint);
                }
                else
                {
                    int len =
                        static_cast<unsigned char>(
                            e.value.vstr.len);

                    if (len > TI_STR_MAXSIZE - 1)
                        len = TI_STR_MAXSIZE - 1;

                    snprintf(
                        value,
                        sizeof(value),
                        "\"%.*s\"",
                        len,
                        e.value.vstr.str);
                }
            }
            else
            {
                memcpy(
                    value,
                    e.id,
                    ID_MAXSIZE);

                value[ID_MAXSIZE] = '\0';
            }

            char line[700];

            snprintf(
                line,
                sizeof(line),
                "%-3d %-6d %-7s %-8s %s",
                i,
                e.idxfirstLE,
                typeName,
                dataName,
                value);

            (*log.stream) << line << "\n";
        }
    }

    //Запись ошибки
    void WriteError(LOG log, Error::ERROR error)
    {
        std::string msg =
            "Ошибка " +
            std::to_string(error.id) +
            ": " +
            error.message;

        if (error.inext.line >= 0 ||
            error.inext.col >= 0)
        {
            msg +=
                ", строка " +
                std::to_string(error.inext.line) +
                ", позиция " +
                std::to_string(error.inext.col);
        }

        if (log.stream && log.stream->is_open())
            (*log.stream) << msg << "\n";
        else
            std::cout << msg << std::endl;
    }

    //Закрытие
    void Close(LOG log)
    {
        if (log.stream)
        {
            if (log.stream->is_open())
                log.stream->close();

            delete log.stream;
        }
    }
}