#include "Log.h"
#include "LT.h"
#include "IT.h"
#include <cstdarg>
#include <ctime>
#include <iostream>
#include <iomanip>
#include <string>
#include <cstring>
#include <cstdio>

namespace Log
{
    LOG getlog(wchar_t logfile[])
    {
        setlocale(LC_ALL, "");
        std::locale::global(std::locale(""));
        LOG log;
        wcscpy_s(log.logfile, PARM_MAX_SIZE, logfile);
        log.stream = new std::ofstream(logfile, std::ios::out | std::ios::trunc);
        log.stream->imbue(std::locale(""));
        if (!log.stream->is_open())
        {
            delete log.stream;
            log.stream = nullptr;
            throw Error::getfileerror(112, logfile);
        }
        log.isOpen = true;
        log.stream->flush();
        return log;
    }

    void WriteLine(LOG log, char* c, ...)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        va_list args;
        va_start(args, c);
        char* s = c;
        while (s && *s)
        {
            *log.stream << s;
            s = va_arg(args, char*);
        }
        va_end(args);
        *log.stream << std::endl;
        log.stream->flush();
    }

    void WriteLine(LOG log, wchar_t* c, ...)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        va_list args;
        va_start(args, c);
        wchar_t* s = c;
        std::string result;
        while (s && *s)
        {
            size_t size_needed = 0;
            errno_t err = wcstombs_s(&size_needed, nullptr, 0, s, _TRUNCATE);
            if (err == 0 && size_needed > 0)
            {
                std::string buffer(size_needed, char{});
                err = wcstombs_s(&size_needed, buffer.data(), size_needed, s, _TRUNCATE);
                if (err == 0)
                {
                    result.append(buffer.data());
                }
                else
                {
                    result.append("[ошибка преобразования]");
                }
            }
            else
            {
                result.append("[ошибка преобразования]");
            }
            s = va_arg(args, wchar_t*);
        }
        va_end(args);
        *log.stream << result << std::endl;
        log.stream->flush();
    }

    void WriteLog(LOG log)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        time_t now = time(nullptr);
        struct tm timeinfo;
        localtime_s(&timeinfo, &now);
        char datebuf[80];
        strftime(datebuf, sizeof(datebuf), "%d.%m.%Y %H:%M:%S", &timeinfo);

        *log.stream << "---- Протокол работы транслятора ----" << std::endl;
        *log.stream << "Дата и время создания: " << datebuf << std::endl;
        *log.stream << std::endl;
        log.stream->flush();
    }

    void WriteParm(LOG log, Parm::PARM parm)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        char in_buf[1024];
        char out_buf[1024];
        char log_buf[1024];
        size_t conv = 0;

        if (wcstombs_s(&conv, in_buf, sizeof(in_buf), parm.in, _TRUNCATE) != 0)
        {
            strcpy_s(in_buf, "[ошибка преобразования]");
        }
        if (wcstombs_s(&conv, out_buf, sizeof(out_buf), parm.out, _TRUNCATE) != 0)
        {
            strcpy_s(out_buf, "[ошибка преобразования]");
        }
        if (wcstombs_s(&conv, log_buf, sizeof(log_buf), parm.log, _TRUNCATE) != 0)
        {
            strcpy_s(log_buf, "[ошибка преобразования]");
        }

        *log.stream << "---- Входные параметры ----" << std::endl;
        *log.stream << "-in:  " << in_buf << std::endl;
        *log.stream << "-out: " << out_buf << std::endl;
        *log.stream << "-log: " << log_buf << std::endl;
        *log.stream << std::endl;
        log.stream->flush();
    }

    void WriteIn(LOG log, In::IN in)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        char buf[128];

        *log.stream << "---- Результаты ввода исходного кода ----" << std::endl;

        sprintf_s(buf, "%-28s%d", "Количество строк:", in.lines);
        *log.stream << buf << std::endl;

        sprintf_s(buf, "%-28s%d", "Количество символов:", in.size);
        *log.stream << buf << std::endl;

        sprintf_s(buf, "%-28s%d", "Количество пропущенных:", in.ignor);
        *log.stream << buf << std::endl;

        *log.stream << std::endl;
        log.stream->flush();
    }

    void WriteLexTable(LOG log, LT::LexTable& lextable)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }

        *log.stream << "---- Лексический анализ ----" << std::endl;
        *log.stream << "    Таблица лексем     " << std::endl;

        if (lextable.size == 0)
        {
            log.stream->flush();
            return;
        }

        int maxSn = 0;
        for (int i = 0; i < lextable.size; ++i)
        {
            if (lextable.table[i].sn > maxSn)
            {
                maxSn = lextable.table[i].sn;
            }
        }

        for (int sn = 0; sn <= maxSn; ++sn)
        {
            std::string line;
            for (int i = 0; i < lextable.size; ++i)
            {
                if (lextable.table[i].sn == sn)
                {
                    line += lextable.table[i].lexema[0];
                }
            }
            char num[8];
            sprintf_s(num, "%02d ", sn + 1);
            *log.stream << num << line << std::endl;
        }

        *log.stream << std::endl;
        log.stream->flush();
    }

    void WriteIdTable(LOG log, IT::IdTable& idtable)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }

        *log.stream << "    \xd2\xe0\xe1\xeb\xe8\xf6\xe0 \xe8\xe4\xe5\xed\xf2\xe8\xf4\xe8\xea\xe0\xf2\xee\xf0\xee\xe2    " << std::endl;
        *log.stream << " LE-index | ID    | Data type | Kind | Value" << std::endl;

        for (int i = 0; i < idtable.size; ++i)
        {
            const IT::Entry& entry = idtable.table[i];
            char idBuffer[ID_MAXSIZE + 1] = {};
            memcpy(idBuffer, entry.id, ID_MAXSIZE);
            idBuffer[ID_MAXSIZE] = '\0';

            const char* dataType = entry.iddatatype == IT::INT ? "integer" : "string";
            const char* kind = "?";
            switch (entry.idtype)
            {
            case IT::V: kind = "V"; break;
            case IT::F: kind = "F"; break;
            case IT::P: kind = "P"; break;
            case IT::L: kind = "L"; break;
            default: break;
            }

            *log.stream << std::setw(9) << entry.idxfirstLE << " | "
                        << std::setw(5) << idBuffer << " | "
                        << std::setw(9) << dataType << " | "
                        << std::setw(4) << kind << " | ";

            if (entry.idtype == IT::F)
            {
                *log.stream << '-';
            }
            else if (entry.iddatatype == IT::INT)
            {
                *log.stream << entry.value.vint;
            }
            else
            {
                size_t valueLength = entry.value.vstr.len;
                if (valueLength > TI_STR_MAXSIZE)
                {
                    valueLength = TI_STR_MAXSIZE;
                }
                if (valueLength == 0)
                {
                    *log.stream << '-';
                }
                else
                {
                    log.stream->write(entry.value.vstr.str, static_cast<std::streamsize>(valueLength));
                }
            }
            *log.stream << std::endl;
        }

        log.stream->flush();
    }

    void WriteError(LOG log, Error::ERROR err)
    {
        if (!log.isOpen || !log.stream || !log.stream->is_open())
        {
            return;
        }
        char message[ERROR_MAXSIZE_FORMATTED] = {};
        Error::format(err, message, sizeof(message));
        *log.stream << message << std::endl;
        log.stream->flush();
    }

    void Close(LOG log)
    {
        if (log.isOpen && log.stream)
        {
            if (log.stream->is_open())
            {
                log.stream->flush();
                log.stream->close();
            }
            delete log.stream;
            log.stream = nullptr;
            log.isOpen = false;
        }
    }
}
