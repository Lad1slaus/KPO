#include "stdafx.h"

namespace Lex
{

    struct KeywordDef
    {
        const char* word;
        char lexema;
        bool isType;
        bool isFunctionKw;
        IT::IDDATATYPE datatype;
    };

    static const KeywordDef KEYWORDS[] =
    {
        { "integer",  LEX_INTEGER,  true,  false, IT::INT },
        { "string",   LEX_STRING,   true,  false, IT::STR },
        { "function", LEX_FUNCTION, false, true,  IT::INT },
        { "declare",  LEX_DECLARE,  false, false, IT::INT },
        { "return",   LEX_RETURN,   false, false, IT::INT },
        { "print",    LEX_PRINT,    false, false, IT::INT },
        { "main",     LEX_MAIN,     false, false, IT::INT },
    };

    static const int KEYWORDS_COUNT = sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

    static FST::FST* BuildFst_integer()
    {
        return new FST::FST((char*)"", 8,
            FST::NODE(1, FST::RELATION('i', 1)),
            FST::NODE(1, FST::RELATION('n', 2)),
            FST::NODE(1, FST::RELATION('t', 3)),
            FST::NODE(1, FST::RELATION('e', 4)),
            FST::NODE(1, FST::RELATION('g', 5)),
            FST::NODE(1, FST::RELATION('e', 6)),
            FST::NODE(1, FST::RELATION('r', 7)),
            FST::NODE());
    }

    static FST::FST* BuildFst_string()
    {
        return new FST::FST((char*)"", 7,
            FST::NODE(1, FST::RELATION('s', 1)),
            FST::NODE(1, FST::RELATION('t', 2)),
            FST::NODE(1, FST::RELATION('r', 3)),
            FST::NODE(1, FST::RELATION('i', 4)),
            FST::NODE(1, FST::RELATION('n', 5)),
            FST::NODE(1, FST::RELATION('g', 6)),
            FST::NODE());
    }

    static FST::FST* BuildFst_function()
    {
        return new FST::FST((char*)"", 9,
            FST::NODE(1, FST::RELATION('f', 1)),
            FST::NODE(1, FST::RELATION('u', 2)),
            FST::NODE(1, FST::RELATION('n', 3)),
            FST::NODE(1, FST::RELATION('c', 4)),
            FST::NODE(1, FST::RELATION('t', 5)),
            FST::NODE(1, FST::RELATION('i', 6)),
            FST::NODE(1, FST::RELATION('o', 7)),
            FST::NODE(1, FST::RELATION('n', 8)),
            FST::NODE());
    }

    static FST::FST* BuildFst_declare()
    {
        return new FST::FST((char*)"", 8,
            FST::NODE(1, FST::RELATION('d', 1)),
            FST::NODE(1, FST::RELATION('e', 2)),
            FST::NODE(1, FST::RELATION('c', 3)),
            FST::NODE(1, FST::RELATION('l', 4)),
            FST::NODE(1, FST::RELATION('a', 5)),
            FST::NODE(1, FST::RELATION('r', 6)),
            FST::NODE(1, FST::RELATION('e', 7)),
            FST::NODE());
    }

    static FST::FST* BuildFst_return()
    {
        return new FST::FST((char*)"", 7,
            FST::NODE(1, FST::RELATION('r', 1)),
            FST::NODE(1, FST::RELATION('e', 2)),
            FST::NODE(1, FST::RELATION('t', 3)),
            FST::NODE(1, FST::RELATION('u', 4)),
            FST::NODE(1, FST::RELATION('r', 5)),
            FST::NODE(1, FST::RELATION('n', 6)),
            FST::NODE());
    }

