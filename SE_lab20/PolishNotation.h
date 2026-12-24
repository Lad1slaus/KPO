#pragma once

#include "LT.h"
#include "IT.h"

// Позиция первой лексемы выражения, заканчивающегося точкой с запятой.
bool PolishNotation(int lextablePos, LT::LexTable& lextable, IT::IdTable& idtable);
