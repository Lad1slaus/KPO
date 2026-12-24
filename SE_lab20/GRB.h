#pragma once
#include "Error.h"

typedef short GRBALPHABET;

namespace GRB
{
    struct Rule
    {
        GRBALPHABET nn; // левый нетерминал
        int iderror;
        short size; // количество цепочек
        struct Chain // цепочка
        {
            short size;
            GRBALPHABET* nt; // цепочка терминалов
            Chain() 
            { 
                size = 0; 
                nt = 0; 
            }
            Chain(
                short psize,
                GRBALPHABET s, ...
            );
            char* getCChain(char* b);
            static GRBALPHABET T(char t) 
            { 
                return GRBALPHABET(t); 
            } 
            static GRBALPHABET N(char n) 
            { 
                return -GRBALPHABET(n); 
            } 
            static bool isT(GRBALPHABET s) 
            { 
                return s > 0; 
            } 
            static bool isN(GRBALPHABET s) 
            { 
                return !isT(s); 
            } 

            static char alphabet_to_char(GRBALPHABET s) 
            { 
                return isT(s) ? char(s) : char(-s); 
            } 
        } *chains;
        Rule() { nn = 0x00; size = 0; chains = 0; }
        Rule(
            GRBALPHABET pnn,
            int piderror,
            short psize,
            Chain c, ... // Множество цепочек
        );
        char* getCRule( 
            char* b, 
            short nchain // Номер цепочки
        );
        short getNextChain(
            GRBALPHABET t, // Первый символ цепочки
            Rule::Chain& pchain,
            short j
        );
    };

    struct Greibach
    {
        short size;
        GRBALPHABET startN;
        GRBALPHABET stbottomT;
        Rule* rules;
        Greibach() { size = 0; startN = 0; stbottomT = 0; rules = 0; }
        Greibach(
            GRBALPHABET pstartN,
            GRBALPHABET pstbottomT,
            short psize, 
            Rule r, ...  
        );
        short getRule(  // Правило по левому символу
            GRBALPHABET pnn,  
            Rule& prule  
        );
        Rule getRule(short n); // Правило по номеру
    };

    Greibach getGreibach();
}