    static FST::FST* BuildFst_print()
    {
        return new FST::FST((char*)"", 6,
            FST::NODE(1, FST::RELATION('p', 1)),
            FST::NODE(1, FST::RELATION('r', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE(1, FST::RELATION('t', 5)),
            FST::NODE());
    }

    static FST::FST* BuildFst_main()
    {
        return new FST::FST((char*)"", 5,
            FST::NODE(1, FST::RELATION('m', 1)),
            FST::NODE(1, FST::RELATION('a', 2)),
            FST::NODE(1, FST::RELATION('i', 3)),
            FST::NODE(1, FST::RELATION('n', 4)),
            FST::NODE());
    }

    static FST::FST* g_automata[KEYWORDS_COUNT];
    static bool g_built = false;

    static void EnsureAutomataBuilt()
    {
        if (g_built)
            return;

        g_automata[0] = BuildFst_integer();
        g_automata[1] = BuildFst_string();
        g_automata[2] = BuildFst_function();
        g_automata[3] = BuildFst_declare();
        g_automata[4] = BuildFst_return();
        g_automata[5] = BuildFst_print();
        g_automata[6] = BuildFst_main();

        g_built = true;
    }

    static int MatchKeywordFst(const std::string& word)
    {
        EnsureAutomataBuilt();

        for (int i = 0; i < KEYWORDS_COUNT; i++)
        {
            FST::FST* f = g_automata[i];
            f->string = const_cast<char*>(word.c_str());

            if (FST::execute(*f))
                return i;
        }

        return -1;
    }

    static inline bool IsLower(unsigned char c)
    {
        return c >= 'a' && c <= 'z';
    }

    static inline bool IsUpper(unsigned char c)
    {
        return c >= 'A' && c <= 'Z';
    }

    static inline bool IsDigit(unsigned char c)
    {
        return c >= '0' && c <= '9';
    }

    static int FindVisibleId(
        IT::IdTable& idtable,
        char id[ID_MAXSIZE],
        const int scopeOfTI[TI_MAXSIZE],
        int currentScope)
    {
        for (int i = idtable.size - 1; i >= 0; i--)
        {
            IT::Entry& entry = idtable.table[i];

            if (entry.idtype != IT::V &&
                entry.idtype != IT::F &&
                entry.idtype != IT::P)
                continue;

            if (scopeOfTI[i] != currentScope)
                continue;

            if (memcmp(entry.id, id, ID_MAXSIZE) == 0)
                return i;
        }

        if (currentScope != 0)
        {
            // поиск во внешней (глобальной) области видимости
            for (int i = idtable.size - 1; i >= 0; i--)
            {
                IT::Entry& entry = idtable.table[i];

                if (entry.idtype != IT::V &&
                    entry.idtype != IT::F &&
                    entry.idtype != IT::P)
                    continue;

                if (scopeOfTI[i] != 0)
                    continue;

                if (memcmp(entry.id, id, ID_MAXSIZE) == 0)
                    return i;
            }
        }

        return static_cast<int>(TI_NULLIDX);
    }

    Result analyze(const In::IN& in)
    {
        Result res{};
        int scopeOfTI[TI_MAXSIZE] = {};

        try
        {
            res.lt = LT::Create(LT_MAXSIZE);
            res.it = IT::Create(TI_MAXSIZE);

            const unsigned char* text = in.text;
            int n = in.size;
            int pos = 0;
            int line = 1;
            int col = 0;

            int currentScope = 0; // 0 - глобально, >0 - внутри функции
            int nextScope = 1; // счётчик новых областей
            int pendingFunctionScope = 0; // зарезервированная область для функции
            int functionBraceDepth = 0; // глубина {} внутри тела функции

            enum TypeState
            {
                TS_NONE,
                TS_HAVE_TYPE,
                TS_HAVE_TYPE_FUNCTION
            };

            TypeState tstate = TS_NONE;
            IT::IDDATATYPE pendingType = IT::INT;
            bool inParamList = false;  // внутри параметров
            bool prevWasFreshFunctionId = false;

            auto addLexeme = [&](char lex, int idxTI, char operation = '\0')
                {
                    LT::Entry e{};
                    e.lexema[0] = lex;
                    e.sn = line;
                    e.idxTI = idxTI;
                    e.operation = operation;
                    LT::Add(res.lt, e);
                };

            const int NOID = static_cast<int>(LT_TI_NULLIDX);

            while (pos < n)
            {
                unsigned char c = text[pos];  // Смотрим на один текущий символ

                if (c == '|') // Конец строки
                {
                    line++;
                    col = 0;
                    pos++;
                    continue;
                }

                if (c == ' ') // Пробел
                {
                    col++;
                    pos++;
                    continue;
                }

                int tokenStartCol = col;

                if (c == '\'') // Строковый литерал
                {
                    int start = pos + 1; // Позиция первого символа в строке
                    int p = start;
                    int localCol = col + 1;

                    while (p < n && text[p] != '\'' && text[p] != '|')
                    {
                        p++;
                        localCol++;
                    }

                    if (p >= n || text[p] != '\'')
                        throw ERROR_THROW_IN(115, line, tokenStartCol);

                    int len = p - start;

                    if (len > TI_STR_MAXSIZE - 1)
                        throw ERROR_THROW_IN(119, line, tokenStartCol);

                    IT::Entry ie{};
                    memset(ie.id, 0, ID_MAXSIZE);
                    ie.idxfirstLE = res.lt.size;  // индекс первой лексемы
                    ie.iddatatype = IT::STR;
                    ie.idtype = IT::L;
                    ie.value.vstr.len = static_cast<char>(len);

                    memset(ie.value.vstr.str,0,TI_STR_MAXSIZE - 1);

                    if (len > 0)
                        memcpy(ie.value.vstr.str,text + start,len); // копируем содержимое строки

                    IT::Add(res.it, ie);
                    scopeOfTI[res.it.size - 1] = currentScope;

                    addLexeme(LEX_LITERAL,res.it.size - 1);

                    pos = p + 1;
                    col = localCol + 1;
                    tstate = TS_NONE;
                    prevWasFreshFunctionId = false;
                    continue;
                }

                if (IsDigit(c))
                {
                    long long value = 0;
                    bool overflow = false;

                    while (pos < n && IsDigit(text[pos]))
                    {
                        if (!overflow)
                        {
                            value =
                                value * 10 +
                                (text[pos] - '0');

                            if (value > 2147483647LL)
                                overflow = true;
                        }

                        pos++;
                        col++;
                    }

                    if (pos < n &&
                        (IsLower(text[pos]) || IsUpper(text[pos])))
                        throw ERROR_THROW_IN(114, line, tokenStartCol);

                    if (overflow)
                        throw ERROR_THROW_IN(116,line,tokenStartCol);

                    IT::Entry ie{};
                    memset(ie.id, 0, ID_MAXSIZE);
                    ie.idxfirstLE = res.lt.size;
                    ie.iddatatype = IT::INT;
                    ie.idtype = IT::L;
                    ie.value.vint = static_cast<int>(value);

                    IT::Add(res.it, ie);
                    scopeOfTI[res.it.size - 1] = currentScope;

                    addLexeme(LEX_LITERAL,res.it.size - 1);

                    tstate = TS_NONE;
                    prevWasFreshFunctionId = false;
                    continue;
                }

                if (IsLower(c) || IsUpper(c)) // Буква или слово
                {
                    int start = pos;

                    while (pos < n &&
                        (IsLower(text[pos]) || IsUpper(text[pos])))
                    {
                        pos++;
                        col++;
                    }

                    if (pos < n && IsDigit(text[pos]))
                        throw ERROR_THROW_IN(114,line,tokenStartCol);

                    std::string word(
                        reinterpret_cast<const char*>(text + start),pos - start);

                    bool pureLower = true;  // Только строчные буквы
                    for (char ch : word)
                    {
                        if (!(ch >= 'a' && ch <= 'z'))
                        {
                            pureLower = false;
                            break;
                        }
                    }

                    if (!pureLower)
                        throw ERROR_THROW_IN(114, line, tokenStartCol);

                    int kwIdx = MatchKeywordFst(word);

                    if (kwIdx >= 0)
                    {
                        const KeywordDef& kw = KEYWORDS[kwIdx];
                        addLexeme(kw.lexema, NOID); // ключевое слово — лексема без ссылки на id

                        if (kw.isType)
                        {
                            tstate = TS_HAVE_TYPE;
                            pendingType = kw.datatype;
                        }
                        else if (kw.isFunctionKw &&
                            tstate == TS_HAVE_TYPE)
                        {
                            tstate = TS_HAVE_TYPE_FUNCTION;
                        }
                        else
                        {
                            tstate = TS_NONE;
                        }

                        if (kw.lexema == LEX_MAIN)
                            pendingFunctionScope = nextScope++;

                        prevWasFreshFunctionId = false;
                        continue;
                    }

                    // Встроенные функции имеют шестибуквенные имена.
                    if (word.size() > 5 && word != "substr" && word != "strlen")
                        throw ERROR_THROW_IN(114, line, tokenStartCol);

                    char idbuf[ID_MAXSIZE]{};
                    memcpy(idbuf, word.data(), word.size());

                    bool freshDecl = false; // это объявление или использование?
                    IT::IDTYPE idtype = IT::V; // по умолчанию переменная
                    int declarationScope = currentScope;

                    if (tstate == TS_HAVE_TYPE_FUNCTION)
                    {
                        idtype = IT::F;
                        freshDecl = true;
                    }
                    else if (tstate == TS_HAVE_TYPE)
                    {
                        idtype = inParamList
                            ? IT::P
                            : IT::V;

                        freshDecl = true;

                        if (inParamList && pendingFunctionScope != 0)
                        {
                            declarationScope = pendingFunctionScope; // параметры живут в области функции
                        }
                    }

                    int idxTI;

                    if (freshDecl)
                    {
                        // создаём новую запись в таблице id
                        IT::Entry ie{};
                        memcpy(ie.id, idbuf, ID_MAXSIZE);

                        ie.idxfirstLE = res.lt.size;
                        ie.iddatatype = pendingType;
                        ie.idtype = idtype;
                        ie.value.vint = TI_INT_DEFAULT;

                        IT::Add(res.it, ie);

                        idxTI = res.it.size - 1;
                        scopeOfTI[idxTI] = declarationScope;

                        if (idtype == IT::F)
                            pendingFunctionScope = nextScope++; // резервируем область для тела функции
                    }
                    else
                    {
                        // ищем уже существующую запись
                        int found = FindVisibleId(res.it, idbuf, scopeOfTI, currentScope);

                        if (found != NOID)
                        {
                            idxTI = found;
                        }
                        else
                        {
                            IT::Entry ie{};
                            memcpy(ie.id, idbuf, ID_MAXSIZE);

                            ie.idxfirstLE = res.lt.size;
                            ie.iddatatype = IT::INT;
                            ie.idtype = IT::V;
                            ie.value.vint = TI_INT_DEFAULT;

                            IT::Add(res.it, ie);

                            idxTI = res.it.size - 1;
                            scopeOfTI[idxTI] = currentScope;
                        }
                    }

                    addLexeme(LEX_ID, idxTI);
                    prevWasFreshFunctionId = freshDecl && (idtype == IT::F);
                    tstate = TS_NONE;
                    continue;
                }

                char lex = 0;

                switch (c)
                {
                case ';': lex = LEX_SEMICOLON;  break;
                case ',': lex = LEX_COMMA;      break;
                case '{': lex = LEX_LEFTBRACE;  break;
                case '}': lex = LEX_BRACELET;   break;
                case '(': lex = LEX_LEFTHESIS;  break;
                case ')': lex = LEX_RIGHTHESIS; break;
                case '+':
                case '-':
                case '*':
                case '/': lex = LEX_OPERATOR;   break;
                case '=': lex = LEX_ASSIGN;     break;
                default:
                    throw ERROR_THROW_IN(
                        114,
                        line,
                        tokenStartCol);
                }

                // вход в список параметров функции
                if (c == '(' && prevWasFreshFunctionId)
                {
                    inParamList = true;
                }
                else if (c == ')')
                {
                    inParamList = false;
                }
                else if (c == '{')
                {
                    inParamList = false; 

                    if (pendingFunctionScope != 0) // начинается тело зарезервированной функции
                    {
                        currentScope = pendingFunctionScope; // входим в область функции
                        functionBraceDepth = 1;
                        pendingFunctionScope = 0;
                    }
                    else if (functionBraceDepth > 0)
                    {
                        functionBraceDepth++; // вложенный блок внутри функции, считаем глубину
                    }
                }
                else if (c == '}')
                {
                    inParamList = false;

                    if (functionBraceDepth > 0)
                    {
                        functionBraceDepth--;

                        if (functionBraceDepth == 0)
                            currentScope = 0; // тело функции закрылось, назад в глобальную область
                    }
                }
                else if (c == ';')
                {
                    inParamList = false;

                    if (pendingFunctionScope != 0 &&
                        functionBraceDepth == 0)
                    {
                        pendingFunctionScope = 0; // объявление функции без тела
                    }
                }

                addLexeme(lex, NOID, lex == LEX_OPERATOR ? static_cast<char>(c) : '\0');
                pos++;
                col++;
                prevWasFreshFunctionId = false;
                tstate = TS_NONE;
            }

            return res;
        }
        catch (...)
        {
            Delete(res);
            throw;
        }
    }

    void Delete(Result& result)
    {
        LT::Delete(result.lt);
        IT::Delete(result.it);
    }
}
