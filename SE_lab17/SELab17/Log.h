#pragma once

// Log.h
// ѕространство имен Log: работа с протоколом.

#include <fstream>
#include "In.h"
#include "Parm.h"
#include "Error.h"
#include "LT.h"
#include "IT.h"

namespace Log
{
    struct LOG
    {
        wchar_t        logfile[PARM_MAX_SIZE];
        std::ofstream* stream;
    };

    extern const LOG INITLOG;

    LOG  getlog(const wchar_t logfile[]);
    void WriteLine(LOG log, const char* c, ...);
    void WriteLine(LOG log, const wchar_t* c, ...);
    void WriteLog(LOG log);
    void WriteParm(LOG log, Parm::PARM parm);
    void WriteIn(LOG log, In::IN in);

    void WriteLT(LOG log, LT::LexTable& lt);
    void WriteLTDetailed(LOG log, LT::LexTable& lt, IT::IdTable& it);
    void WriteIT(LOG log, IT::IdTable& it);

    void WriteError(LOG log, Error::ERROR error);
    void Close(LOG log);
}
