#pragma once
#define LEXEMA_FIXSIZE 1
#define LT_MAXSIZE     4096
#define LT_TI_NULLIDX  (-1)
#define LEX_INTEGER    't'
#define LEX_STRING     't'
#define LEX_ID         'i'
#define LEX_LITERAL    'l'
#define LEX_FUNCTION   'f'
#define LEX_DECLARE    'd'
#define LEX_RETURN     'r'
#define LEX_PRINT      'p'
#define LEX_SEMICOLON  ';'
#define LEX_COMMA      ','
#define LEX_LEFTBRACE  '{'
#define LEX_BRACELET   '}'
#define LEX_LEFTHESIS  '('
#define LEX_RiGHTHESIS ')'
#define LEX_PLUS       'v'
#define LEX_MINUS      'v'
#define LEX_STAR       'v'
#define LEX_DIRSLASH   'v'

namespace LT
{
	struct Entry
	{
		char lexema[LEXEMA_FIXSIZE];
		int sn;
		int idxTI;
		int column = -1;
		char spelling[32] = {};
	};

	struct LexTable
	{
		int maxsize;
		int size;
		Entry* table;
		int endLine = -1;
		int endColumn = -1;
	};
	LexTable Create(
		int size
	);
	void Add(
		LexTable& lextable,
		Entry entry
	);

	Entry GetEntry(
		LexTable& lextable,
		int n
	);
	void Delete(LexTable& lextable);
};
