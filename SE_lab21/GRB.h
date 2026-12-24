#pragma once

#include <string>
#include <vector>

using GRBALPHABET = short;

namespace GRB {
    struct Rule {
        struct Chain : std::vector<GRBALPHABET>
        {
            using std::vector<GRBALPHABET>::vector;

            static GRBALPHABET T(char value) { return static_cast<GRBALPHABET>(value); }
            static GRBALPHABET N(char value) { return static_cast<GRBALPHABET>(-value); }
            static bool isT(GRBALPHABET symbol) { return symbol > 0; }
            static char alphabet_to_char(GRBALPHABET symbol) {
                return static_cast<char>(isT(symbol) ? symbol : -symbol);
            }
        };

        GRBALPHABET nn;
        int iderror;
        std::vector<Chain> chains;

        short getNextChain(GRBALPHABET terminal, short index) const;
        std::string getCRule(short index) const;
    };

    struct Greibach {
        GRBALPHABET startN;
        GRBALPHABET stbottomT;
        std::vector<Rule> rules;

        short getRule(GRBALPHABET left) const;
    };

    Greibach getGreibach();
}
