
#include "Lex.h"
#include "Fst.h"
#include <cstring>
#include <cstdlib>
#include <string>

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

    //Ключевые слова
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

    static const int KEYWORDS_COUNT =
        sizeof(KEYWORDS) / sizeof(KEYWORDS[0]);

    //Автомат integer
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

    //Автомат string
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

    //Автомат function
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

    //Автомат declare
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

    //Автомат return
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

    //Автомат print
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

    //Автомат main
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

    //Созданиеавтоматов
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

    //Проверка слова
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


    //Проверка строчной
    static inline bool IsLower(unsigned char c)
    {
        return c >= 'a' && c <= 'z';
    }

    //Проверка прописной
    static inline bool IsUpper(unsigned char c)
    {
        return c >= 'A' && c <= 'Z';
    }

    //Проверка цифры
    static inline bool IsDigit(unsigned char c)
    {
        return c >= '0' && c <= '9';
    }

    //Поиск имени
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


    //Начало анализа
    Result analyze(const In::IN& in)
    {
        Result res{};
        int scopeOfTI[TI_MAXSIZE] = {};

        try
        {
            //Создание таблиц
            res.lt = LT::Create(LT_MAXSIZE);
            res.it = IT::Create(TI_MAXSIZE);

            const unsigned char* text = in.text;
            int n = in.size;
            int pos = 0;
            int line = 1;
            int col = 0;

            int currentScope = 0;
            int nextScope = 1;
            int pendingFunctionScope = 0;
            int functionBraceDepth = 0;

            //Состояние типа
            enum TypeState
            {
                TS_NONE,
                TS_HAVE_TYPE,
                TS_HAVE_TYPE_FUNCTION
            };

            TypeState tstate = TS_NONE;
            IT::IDDATATYPE pendingType = IT::INT;
            bool inParamList = false;
            bool prevWasFreshFunctionId = false;

            //Добавление лексемы
            auto addLexeme = [&](char lex, int idxTI)
                {
                    LT::Entry e{};
                    e.lexema[0] = lex;
                    e.sn = line;
                    e.idxTI = idxTI;
                    LT::Add(res.lt, e);
                };

            const int NOID = static_cast<int>(LT_TI_NULLIDX);

            while (pos < n)
            {
                unsigned char c = text[pos];

                //Проверка строки
                if (c == '|')
                {
                    line++;
                    col = 0;
                    pos++;
                    continue;
                }

                if (c == ' ')
                {
                    col++;
                    pos++;
                    continue;
                }

                int tokenStartCol = col;

                //Литерал
                if (c == '\'')
                {
                    int start = pos + 1;
                    int p = start;
                    int localCol = col + 1;

                    while (p < n &&
                        text[p] != '\'' &&
                        text[p] != '|')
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
                    ie.idxfirstLE = res.lt.size;
                    ie.iddatatype = IT::STR;
                    ie.idtype = IT::L;
                    ie.value.vstr.len =
                        static_cast<unsigned char>(len);

                    memset(
                        ie.value.vstr.str,
                        0,
                        TI_STR_MAXSIZE - 1);

                    if (len > 0)
                        memcpy(
                            ie.value.vstr.str,
                            text + start,
                            len);

                    IT::Add(res.it, ie);
                    scopeOfTI[res.it.size - 1] = currentScope;

                    addLexeme(
                        LEX_LITERAL,
                        res.it.size - 1);

                    pos = p + 1;
                    col = localCol + 1;
                    tstate = TS_NONE;
                    prevWasFreshFunctionId = false;
                    continue;
                }

                //Числовой литерал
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
                        (IsLower(text[pos]) ||
                            IsUpper(text[pos])))
                        throw ERROR_THROW_IN(
                            114,
                            line,
                            tokenStartCol);

                    if (overflow)
                        throw ERROR_THROW_IN(
                            116,
                            line,
                            tokenStartCol);

                    IT::Entry ie{};
                    memset(ie.id, 0, ID_MAXSIZE);
                    ie.idxfirstLE = res.lt.size;
                    ie.iddatatype = IT::INT;
                    ie.idtype = IT::L;
                    ie.value.vint = static_cast<int>(value);

                    IT::Add(res.it, ie);
                    scopeOfTI[res.it.size - 1] = currentScope;

                    addLexeme(
                        LEX_LITERAL,
                        res.it.size - 1);

                    tstate = TS_NONE;
                    prevWasFreshFunctionId = false;
                    continue;
                }

                //Слово
                if (IsLower(c) || IsUpper(c))
                {
                    int start = pos;

                    while (pos < n &&
                        (IsLower(text[pos]) ||
                            IsUpper(text[pos])))
                    {
                        pos++;
                        col++;
                    }

                    if (pos < n && IsDigit(text[pos]))
                        throw ERROR_THROW_IN(
                            114,
                            line,
                            tokenStartCol);

                    std::string word(
                        reinterpret_cast<const char*>(text + start),
                        pos - start);

                    bool pureLower = true;

                    for (char ch : word)
                    {
                        if (!(ch >= 'a' && ch <= 'z'))
                        {
                            pureLower = false;
                            break;
                        }
                    }

                    if (!pureLower)
                        throw ERROR_THROW_IN(
                            114,
                            line,
                            tokenStartCol);

                    int kwIdx = MatchKeywordFst(word);

                    //Обработка слова
                    if (kwIdx >= 0)
                    {
                        const KeywordDef& kw =
                            KEYWORDS[kwIdx];

                        addLexeme(kw.lexema, NOID);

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

                    //Подготовка имени
                    char idbuf[ID_MAXSIZE];
                    memset(idbuf, 0, ID_MAXSIZE);

                    size_t copyLen =
                        word.size() < static_cast<size_t>(ID_MAXSIZE)
                        ? word.size()
                        : static_cast<size_t>(ID_MAXSIZE);

                    memcpy(
                        idbuf,
                        word.data(),
                        copyLen);

                    //Определени типа
                    bool freshDecl = false;
                    IT::IDTYPE idtype = IT::V;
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

                        if (inParamList &&
                            pendingFunctionScope != 0)
                        {
                            declarationScope =
                                pendingFunctionScope;
                        }
                    }

                    //Поиск и добавление
                    int idxTI;

                    if (freshDecl)
                    {
                        IT::Entry ie{};
                        memcpy(
                            ie.id,
                            idbuf,
                            ID_MAXSIZE);

                        ie.idxfirstLE = res.lt.size;
                        ie.iddatatype = pendingType;
                        ie.idtype = idtype;
                        ie.value.vint = TI_INT_DEFAULT;

                        IT::Add(res.it, ie);

                        idxTI = res.it.size - 1;
                        scopeOfTI[idxTI] = declarationScope;

                        if (idtype == IT::F)
                            pendingFunctionScope = nextScope++;
                    }
                    else
                    {
                        int found = FindVisibleId(
                            res.it,
                            idbuf,
                            scopeOfTI,
                            currentScope);

                        if (found != NOID)
                        {
                            idxTI = found;
                        }
                        else
                        {
                            IT::Entry ie{};
                            memcpy(
                                ie.id,
                                idbuf,
                                ID_MAXSIZE);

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

                    prevWasFreshFunctionId =
                        freshDecl &&
                        (idtype == IT::F);

                    tstate = TS_NONE;
                    continue;
                }

                //Односимвольная лексема
                char lex = 0;

                switch (c)
                {
                case ';': lex = LEX_SEMICOLON;  break;
                case ',': lex = LEX_COMMA;      break;
                case '{': lex = LEX_LEFTBRACE;  break;
                case '}': lex = LEX_BRACELET;   break;
                case '(': lex = LEX_LEFTHESIS;  break;
                case ')': lex = LEX_RIGHTHESIS; break;
                case '+': lex = LEX_PLUS;       break;
                case '-': lex = LEX_MINUS;      break;
                case '*': lex = LEX_STAR;       break;
                case '/': lex = LEX_DIRSLASH;   break;
                case '=': lex = LEX_ASSIGN;     break;
                default:
                    throw ERROR_THROW_IN(
                        114,
                        line,
                        tokenStartCol);
                }

                //Изменение области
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

                    if (pendingFunctionScope != 0)
                    {
                        currentScope = pendingFunctionScope;
                        functionBraceDepth = 1;
                        pendingFunctionScope = 0;
                    }
                    else if (functionBraceDepth > 0)
                    {
                        functionBraceDepth++;
                    }
                }
                else if (c == '}')
                {
                    inParamList = false;

                    if (functionBraceDepth > 0)
                    {
                        functionBraceDepth--;

                        if (functionBraceDepth == 0)
                            currentScope = 0;
                    }
                }
                else if (c == ';')
                {
                    inParamList = false;

                    if (pendingFunctionScope != 0 &&
                        functionBraceDepth == 0)
                    {
                        pendingFunctionScope = 0;
                    }
                }

                addLexeme(lex, NOID);

                pos++;
                col++;
                prevWasFreshFunctionId = false;
                tstate = TS_NONE;
            }

            //Возврат результата
            return res;
        }
        catch (...)
        {
            Delete(res);
            throw;
        }
    }

    //Освобождение таблиц
    void Delete(Result& result)
    {
        LT::Delete(result.lt);
        IT::Delete(result.it);
    }
}
