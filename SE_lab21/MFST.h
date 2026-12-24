#pragma once

#include <array>
#include <cstddef>
#include <vector>

#include "Error.h"
#include "GRB.h"
#include "Lex.h"
#include "Tree.h"

namespace MFST
{
    class Mfst
    {
    public:
        Mfst(LEX::LEX lexicalResult, const GRB::Greibach& grammar);
        bool start();
        Error::ERROR getLastError() const;
        const Tree::Node& getTree() const;

    private:
        enum RC_STEP { NS_OK, NS_NORULE, NS_NORULECHAIN, TS_OK, TS_NOK };

        struct StackNode
        {
            GRBALPHABET symbol;
            size_t previous;
        };

        struct Production
        {
            short rule = -1;
            short chain = -1;
        };

        struct MfstState
        {
            int position;
            size_t top;
            size_t stackSize;
            size_t productionCount;
            short nextChain;
        };

        struct MfstDiagnosis
        {
            int position = -1;
            RC_STEP step = NS_NORULE;
            Production production;
            GRBALPHABET expected = 0;
        };

        static const char* stepName(RC_STEP result);
        static int diagnosisWeight(const MfstDiagnosis& diagnosis);
        void push(GRBALPHABET symbol);
        void savestate(short nextChain);
        bool reststate();
        RC_STEP step();
        void printTrace(int number) const;
        void savediagnosis(RC_STEP result);
        bool fail();
        Tree::Node buildNode(GRBALPHABET symbol, size_t& productionIndex, int& tokenIndex) const;

        const GRB::Greibach& grebach;
        LT::LexTable lextable;
        std::vector<GRBALPHABET> lenta;
        std::vector<StackNode> stack{{ 0, 0 }};
        size_t top = 0;
        std::vector<MfstState> storestate;
        std::vector<Production> productions;
        int lenta_position = 0;
        short nextChain = 0;
        Production active;
        Production traced;
        std::array<MfstDiagnosis, 3> diagnosis{};
        Error::ERROR lastError = Error::geterror(0);
        Tree::Node tree;
    };
}
