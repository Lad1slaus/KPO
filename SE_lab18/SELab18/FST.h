#pragma once

namespace FST
{
    using Size = decltype(sizeof(0));

    struct RELATION
    {
        char symbol;
        short nnode;
        RELATION(char c = 0x00, short ns = 0);
    };

    struct NODE
    {
        short n_relation;
        RELATION* relations;
        NODE();
        NODE(const NODE& other);
        NODE& operator=(const NODE& other);
        ~NODE();

        template<typename... Relations>
        NODE(short count, RELATION first, Relations... rest) : NODE()
        {
            const RELATION transitions[] = { first, rest... };
            assignRelations(count, transitions, sizeof...(rest) + 1);
        }

    private:
        void assignRelations(short count, const RELATION* source, Size supplied);
    };

    struct FST
    {
        char* string = nullptr;
        short position = -1;
        short nstates = 0;
        NODE* nodes = nullptr;
        short* rstates = nullptr;

        template<typename... Nodes>
        FST(const char* text, short stateCount, const NODE& first, const Nodes&... rest)
        {
            const NODE* states[] = { &first, &rest... };
            initialize(text, stateCount, states, sizeof...(rest) + 1);
        }

        ~FST();
        FST(const FST&) = delete;
        FST& operator=(const FST&) = delete;

    private:
        void initialize(const char* text, short stateCount, const NODE* const* states, Size supplied);
    };

    bool execute(FST& fst);
}
