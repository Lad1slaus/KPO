#include "FST.h"
#include <cstdarg>		// va_list, va_start, va_arg, va_end - для функций со списком параметров "..."
#include <cstring>		// strlen
// #define FST_TRACE	// раскомментировать для пошаговой трассировки массива rstates
#ifdef FST_TRACE
#include <iostream>
#endif

namespace FST
{
	// Конструктор ребра символ c, по которому идёт переход в состояние ns
	RELATION::RELATION(char c, short ns)
	{
		symbol = c;		
		nnode = ns;		
	}

	// Конструктор пустой вершины
	NODE::NODE()
	{
		n_relation = 0;			// рёбер нет
		relations = nullptr;	// массив рёбер пуст
	}

	// Конструктор вершины с n исходящими рёбрами; рёбра передаются списком "..."
	NODE::NODE(short n, RELATION rel, ...)
	{
		n_relation = n;					// число рёбер
		relations = new RELATION[n];	
		relations[0] = rel;				

		va_list ap;						// доступ к остальным параметрам
		va_start(ap, rel);				
		for (short i = 1; i < n; i++)
			relations[i] = va_arg(ap, RELATION);	// читаем остальные n-1 рёбер по порядку
		va_end(ap);
	}

	// Конструктор автомата цепочка s, ns состояний, затем ns вершин графа переходов
	FST::FST(char* s, short ns, NODE n, ...)
	{
		string = s;			// цепочка для разбора
		nstates = ns;		// число состояний
		position = -1;	

		nodes = new NODE[ns];	// граф переходов
		nodes[0] = n;		

		va_list ap;
		va_start(ap, n);
		for (short i = 1; i < ns; i++)
			nodes[i] = va_arg(ap, NODE);	
		va_end(ap);

		rstates = new short[ns];	// массив возможных состояний автомата
		for (short i = 0; i < ns; i++)
			rstates[i] = -1;		// -1 = "в это состояние автомат попасть не может"
		rstates[0] = 0;			
	}


	bool execute(FST& fst)
	{
		short lstring = (short)std::strlen(fst.string);	// количество значимых символов цепочки

		short* next = new short[fst.nstates];	// второй массив: сюда пишется результат такта

		// Начальная установка: автомат только в состоянии 0, разобрано 0 символов
		for (short s = 0; s < fst.nstates; s++)
			fst.rstates[s] = -1;
		fst.rstates[0] = 0;
		fst.position = 0;						// текущая позиция в цепочке

		bool rc = true;		// удалось ли на последнем такте сделать хотя бы один переход


		// Один проход цикла = один такт = разбор символа string[position].
		for (short i = 0; i < lstring && rc; i++)
		{
			rc = false;
			for (short s = 0; s < fst.nstates; s++)
				next[s] = -1;				

			// Перебираем все состояния, в которых автомат может быть сейчас
			for (short s = 0; s < fst.nstates; s++)
			{
				
				if (fst.rstates[s] == fst.position)// Состояние s "активно", если в него пришли, разобрав ровно position символов
				{
					
					for (short j = 0; j < fst.nodes[s].n_relation; j++)// Просматриваем все рёбра, выходящие из состояния s
					{
						RELATION& r = fst.nodes[s].relations[j];
						
						if (r.symbol == fst.string[fst.position])// Если символ ребра совпал с текущим символом цепочки - переход возможен
						{

							next[r.nnode] = fst.position + 1;
							rc = true;			// на этом такте переход состоялся
						}
					}
				}
			}

			// Результат такта становится исходным для следующего: массивы меняются местами,
			short* tmp = fst.rstates;
			fst.rstates = next;
			next = tmp;
#ifdef FST_TRACE
			std::cout << "  такт " << fst.position << " '" << fst.string[fst.position] << "'  rstates = [";
			for (short s = 0; s < fst.nstates; s++)
				std::cout << fst.rstates[s] << (s + 1 < fst.nstates ? ", " : "");
			std::cout << "]" << std::endl;
#endif
			fst.position++;		// переходим к следующему символу цепочки
		}

		delete[] next;			// освобождаем вспомогательный массив

		// Цепочка распознана, если разбор не оборвался (rc) и автомат оказался в конечном
		return rc && fst.rstates[fst.nstates - 1] == lstring;
	}
}