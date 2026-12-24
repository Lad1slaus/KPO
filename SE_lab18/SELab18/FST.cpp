#include "FST.h"
#include "Error.h"

namespace FST
{
    RELATION::RELATION(char c, short ns) : symbol(c), nnode(ns)
    {
    }

    NODE::NODE() : n_relation(0), relations(nullptr)
    {
    }

    NODE::NODE(const NODE& other) : NODE()
    {
        assignRelations(other.n_relation, other.relations, other.n_relation);
    }

    NODE& NODE::operator=(const NODE& other)
    {
        if (this != &other)
        {
            assignRelations(other.n_relation, other.relations, other.n_relation);
        }
        return *this;
    }

    NODE::~NODE()
    {
        delete[] relations;
    }

    void NODE::assignRelations(short count, const RELATION* source, Size supplied)
    {
        if (count < 0 || static_cast<Size>(count) != supplied)
        {
            throw Error::geterrorf(1, -1, -1,
                "В узле FST заявлено переходов: %d, передано: %zu", count, supplied);
        }

        RELATION* copy = count == 0 ? nullptr : new RELATION[count];
        for (short index = 0; index < count; ++index)
        {
            copy[index] = source[index];
        }
        delete[] relations;
        relations = copy;
        n_relation = count;
    }

    void FST::initialize(const char* text, short stateCount, const NODE* const* states, Size supplied)
    {
        if (text == nullptr)
        {
            throw Error::geterrorf(1, -1, -1, "В автомат FST не передана входная строка");
        }
        if (stateCount < 2 || static_cast<Size>(stateCount) != supplied)
        {
            throw Error::geterrorf(1, -1, -1,
                "В автомате FST заявлено состояний: %d, передано: %zu, минимум: 2", stateCount, supplied);
        }

        Size length = 0;
        while (text[length] != '\0')
        {
            ++length;
        }

        try
        {
            string = new char[length + 1];
            for (Size index = 0; index <= length; ++index)
            {
                string[index] = text[index];
            }

            nodes = new NODE[stateCount];
            for (short index = 0; index < stateCount; ++index)
            {
                nodes[index] = *states[index];
            }

            // The two halves hold states before and after reading one input symbol.
            rstates = new short[static_cast<Size>(stateCount) * 2];
            for (short index = 0; index < stateCount; ++index)
            {
                rstates[index] = -1;
            }
            rstates[0] = 0;
            nstates = stateCount;
        }
        catch (...)
        {
            delete[] nodes;
            delete[] rstates;
            delete[] string;
            throw;
        }
    }

    FST::~FST()
    {
        delete[] nodes;
        delete[] rstates;
        delete[] string;
    }

    bool execute(FST& fst)
    {
        if (fst.string == nullptr || fst.nodes == nullptr || fst.rstates == nullptr || fst.nstates < 2)
        {
            return false;
        }

        short* current = fst.rstates;
        short* next = current + fst.nstates;
        for (short state = 0; state < fst.nstates; ++state)
        {
            current[state] = -1;
        }
        current[0] = 0;
        fst.position = -1;

        int position = 0;
        for (; fst.string[position] != '\0'; ++position)
        {
            fst.position = static_cast<short>(position);
            char symbol = fst.string[position];
            for (short state = 0; state < fst.nstates; ++state)
            {
                next[state] = -1;
            }

            for (short state = 0; state < fst.nstates; ++state)
            {
                if (current[state] != position)
                {
                    continue;
                }

                for (short relation = 0; relation < fst.nodes[state].n_relation; ++relation)
                {
                    const RELATION& edge = fst.nodes[state].relations[relation];
                    if ((edge.symbol == symbol || edge.symbol == 0) &&
                        edge.nnode >= 0 && edge.nnode < fst.nstates)
                    {
                        next[edge.nnode] = static_cast<short>(position + 1);
                    }
                }
            }

            short* previous = current;
            current = next;
            next = previous;
        }

        return current[fst.nstates - 1] == position;
    }
}
