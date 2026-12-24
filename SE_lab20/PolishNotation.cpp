#include "stdafx.h"
#include "PolishNotation.h"

namespace
{
    int Priority(char operation)
    {
        switch (operation)
        {
        case '+':
        case '-':
            return 2;
        case '*':
        case '/':
            return 3;
        default:
            return 0;
        }
    }

    void PrintLexeme(const LT::Entry& lexeme, const IT::IdTable& idtable)
    {
        switch (lexeme.lexema[0])
        {
        case LEX_OPERATOR:
            std::cout << lexeme.operation;
            break;
        case LEX_CALL:
        case LEX_ID:
        {
            const auto& id = idtable.table[lexeme.idxTI].id;
            for (char letter : id)
            {
                if (letter == '\0')
                    break;
                std::cout << letter;
            }
            if (lexeme.lexema[0] == LEX_CALL)
                std::cout << " @" << lexeme.argumentCount;
            break;
        }
        case LEX_LITERAL:
        {
            const IT::Entry& literal = idtable.table[lexeme.idxTI];
            if (literal.iddatatype == IT::INT)
                std::cout << literal.value.vint;
            else
            {
                std::cout << '\'';
                std::cout.write(literal.value.vstr.str,
                    static_cast<unsigned char>(literal.value.vstr.len));
                std::cout << '\'';
            }
            break;
        }
        }
    }
}

bool PolishNotation(int lextablePos, LT::LexTable& lextable, IT::IdTable& idtable)
{
    if (lextablePos < 0 || lextablePos >= lextable.size)
        return false;

    LT::Entry postfix[LT_MAXSIZE];
    LT::Entry operators[LT_MAXSIZE];
    int commas[LT_MAXSIZE];
    int postfixSize = 0;
    int operatorCount = 0;
    bool expectOperand = true;
    int position = lextablePos;

    auto moveOperators = [&](int minPriority)
    {
        while (operatorCount > 0 &&
            Priority(operators[operatorCount - 1].operation) >= minPriority)
        {
            postfix[postfixSize++] = operators[--operatorCount];
        }
    };

    for (; position < lextable.size; ++position)
    {
        const LT::Entry& lexeme = lextable.table[position];
        const char token = lexeme.lexema[0];
        if (token == LEX_SEMICOLON)
            break;

        switch (token)
        {
        case LEX_ID:
        case LEX_LITERAL:
            if (!expectOperand || lexeme.idxTI < 0 || lexeme.idxTI >= idtable.size)
                return false;

            if (token == LEX_ID && position + 1 < lextable.size &&
                lextable.table[position + 1].lexema[0] == LEX_LEFTHESIS)
            {
                LT::Entry call = lexeme;
                call.lexema[0] = LEX_CALL;
                operators[operatorCount] = call;
                commas[operatorCount++] = 0;
                ++position;
                break;
            }

            postfix[postfixSize++] = lexeme;
            expectOperand = false;
            break;

        case LEX_OPERATOR:
        {
            const int priority = Priority(lexeme.operation);
            if (expectOperand || priority == 0)
                return false;
            moveOperators(priority);
            operators[operatorCount] = lexeme;
            commas[operatorCount++] = -1;
            expectOperand = true;
            break;
        }

        case LEX_LEFTHESIS:
            if (!expectOperand)
                return false;
            operators[operatorCount] = lexeme;
            commas[operatorCount++] = -1;
            break;

        case LEX_COMMA:
            if (expectOperand)
                return false;
            moveOperators(1);
            if (operatorCount == 0 || commas[operatorCount - 1] < 0)
                return false;
            ++commas[operatorCount - 1];
            expectOperand = true;
            break;

        case LEX_RIGHTHESIS:
        {
            if (expectOperand)
                return false;
            moveOperators(1);
            if (operatorCount == 0)
                return false;

            --operatorCount;
            if (commas[operatorCount] >= 0)
            {
                operators[operatorCount].argumentCount = commas[operatorCount] + 1;
                postfix[postfixSize++] = operators[operatorCount];
            }
            break;
        }

        default:
            return false;
        }
    }

    if (expectOperand || position == lextable.size)
        return false;
    moveOperators(1);
    if (operatorCount > 0 || postfixSize > position - lextablePos)
        return false;

    // Перенесённые лексемы сохраняют ссылки, а ТИ получает новые позиции.
    const int noId = static_cast<int>(LT_TI_NULLIDX);
    for (int i = lextablePos; i < position; ++i)
    {
        const int index = lextable.table[i].idxTI;
        if (index != noId && idtable.table[index].idxfirstLE == i)
            idtable.table[index].idxfirstLE = -1;
    }

    const LT::Entry semicolon = lextable.table[position];
    int destination = lextablePos;
    bool first = true;
    std::cout << "ПОЛИЗ: ";
    for (int i = 0; i < postfixSize; ++i)
    {
        const LT::Entry& lexeme = postfix[i];
        const int index = lexeme.idxTI;
        if (index != noId && idtable.table[index].idxfirstLE == -1)
            idtable.table[index].idxfirstLE = destination;
        lextable.table[destination++] = lexeme;

        if (!first)
            std::cout << ' ';
        PrintLexeme(lexeme, idtable);
        first = false;
    }
    std::cout << '\n';

    lextable.table[destination++] = semicolon;
    while (destination <= position)
        lextable.table[destination++] = LT::Entry(LEX_POLISH_FILL, semicolon.sn);

    return true;
}
