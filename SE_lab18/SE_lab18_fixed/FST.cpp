#include "stdafx.h"

namespace FST
{
	RELATION::RELATION(char c, short ns)
	{
		symbol = c;
		nnode = ns;
	}

	NODE::NODE()
	{
		n_relation = 0;
		relations = nullptr;
	}

	NODE::NODE(short n, RELATION rel, ...)
	{
		n_relation = n;
		relations = new RELATION[n];
		relations[0] = rel;

		va_list ap;
		va_start(ap, rel);
		for (short i = 1; i < n; i++)
			relations[i] = va_arg(ap, RELATION);
		va_end(ap);
	}

	FST::FST(char* s, short ns, NODE n, ...)
	{
		string = s;
		nstates = ns;
		position = -1;

		nodes = new NODE[ns];
		nodes[0] = n;

		va_list ap;
		va_start(ap, n);
		for (short i = 1; i < ns; i++)
			nodes[i] = va_arg(ap, NODE);
		va_end(ap);

		rstates = new short[ns];
		for (short i = 0; i < ns; i++)
			rstates[i] = -1;
		rstates[0] = 0;
	}

	bool execute(FST& fst)
	{
		short lstring = (short)std::strlen(fst.string);

		// rstates и next - два массива состояний, меняются местами на каждом такте
		short* next = new short[fst.nstates];

		for (short s = 0; s < fst.nstates; s++)
			fst.rstates[s] = -1;
		fst.rstates[0] = 0;
		fst.position = 0;
		bool rc = true;

		for (short i = 0; i < lstring && rc; i++)
		{
			rc = false;
			for (short s = 0; s < fst.nstates; s++)
				next[s] = -1;
			for (short s = 0; s < fst.nstates; s++)
			{
				if (fst.rstates[s] == fst.position)
				{
					for (short j = 0; j < fst.nodes[s].n_relation; j++)
					{
						RELATION& r = fst.nodes[s].relations[j];
						if (r.symbol == fst.string[fst.position])
						{
							next[r.nnode] = fst.position + 1;
							rc = true;
						}
					}
				}
			}
			short* tmp = fst.rstates;
			fst.rstates = next;
			next = tmp;
			fst.position++;
		}

		delete[] next;

		return rc && fst.rstates[fst.nstates - 1] == lstring;
	}
}
