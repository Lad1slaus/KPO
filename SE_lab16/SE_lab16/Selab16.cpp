#include <iostream>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
#include "FST.h"

// Вариант 10 с добавленным 'x+' перед 'd':
// begin;(□)* return;(□)*(abs(calc+pr);)+ □* en x+ d;
// (□ - пробел)
#define NODES_VARIANT10 \
	FST::NODE(1, FST::RELATION('b', 1)), \
	FST::NODE(1, FST::RELATION('e', 2)), \
	FST::NODE(1, FST::RELATION('g', 3)), \
	FST::NODE(1, FST::RELATION('i', 4)), \
	FST::NODE(1, FST::RELATION('n', 5)), \
	FST::NODE(1, FST::RELATION(';', 6)), \
	FST::NODE(2, FST::RELATION(' ', 6), FST::RELATION('r', 7)), \
	FST::NODE(1, FST::RELATION('e', 8)), \
	FST::NODE(1, FST::RELATION('t', 9)), \
	FST::NODE(1, FST::RELATION('u', 10)), \
	FST::NODE(1, FST::RELATION('r', 11)), \
	FST::NODE(1, FST::RELATION('n', 12)), \
	FST::NODE(1, FST::RELATION(';', 13)), \
	FST::NODE(2, FST::RELATION(' ', 13), FST::RELATION('a', 14)), \
	FST::NODE(1, FST::RELATION('b', 15)), \
	FST::NODE(1, FST::RELATION('s', 16)), \
	FST::NODE(2, FST::RELATION('c', 17), FST::RELATION('p', 21)), \
	FST::NODE(1, FST::RELATION('a', 18)), \
	FST::NODE(1, FST::RELATION('l', 19)), \
	FST::NODE(1, FST::RELATION('c', 20)), \
	FST::NODE(1, FST::RELATION(';', 22)), \
	FST::NODE(1, FST::RELATION('r', 20)), \
	FST::NODE(3, FST::RELATION('a', 14), FST::RELATION(' ', 23), FST::RELATION('e', 24)), \
	FST::NODE(2, FST::RELATION(' ', 23), FST::RELATION('e', 24)), \
	FST::NODE(1, FST::RELATION('n', 25)), \
	FST::NODE(1, FST::RELATION('x', 26)), \
	FST::NODE(2, FST::RELATION('x', 26), FST::RELATION('d', 27)), \
	FST::NODE(1, FST::RELATION(';', 28)), \
	FST::NODE()

static void check(FST::FST& f)
{
	if (FST::execute(f))
		std::cout << "Цепочка \"" << f.string << "\" распознана" << std::endl;
	else
		std::cout << "Цепочка \"" << f.string << "\" не распознана" << std::endl;
}

int main()
{
#ifdef _WIN32
	SetConsoleOutputCP(CP_UTF8);
#endif


	{
		FST::FST fst(
			(char*)"begin;return;abscalc;enxd;",
			29, NODES_VARIANT10
		);
		check(fst);
	}

	{
		FST::FST fst(
			(char*)"begin;return;abspr;end;",
			28, NODES_VARIANT10
		);
		check(fst);
	}


	{
		FST::FST fst(
			(char*)"begin; return; abscalc; end;",
			28, NODES_VARIANT10
		);
		check(fst);
	}

	{
		FST::FST fst(
			(char*)"begin;   return;   abspr;abscalc;abspr;   end;",
			28, NODES_VARIANT10
		);
		check(fst);
	}

	{
		FST::FST fst(
			(char*)"begin;return;abscalc;abscalc;abscalc;end;",
			28, NODES_VARIANT10
		);
		check(fst);
	}

	{
		FST::FST fst(
			(char*)"begin; return;abspr;     end;",
			29, NODES_VARIANT10
		);
		check(fst);
	}

	{
		FST::FST fst(
			(char*)"begin;       return;      abscalc;abspr;abspr;abscalc;end;",
			29, NODES_VARIANT10
		);
		check(fst);
	}

	// 8. НЕ распознана: нет последней ';'
	{
		FST::FST fst(
			(char*)"begin;return;abspr;end",
			29, NODES_VARIANT10
		);
		check(fst);
	}

	// 9. НЕ распознана: нет 'x' (слово 'end' вместо 'enxd')
	{
		FST::FST fst(
			(char*)"begin;return;abscalc;end;",
			29, NODES_VARIANT10
		);
		check(fst);
	}

	// Пример с рис. 2
	{
		FST::FST fst1(
			(char*)"aaabbaba",
			4,
			FST::NODE(3, FST::RELATION('a', 0), FST::RELATION('b', 0), FST::RELATION('a', 1)),
			FST::NODE(1, FST::RELATION('b', 2)),
			FST::NODE(1, FST::RELATION('a', 3)),
			FST::NODE()
		);
		check(fst1);

		FST::FST fst2(
			(char*)"aaabbabba",
			4,
			FST::NODE(3, FST::RELATION('a', 0), FST::RELATION('b', 0), FST::RELATION('a', 1)),
			FST::NODE(1, FST::RELATION('b', 2)),
			FST::NODE(1, FST::RELATION('a', 3)),
			FST::NODE()
		);
		check(fst2);
	}

#ifdef _WIN32
	system("pause");
#endif
	return 0;
}