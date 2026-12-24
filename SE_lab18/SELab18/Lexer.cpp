#include "Lex.h"
#include "Error.h"
#include "FST.h"
#include <cstring>
#include <cctype>
#include <cstdlib>
#include <climits>
#include <string>
#include <algorithm>

namespace Lexer
{
#define LOWER_TO(to) \
        FST::RELATION('a',(to)), FST::RELATION('b',(to)), FST::RELATION('c',(to)), \
        FST::RELATION('d',(to)), FST::RELATION('e',(to)), FST::RELATION('f',(to)), \
        FST::RELATION('g',(to)), FST::RELATION('h',(to)), FST::RELATION('i',(to)), \
        FST::RELATION('j',(to)), FST::RELATION('k',(to)), FST::RELATION('l',(to)), \
        FST::RELATION('m',(to)), FST::RELATION('n',(to)), FST::RELATION('o',(to)), \
        FST::RELATION('p',(to)), FST::RELATION('q',(to)), FST::RELATION('r',(to)), \
        FST::RELATION('s',(to)), FST::RELATION('t',(to)), FST::RELATION('u',(to)), \
        FST::RELATION('v',(to)), FST::RELATION('w',(to)), FST::RELATION('x',(to)), \
        FST::RELATION('y',(to)), FST::RELATION('z',(to))

#define DIGIT_TO(to) \
        FST::RELATION('0',(to)), FST::RELATION('1',(to)), FST::RELATION('2',(to)), \
        FST::RELATION('3',(to)), FST::RELATION('4',(to)), FST::RELATION('5',(to)), \
        FST::RELATION('6',(to)), FST::RELATION('7',(to)), FST::RELATION('8',(to)), \
        FST::RELATION('9',(to))

    static const char KW_INTEGER = 'I';
    static const char KW_STRING = 'S';

    static bool verifyIdentifierFST(const char* s, int len)
    {
        switch (len)
        {
        case 1:
        {
            FST::FST f((char*)s, 2, FST::NODE(26, LOWER_TO(1)), FST::NODE());
            return FST::execute(f);
        }
        case 2:
        {
            FST::FST f((char*)s, 3, FST::NODE(26, LOWER_TO(1)), FST::NODE(26, LOWER_TO(2)), FST::NODE());
            return FST::execute(f);
        }
        case 3:
        {
            FST::FST f((char*)s, 4, FST::NODE(26, LOWER_TO(1)), FST::NODE(26, LOWER_TO(2)), FST::NODE(26, LOWER_TO(3)), FST::NODE());
            return FST::execute(f);
        }
        case 4:
        {
            FST::FST f((char*)s, 5, FST::NODE(26, LOWER_TO(1)), FST::NODE(26, LOWER_TO(2)), FST::NODE(26, LOWER_TO(3)), FST::NODE(26, LOWER_TO(4)), FST::NODE());
            return FST::execute(f);
        }
        case 5:
        {
            FST::FST f((char*)s, 6, FST::NODE(26, LOWER_TO(1)), FST::NODE(26, LOWER_TO(2)), FST::NODE(26, LOWER_TO(3)), FST::NODE(26, LOWER_TO(4)), FST::NODE(26, LOWER_TO(5)), FST::NODE());
            return FST::execute(f);
        }
        }
        return false;
    }

    static bool verifyDigitsFST(const char* s)
    {
        FST::FST fst((char*)s, 2,
            FST::NODE(10, DIGIT_TO(1)),
            FST::NODE(10, DIGIT_TO(1))
        );
        return FST::execute(fst);
    }

