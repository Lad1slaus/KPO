#pragma once
#include "Error.h"

#define LEXEMA_FIXSIZE 1
#define LT_MAXSIZE     4096
#define LT_TI_NULLIDX  0xffffffff

#define LEX_INTEGER     't'
#define LEX_STRING      't'
#define LEX_ID          'i'
#define LEX_LITERAL     'l'
#define LEX_FUNCTION    'f'
#define LEX_DECLARE     'd'
#define LEX_RETURN      'r'
#define LEX_PRINT       'p'
#define LEX_MAIN        'm'
#define LEX_SEMICOLON   ';'
#define LEX_COMMA       ','
#define LEX_LEFTBRACE   '{'
#define LEX_BRACELET    '}'
#define LEX_LEFTHESIS   '('
#define LEX_RIGHTHESIS  ')'
#define LEX_OPERATOR    'v'
#define LEX_CALL        '@'
#define LEX_POLISH_FILL '#'
#define LEX_ASSIGN      '='

namespace LT
{
    struct Entry
    {
        char lexema[LEXEMA_FIXSIZE];
        int  sn;
        int  idxTI;
        char operation = '\0';
        int  argumentCount = 0;

        Entry() { lexema[0] = 0x00; sn = 0; idxTI = LT_TI_NULLIDX; }
        Entry(char plexema, int psn) { lexema[0] = plexema; sn = psn; idxTI = LT_TI_NULLIDX; }
    };

    struct LexTable
    {
        int    maxsize;
        int    size;
        Entry* table;
    };

    LexTable Create(int size);
    void     Add(LexTable& lextable, Entry entry);
    Entry    GetEntry(LexTable& lextable, int n);
    void     Delete(LexTable& lextable);
}
