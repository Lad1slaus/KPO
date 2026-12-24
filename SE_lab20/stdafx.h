#pragma once

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
#include <ctime>
#include <clocale>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stack>
#include <string>
#include <exception>
#include <cwchar>
#include <tchar.h>

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#undef IN
#undef OUT
#undef ERROR

#include "Error.h"
#include "Parm.h"
#include "In.h"
#include "LT.h"
#include "IT.h"
#include "FST.h"
#include "Lex.h"
#include "Log.h"
#include "GRB.h"
#include "MFST.h"