    static bool verifyExactFST(const char* s, const char* pattern)
    {
        int len = (int)strlen(pattern);
        switch (len)
        {
        case 4:
        {
            FST::FST f((char*)s, 5,
                FST::NODE(1, FST::RELATION(pattern[0], 1)),
                FST::NODE(1, FST::RELATION(pattern[1], 2)),
                FST::NODE(1, FST::RELATION(pattern[2], 3)),
                FST::NODE(1, FST::RELATION(pattern[3], 4)),
                FST::NODE()
            );
            return FST::execute(f);
        }
        case 5:
        {
            FST::FST f((char*)s, 6,
                FST::NODE(1, FST::RELATION(pattern[0], 1)),
                FST::NODE(1, FST::RELATION(pattern[1], 2)),
                FST::NODE(1, FST::RELATION(pattern[2], 3)),
                FST::NODE(1, FST::RELATION(pattern[3], 4)),
                FST::NODE(1, FST::RELATION(pattern[4], 5)),
                FST::NODE()
            );
            return FST::execute(f);
        }
        case 6:
        {
            FST::FST f((char*)s, 7,
                FST::NODE(1, FST::RELATION(pattern[0], 1)),
                FST::NODE(1, FST::RELATION(pattern[1], 2)),
                FST::NODE(1, FST::RELATION(pattern[2], 3)),
                FST::NODE(1, FST::RELATION(pattern[3], 4)),
                FST::NODE(1, FST::RELATION(pattern[4], 5)),
                FST::NODE(1, FST::RELATION(pattern[5], 6)),
                FST::NODE()
            );
            return FST::execute(f);
        }
        case 7:
        {
            FST::FST f((char*)s, 8,
                FST::NODE(1, FST::RELATION(pattern[0], 1)),
                FST::NODE(1, FST::RELATION(pattern[1], 2)),
                FST::NODE(1, FST::RELATION(pattern[2], 3)),
                FST::NODE(1, FST::RELATION(pattern[3], 4)),
                FST::NODE(1, FST::RELATION(pattern[4], 5)),
                FST::NODE(1, FST::RELATION(pattern[5], 6)),
                FST::NODE(1, FST::RELATION(pattern[6], 7)),
                FST::NODE()
            );
            return FST::execute(f);
        }
        case 8:
        {
            FST::FST f((char*)s, 9,
                FST::NODE(1, FST::RELATION(pattern[0], 1)),
                FST::NODE(1, FST::RELATION(pattern[1], 2)),
                FST::NODE(1, FST::RELATION(pattern[2], 3)),
                FST::NODE(1, FST::RELATION(pattern[3], 4)),
                FST::NODE(1, FST::RELATION(pattern[4], 5)),
                FST::NODE(1, FST::RELATION(pattern[5], 6)),
                FST::NODE(1, FST::RELATION(pattern[6], 7)),
                FST::NODE(1, FST::RELATION(pattern[7], 8)),
                FST::NODE()
            );
            return FST::execute(f);
        }
        }
        return false;
    }

    static bool verifyStringFST(const char* s)
    {
        FST::FST fst((char*)s, 3,
            FST::NODE(1, FST::RELATION('\'', 1)),
            FST::NODE(2, FST::RELATION('\0', 1), FST::RELATION('\'', 2)),
            FST::NODE()
        );
        return FST::execute(fst);
    }

    static bool verifySingleFST(const char* s, char c)
    {
        FST::FST fst((char*)s, 2,
            FST::NODE(1, FST::RELATION(c, 1)),
            FST::NODE());
        return FST::execute(fst);
    }

    static char getKeywordCode(const char* word)
    {
        if (verifyExactFST(word, "integer")) return KW_INTEGER;
        if (verifyExactFST(word, "string")) return KW_STRING;
        if (verifyExactFST(word, "function")) return LEX_FUNCTION;
        if (verifyExactFST(word, "declare")) return LEX_DECLARE;
        if (verifyExactFST(word, "return")) return LEX_RETURN;
        if (verifyExactFST(word, "print")) return LEX_PRINT;
        if (verifyExactFST(word, "main")) return 'm';
        return 0;
    }

    static int getSourceColumn(const In::IN& input, int position, int fallback)
    {
        if (input.sourceColumns != nullptr && position >= 0 && position < input.size)
        {
            return input.sourceColumns[position];
        }
        return fallback;
    }

    static void setSpelling(LT::Entry& entry, const char* text, size_t length)
    {
        if (length >= sizeof(entry.spelling))
        {
            const size_t prefixLength = sizeof(entry.spelling) - sizeof("...");
            memcpy(entry.spelling, text, prefixLength);
            memcpy(entry.spelling + prefixLength, "...", sizeof("..."));
        }
        else
        {
            memcpy(entry.spelling, text, length);
            entry.spelling[length] = '\0';
        }
    }

    static void fillIdEntry(IT::Entry& entry, const char* name, IT::IDDATATYPE dataType, IT::IDTYPE idType, int firstLexeme)
    {
        memset(entry.id, 0, ID_MAXSIZE);
        size_t copyLength = (std::min)(strlen(name), static_cast<size_t>(ID_MAXSIZE));
        memcpy(entry.id, name, copyLength);
        entry.iddatatype = dataType;
        entry.idtype = idType;
        entry.idxfirstLE = firstLexeme;
    }

