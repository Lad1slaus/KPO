#pragma once

#include "GRB.h"
#include "Error.h"
#include "Lex.h"

#define MFST_DIAGN_NUMBER 3

class MFSTSTACK
{
public:
    using Size = decltype(sizeof(0));

    MFSTSTACK() = default;
    MFSTSTACK(const MFSTSTACK& other);
    MFSTSTACK& operator=(const MFSTSTACK& other);
    ~MFSTSTACK();

    bool empty() const { return count == 0; }
    Size size() const { return count; }
    short top() const { return symbols[count - 1].symbol; }
    short topRule() const { return symbols[count - 1].rule; }
    short fromTop(Size offset) const { return symbols[count - 1 - offset].symbol; }
    void push(short symbol, short rule = -1);
    void pop() { --count; }
    void swap(MFSTSTACK& other) noexcept;

private:
    struct Entry
    {
        short symbol;
        short rule;
    };

    Entry* symbols = nullptr;
    Size count = 0;
    Size capacity = 0;
};

namespace MFST
{
    struct MfstState
    {
        short lenta_position;
        short nrule;
        short nrulechain;
        MFSTSTACK st;
        MfstState();
        MfstState(short position, const MFSTSTACK& stack, short rule, short ruleChain);
    };

    struct Mfst
    {
        enum RC_STEP
        {
            NS_OK,
            NS_NORULE,
            NS_NORULECHAIN,
            NS_ERROR,
            TS_OK,
            TS_NOK,
            LENTA_END,
            SURPRISE
        };

        struct MfstDiagnosis
        {
            short lenta_position;
            RC_STEP rc_step;
            short nrule;
            short nrule_chain;
            char expected[128] = {};
            MfstDiagnosis();
            MfstDiagnosis(short position, RC_STEP step, short rule, short ruleChain);
            void addExpected(GRBALPHABET terminal);
        };

        MfstDiagnosis diagnosis[MFST_DIAGN_NUMBER];
        short diagnosis_count;
        Error::ERROR lastError;
        GRBALPHABET* lenta;
        short lenta_position;
        short nrule;
        short nrulechain;
        short lenta_size;
        GRB::Greibach grebach;
        LEX::LEX lex;
        MFSTSTACK st;

        Mfst();
        Mfst(LEX::LEX lexicalResult, GRB::Greibach grammar);
        ~Mfst();
        Mfst(const Mfst&) = delete;
        Mfst& operator=(const Mfst&) = delete;

        char* getCSt(char* buffer);
        char* getCLenta(char* buffer, short position, short count = 25);
        char* getDiagnosis(short index, char* buffer, MFSTSTACK::Size capacity = 128);
        bool savestate();
        bool reststate();
        bool push_chain(const GRB::Rule::Chain& chain);
        RC_STEP step();
        bool start();
        bool savediagnosis(RC_STEP stepCode);
        Error::ERROR getLastError() const;

    private:
        RC_STEP recover(RC_STEP reason);
        void printTrace(RC_STEP previousStep);
        Error::ERROR describeDiagnosis(const MfstDiagnosis& failure);

        struct SavedState
        {
            MfstState state;
            SavedState* previous;
        };

        SavedState* savedStates = nullptr;
        int step_counter = 0;
        bool have_resume = false;
    };
}
