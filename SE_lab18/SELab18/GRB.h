#pragma once

#include <cstdarg>
#include <initializer_list>
#include "Error.h"

typedef short GRBALPHABET;

namespace GRB
{
    struct Rule
    {
        GRBALPHABET nn;
        int iderror;
        short size;

        struct Chain
        {
            short size;
            GRBALPHABET* nt;

            Chain();
            Chain(short psize, int first, ...);
            explicit Chain(std::initializer_list<GRBALPHABET> symbols);
            Chain(const Chain& other);
            Chain(Chain&& other) noexcept;
            Chain& operator=(const Chain& other);
            Chain& operator=(Chain&& other) noexcept;
            ~Chain();

            char* getCChain(char* buffer);

            static GRBALPHABET T(char value)
            {
                return static_cast<GRBALPHABET>(value);
            }

            static GRBALPHABET N(char value)
            {
                return static_cast<GRBALPHABET>(-value);
            }

            static bool isT(GRBALPHABET value)
            {
                return value > 0;
            }

            static bool isN(GRBALPHABET value)
            {
                return value < 0;
            }

            static char alphabet_to_char(GRBALPHABET value)
            {
                return isT(value)
                    ? static_cast<char>(value)
                    : static_cast<char>(-value);
            }
        };

        Chain* chains;

        Rule();
        Rule(GRBALPHABET left, int errorId, std::initializer_list<Chain> right);
        Rule(const Rule& other);
        Rule(Rule&& other) noexcept;
        Rule& operator=(const Rule& other);
        Rule& operator=(Rule&& other) noexcept;
        ~Rule();

        char* getCRule(char* buffer, short chainIndex);
        short getNextChain(GRBALPHABET first, Chain& result, short startIndex);
    };

    struct Greibach
    {
        short size;
        GRBALPHABET startN;
        GRBALPHABET stbottomT;
        Rule* rules;

        Greibach();
        Greibach(GRBALPHABET start, GRBALPHABET bottom,
            std::initializer_list<Rule> grammarRules);
        Greibach(const Greibach& other);
        Greibach(Greibach&& other) noexcept;
        Greibach& operator=(const Greibach& other);
        Greibach& operator=(Greibach&& other) noexcept;
        ~Greibach();

        short getRule(GRBALPHABET left, Rule& result);
        Rule getRule(short index);
    };

    Greibach getGreibach();
}