    static void addIntegerLiteral(
        const char* text,
        size_t length,
        bool negative,
        int line,
        int column,
        LT::LexTable& lextable,
        IT::IdTable& idtable,
        int targetIdentifier)
    {
        std::string digits;
        if (negative)
        {
            digits.assign(text + 1, length - 1);
        }
        else
        {
            digits.assign(text, length);
        }

        if (!verifyDigitsFST(digits.c_str()))
        {
            throw Error::geterrorf(120, line, column,
                "В целочисленном литерале «%.32s» ожидались десятичные цифры", digits.c_str());
        }

        const unsigned long long limit = negative
            ? static_cast<unsigned long long>(INT_MAX) + 1ULL
            : static_cast<unsigned long long>(INT_MAX);
        unsigned long long magnitude = 0;
        for (size_t i = 0; i < digits.size(); ++i)
        {
            unsigned int digit = static_cast<unsigned int>(digits[i] - '0');
            if (magnitude > (limit - digit) / 10ULL)
            {
                const int shown = length > 32 ? 32 : static_cast<int>(length);
                throw Error::geterrorf(126, line, column,
                    "Число «%.*s%s» выходит за диапазон от %d до %d",
                    shown, text, length > 32 ? "..." : "", INT_MIN, INT_MAX);
            }
            magnitude = magnitude * 10ULL + digit;
        }

        int value = 0;
        if (negative)
        {
            value = magnitude == static_cast<unsigned long long>(INT_MAX) + 1ULL
                ? INT_MIN
                : -static_cast<int>(magnitude);
        }
        else
        {
            value = static_cast<int>(magnitude);
        }

        LT::Entry lexeme = {};
        lexeme.lexema[0] = LEX_LITERAL;
        lexeme.sn = line;
        lexeme.idxTI = idtable.size;
        lexeme.column = column;
        setSpelling(lexeme, text, length);
        LT::Add(lextable, lexeme);

        IT::Entry identifier = {};
        fillIdEntry(identifier, text, IT::INT, IT::L, lextable.size - 1);
        identifier.value.vint = value;
        IT::Add(idtable, identifier);

        if (targetIdentifier >= 0 && targetIdentifier < idtable.size - 1)
        {
            IT::Entry& target = idtable.table[targetIdentifier];
            if (target.iddatatype == IT::INT &&
                (target.idtype == IT::V || target.idtype == IT::P))
            {
                target.value.vint = value;
            }
        }
    }

