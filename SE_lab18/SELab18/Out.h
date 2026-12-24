#pragma once
#include "Parm.h"
#include "In.h"
#include "Error.h"

namespace Out
{
    void writeOut(const wchar_t* outFile, const In::IN& in, const Error::ERROR& error = Error::ERROR{ 0, "", {-1,-1} });
    void writeConsole(const char* format, ...);
}