    void lexicalAnalysis(const In::IN& in, LT::LexTable& lextable, IT::IdTable& idtable)
    {
        if (in.text == nullptr || lextable.table == nullptr || idtable.table == nullptr)
        {
            throw Error::geterrorf(1, -1, -1,
                "Для лексического анализа отсутствуют исходный текст или таблицы лексем и идентификаторов");
        }

        IT::IDDATATYPE currentType = IT::INT;
        int position = 0;
        int line = 0;
        int column = 1;
        int lastIdentifierIndex = -1;
        bool functionPending = false;
        bool awaitingOpenParen = false;
        bool afterAssign = false;
        bool operandExpected = true;
        int parameterDepth = 0;

        while (in.text[position] != '\0')
        {
            char current = in.text[position];

            if (current == ' ')
            {
                ++position;
                ++column;
                continue;
            }
            if (current == '\n')
            {
                ++line;
                column = 1;
                ++position;
                continue;
            }

            if (current == '-' && operandExpected &&
                isdigit(static_cast<unsigned char>(in.text[position + 1])))
            {
                int startColumn = getSourceColumn(in, position, column);
                int startPosition = position;
                ++position;
                ++column;
                while (isdigit(static_cast<unsigned char>(in.text[position])))
                {
                    ++position;
                    ++column;
                }
                size_t tokenLength = static_cast<size_t>(position - startPosition);
                addIntegerLiteral(in.text + startPosition, tokenLength, true,
                    line, startColumn, lextable, idtable,
                    afterAssign ? lastIdentifierIndex : -1);
                afterAssign = false;
                operandExpected = false;
                continue;
            }

            LT::Entry lexeme = {};
            lexeme.sn = line;
            lexeme.idxTI = LT_TI_NULLIDX;
            lexeme.column = getSourceColumn(in, position, column);

            if (current == '+' || current == '-' || current == '*' || current == '/' ||
                current == '=' || current == ';' || current == ',' ||
                current == '{' || current == '}' || current == '(' || current == ')')
            {
                char token[2] = { current, '\0' };
                if (!verifySingleFST(token, current))
                {
                    throw Error::geterrorf(120, line, lexeme.column,
                        "Не распознан оператор или разделитель «%c»", current);
                }

                if (current == '+' || current == '-' || current == '*' || current == '/')
                {
                    lexeme.lexema[0] = LEX_PLUS;
                }
                else
                {
                    lexeme.lexema[0] = current;
                }
                setSpelling(lexeme, token, 1);
                LT::Add(lextable, lexeme);

                afterAssign = current == '=';
                if (current == '=')
                {
                    operandExpected = true;
                }
                else if (current == '+' || current == '-' || current == '*' || current == '/' ||
                         current == '(' || current == ',')
                {
                    operandExpected = true;
                }
                else if (current == ';' || current == '{' || current == '}')
                {
                    operandExpected = true;
                    awaitingOpenParen = false;
                    parameterDepth = 0;
                }
                else if (current == ')')
                {
                    operandExpected = false;
                    if (parameterDepth > 0)
                    {
                        parameterDepth = 0;
                    }
                }

                if (current == '(' && awaitingOpenParen)
                {
                    parameterDepth = 1;
                    awaitingOpenParen = false;
                }

                ++position;
                ++column;
                continue;
            }

            if (current == '\'')
            {
                const int startColumn = lexeme.column;
                int contentStart = position + 1;
                ++position;
                ++column;
                while (in.text[position] != '\0' && in.text[position] != '\'' && in.text[position] != '\n')
                {
                    ++position;
                    ++column;
                }
                if (in.text[position] != '\'')
                {
                    throw Error::geterrorf(124, line, startColumn,
                        "Ожидалась закрывающая одинарная кавычка перед %s",
                        in.text[position] == '\n' ? "концом строки" : "концом файла");
                }

                int contentLength = position - contentStart;
                if (contentLength > TI_STR_MAXSIZE)
                {
                    throw Error::geterrorf(127, line, startColumn,
                        "Длина содержимого литерала: %d", contentLength);
                }

                char fstBuffer[TI_STR_MAXSIZE + 3] = {};
                fstBuffer[0] = '\'';
                memcpy(fstBuffer + 1, in.text + contentStart, static_cast<size_t>(contentLength));
                fstBuffer[contentLength + 1] = '\'';
                fstBuffer[contentLength + 2] = '\0';
                if (!verifyStringFST(fstBuffer))
                {
                    throw Error::geterrorf(120, line, startColumn,
                        "Не распознан строковый литерал «%.32s»", fstBuffer);
                }

                ++position;
                ++column;

                lexeme.lexema[0] = LEX_LITERAL;
                lexeme.idxTI = idtable.size;
                setSpelling(lexeme, fstBuffer, static_cast<size_t>(contentLength) + 2);
                LT::Add(lextable, lexeme);

                IT::Entry literal = {};
                char literalName[TI_STR_MAXSIZE + 1] = {};
                memcpy(literalName, in.text + contentStart, static_cast<size_t>(contentLength));
                fillIdEntry(literal, literalName, IT::STR, IT::L, lextable.size - 1);
                literal.value.vstr.len = static_cast<unsigned char>(contentLength);
                memcpy(literal.value.vstr.str, in.text + contentStart, static_cast<size_t>(contentLength));
                literal.value.vstr.str[contentLength] = '\0';
                IT::Add(idtable, literal);

                if (afterAssign && lastIdentifierIndex >= 0 && lastIdentifierIndex < idtable.size - 1)
                {
                    IT::Entry& target = idtable.table[lastIdentifierIndex];
                    if (target.iddatatype == IT::STR &&
                        (target.idtype == IT::V || target.idtype == IT::P))
                    {
                        target.value.vstr.len = static_cast<unsigned char>(contentLength);
                        memcpy(target.value.vstr.str, in.text + contentStart, static_cast<size_t>(contentLength));
                        target.value.vstr.str[contentLength] = '\0';
                    }
                }
                afterAssign = false;
                operandExpected = false;
                continue;
            }

            if (isdigit(static_cast<unsigned char>(current)))
            {
                int startColumn = getSourceColumn(in, position, column);
                int startPosition = position;
                while (isdigit(static_cast<unsigned char>(in.text[position])))
                {
                    ++position;
                    ++column;
                }
                size_t tokenLength = static_cast<size_t>(position - startPosition);
                addIntegerLiteral(in.text + startPosition, tokenLength, false,
                    line, startColumn, lextable, idtable,
                    afterAssign ? lastIdentifierIndex : -1);
                afterAssign = false;
                operandExpected = false;
                continue;
            }

            if (islower(static_cast<unsigned char>(current)))
            {
                const int startColumn = lexeme.column;
                int startPosition = position;
                while (islower(static_cast<unsigned char>(in.text[position])))
                {
                    ++position;
                    ++column;
                }
                int tokenLength = position - startPosition;
                std::string token(in.text + startPosition, static_cast<size_t>(tokenLength));
                const char* word = token.c_str();
                char keyword = getKeywordCode(word);
                setSpelling(lexeme, word, token.size());

                if (keyword != 0)
                {
                    if (keyword == KW_INTEGER)
                    {
                        currentType = IT::INT;
                        lexeme.lexema[0] = LEX_INTEGER;
                    }
                    else if (keyword == KW_STRING)
                    {
                        currentType = IT::STR;
                        lexeme.lexema[0] = LEX_STRING;
                    }
                    else
                    {
                        lexeme.lexema[0] = keyword;
                    }
                    LT::Add(lextable, lexeme);

                    if (keyword == LEX_FUNCTION)
                    {
                        functionPending = true;
                        operandExpected = true;
                    }
                    else if (keyword == LEX_RETURN || keyword == LEX_PRINT)
                    {
                        operandExpected = true;
                    }
                    else
                    {
                        operandExpected = true;
                    }
                    afterAssign = false;
                    continue;
                }

                bool builtinFunction = strcmp(word, "substr") == 0 || strcmp(word, "strlen") == 0;
                if (!builtinFunction && tokenLength > ID_MAXSIZE)
                {
                    throw Error::geterrorf(121, line, startColumn,
                        "Имя «%s» содержит %d символов, максимум %d", lexeme.spelling, tokenLength, ID_MAXSIZE);
                }
                if (!builtinFunction && !verifyIdentifierFST(word, tokenLength))
                {
                    throw Error::geterrorf(120, line, startColumn,
                        "В идентификаторе «%s» допустимы строчные латинские буквы", lexeme.spelling);
                }

                char normalizedName[ID_MAXSIZE + 1] = {};
                size_t storedLength = (std::min)(strlen(word), static_cast<size_t>(ID_MAXSIZE));
                memcpy(normalizedName, word, storedLength);
                int identifierIndex = IT::IsId(idtable, normalizedName);

                if (identifierIndex == TI_NULLIDX)
                {
                    lexeme.lexema[0] = LEX_ID;
                    lexeme.idxTI = idtable.size;
                    LT::Add(lextable, lexeme);

                    IT::IDTYPE kind = IT::V;
                    if (functionPending || builtinFunction)
                    {
                        kind = IT::F;
                        functionPending = false;
                        awaitingOpenParen = true;
                    }
                    else if (parameterDepth > 0)
                    {
                        kind = IT::P;
                    }

                    IT::Entry identifier = {};
                    fillIdEntry(identifier, word, currentType, kind, lextable.size - 1);
                    identifier.value.vint = TI_INT_DEFAULT;
                    IT::Add(idtable, identifier);
                    lastIdentifierIndex = idtable.size - 1;
                }
                else
                {
                    lexeme.lexema[0] = LEX_ID;
                    lexeme.idxTI = identifierIndex;
                    LT::Add(lextable, lexeme);
                    lastIdentifierIndex = identifierIndex;
                }

                afterAssign = false;
                operandExpected = false;
                continue;
            }

            if (static_cast<unsigned char>(current) >= 0x20 && static_cast<unsigned char>(current) <= 0x7E)
            {
                throw Error::geterrorf(123, line, lexeme.column, "Символ «%c»", current);
            }
            throw Error::geterrorf(123, line, lexeme.column,
                "Байт 0x%02X в этой позиции", static_cast<unsigned int>(static_cast<unsigned char>(current)));
        }

        lextable.endLine = in.endLine >= 0 ? in.endLine : line;
        lextable.endColumn = in.endColumn > 0 ? in.endColumn : column;
    }

}
