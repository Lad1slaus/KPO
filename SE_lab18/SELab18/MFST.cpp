#include "MFST.h"
#include "Out.h"

MFSTSTACK::MFSTSTACK(const MFSTSTACK& other)
    : symbols(other.empty() ? nullptr : new Entry[other.count]),
      count(other.count), capacity(other.count)
{
    for (Size i = 0; i < count; ++i)
    {
        symbols[i] = other.symbols[i];
    }
}

MFSTSTACK& MFSTSTACK::operator=(const MFSTSTACK& other)
{
    if (this != &other)
    {
        MFSTSTACK copy(other);
        swap(copy);
    }
    return *this;
}

MFSTSTACK::~MFSTSTACK()
{
    delete[] symbols;
}

void MFSTSTACK::push(short symbol, short rule)
{
    if (count == capacity)
    {
        const Size newCapacity = capacity == 0 ? 8 : capacity * 2;
        Entry* expanded = new Entry[newCapacity];
        for (Size i = 0; i < count; ++i)
        {
            expanded[i] = symbols[i];
        }
        delete[] symbols;
        symbols = expanded;
        capacity = newCapacity;
    }
    symbols[count++] = {symbol, rule};
}

void MFSTSTACK::swap(MFSTSTACK& other) noexcept
{
    Entry* oldSymbols = symbols;
    Size oldCount = count;
    Size oldCapacity = capacity;
    symbols = other.symbols;
    count = other.count;
    capacity = other.capacity;
    other.symbols = oldSymbols;
    other.count = oldCount;
    other.capacity = oldCapacity;
}

namespace MFST
{
    MfstState::MfstState() : lenta_position(0), nrule(-1), nrulechain(-1)
    {
    }

    MfstState::MfstState(short position, const MFSTSTACK& stack, short rule, short ruleChain)
        : lenta_position(position), nrule(rule), nrulechain(ruleChain), st(stack)
    {
    }

    Mfst::MfstDiagnosis::MfstDiagnosis()
        : lenta_position(0), rc_step(SURPRISE), nrule(-1), nrule_chain(-1)
    {
    }

    Mfst::MfstDiagnosis::MfstDiagnosis(short position, RC_STEP step, short rule, short ruleChain)
        : lenta_position(position), rc_step(step), nrule(rule), nrule_chain(ruleChain)
    {
    }

    void Mfst::MfstDiagnosis::addExpected(GRBALPHABET terminal)
    {
        if (!GRB::Rule::Chain::isT(terminal) ||
            terminal >= static_cast<GRBALPHABET>(sizeof(expected)))
        {
            return;
        }
        const char code = GRB::Rule::Chain::alphabet_to_char(terminal);
        for (MFSTSTACK::Size i = 0; i + 1 < sizeof(expected); ++i)
        {
            if (expected[i] == code)
            {
                return;
            }
            if (expected[i] == '\0')
            {
                expected[i] = code;
                return;
            }
        }
    }

    Mfst::Mfst()
        : diagnosis_count(0), lastError(Error::geterror(0)), lenta(nullptr), lenta_position(0), nrule(-1),
          nrulechain(-1), lenta_size(0), lex{ { 0, 0, nullptr }, { 0, 0, nullptr } }
    {
    }

    Mfst::Mfst(LEX::LEX lexicalResult, GRB::Greibach grammar)
        : diagnosis_count(0), lastError(Error::geterror(0)), lenta(nullptr), lenta_position(0), nrule(-1),
          nrulechain(-1), lenta_size(0), grebach(grammar), lex(lexicalResult)
    {
        constexpr int maxTapeSize = static_cast<unsigned short>(-1) / 2;
        if (lex.lextable.size < 0 || lex.lextable.size >= maxTapeSize)
        {
            throw Error::geterrorf(125, -1, -1,
                "На вход анализатора передано %d лексем, допустимо не более %d", lex.lextable.size, maxTapeSize - 1);
        }

        if ((lex.lextable.size > 0 && lex.lextable.table == nullptr) ||
            (lex.idtable.size > 0 && lex.idtable.table == nullptr))
        {
            throw Error::geterrorf(1, -1, -1,
                "Для непустой таблицы лексем или идентификаторов не выделена память");
        }

        const bool hasEndMarker = lex.lextable.size > 0 &&
            GRB::Rule::Chain::T(lex.lextable.table[lex.lextable.size - 1].lexema[0]) == grebach.stbottomT;
        lenta_size = static_cast<short>(lex.lextable.size + (hasEndMarker ? 0 : 1));
        st.push(grebach.stbottomT);
        st.push(grebach.startN);
        lenta = new GRBALPHABET[lenta_size];
        for (short i = 0; i < lex.lextable.size; ++i)
        {
            lenta[i] = GRB::Rule::Chain::T(lex.lextable.table[i].lexema[0]);
        }
        if (!hasEndMarker)
        {
            lenta[lex.lextable.size] = grebach.stbottomT;
        }
    }

    Mfst::~Mfst()
    {
        delete[] lenta;
        while (savedStates != nullptr)
        {
            SavedState* saved = savedStates;
            savedStates = saved->previous;
            delete saved;
        }
    }

    bool Mfst::savestate()
    {
        savedStates = new SavedState{MfstState(lenta_position, st, nrule, nrulechain), savedStates};
        return true;
    }

    bool Mfst::reststate()
    {
        if (savedStates == nullptr)
        {
            return false;
        }

        SavedState* saved = savedStates;
        lenta_position = saved->state.lenta_position;
        st.swap(saved->state.st);
        nrule = saved->state.nrule;
        nrulechain = saved->state.nrulechain;
        savedStates = saved->previous;
        delete saved;
        have_resume = true;
        return true;
    }

    bool Mfst::push_chain(const GRB::Rule::Chain& chain)
    {
        for (int i = static_cast<int>(chain.size) - 1; i >= 0; --i)
        {
            st.push(chain.nt[i], nrule);
        }
        return true;
    }

    Mfst::RC_STEP Mfst::recover(RC_STEP reason)
    {
        savediagnosis(reason);
        if (!reststate())
        {
            return NS_NORULE;
        }
        return reason == TS_NOK || reason == LENTA_END ? TS_NOK : NS_NORULECHAIN;
    }

    Mfst::RC_STEP Mfst::step()
    {
        ++step_counter;
        if (lenta == nullptr || lenta_position < 0)
        {
            return recover(NS_ERROR);
        }
        if (lenta_position >= lenta_size)
        {
            if (st.empty() || (st.size() == 1 && st.top() == grebach.stbottomT))
            {
                return LENTA_END;
            }
            return recover(LENTA_END);
        }
        if (st.empty())
        {
            return recover(NS_ERROR);
        }

        const GRBALPHABET top = st.top();
        if (GRB::Rule::Chain::isT(top))
        {
            have_resume = false;
            if (top != lenta[lenta_position])
            {
                return recover(TS_NOK);
            }

            st.pop();
            ++lenta_position;
            nrule = -1;
            nrulechain = -1;
            return TS_OK;
        }

        GRB::Rule rule;
        nrule = grebach.getRule(top, rule);
        if (nrule < 0)
        {
            return recover(NS_NORULE);
        }

        if (!have_resume)
        {
            nrulechain = -1;
        }
        have_resume = false;
        const short firstAlternative = static_cast<short>(nrulechain + 1);
        GRB::Rule::Chain chain;
        const short chainIndex = rule.getNextChain(lenta[lenta_position], chain, firstAlternative);
        if (chainIndex < 0)
        {
            return recover(NS_NORULECHAIN);
        }

        nrulechain = chainIndex;
        if (chainIndex + 1 < rule.size)
        {
            savestate();
        }

        st.pop();
        push_chain(chain);
        return NS_OK;
    }

    void Mfst::printTrace(RC_STEP previousStep)
    {
        char ruleBuffer[128] = {};
        char tapeBuffer[128] = {};
        if (previousStep == NS_OK)
        {
            grebach.getRule(nrule).getCRule(ruleBuffer, nrulechain);
        }
        getCLenta(tapeBuffer, lenta_position, 15);
        char* stackBuffer = new char[st.size() + 1];
        getCSt(stackBuffer);

        Out::writeConsole("%-5d | %-30s | %-25s | %s\n",
            step_counter, ruleBuffer, tapeBuffer, stackBuffer);
        delete[] stackBuffer;
    }

    bool Mfst::start()
    {
        Out::writeConsole("%-5s | %-30s | %-25s | %s\n",
            "Шаг", "Правило", "Входная лента", "Стек");
        Out::writeConsole("----------------------------------------------------------------------------------------\n");
        printTrace(SURPRISE);

        constexpr int maxSteps = 200000;
        for (int i = 0; i < maxSteps; ++i)
        {
            const RC_STEP result = step();
            printTrace(result);
            if (result == LENTA_END)
            {
                const int totalLines = lenta_size > 1 ? lex.lextable.table[lenta_size - 2].sn + 1 : 0;
                Out::writeConsole("\nСинтаксический анализ выполнен успешно\nВсего строк: %d\n", totalLines);
                return true;
            }
            if (result == NS_NORULE)
            {
                lastError = describeDiagnosis(diagnosis[0]);
                break;
            }
        }

        if (lastError.id == 0)
        {
            lastError = Error::geterrorf(1, -1, -1, "Достигнут предел шагов разбора: %d", maxSteps);
        }
        const Error::ERROR summary = Error::geterror(lastError.id);
        Out::writeConsole("\n%d: %s\n", summary.id, summary.message);
        return false;
    }

    char* Mfst::getCSt(char* buffer)
    {
        if (buffer == nullptr)
        {
            return nullptr;
        }

        for (MFSTSTACK::Size i = 0; i < st.size(); ++i)
        {
            buffer[i] = GRB::Rule::Chain::alphabet_to_char(st.fromTop(st.size() - 1 - i));
        }
        buffer[st.size()] = '\0';
        return buffer;
    }

    char* Mfst::getCLenta(char* buffer, short position, short count)
    {
        if (buffer == nullptr)
        {
            return nullptr;
        }

        short outputPosition = 0;
        if (position < 0)
        {
            position = 0;
        }
        for (short i = position; i < lenta_size && i < position + count; ++i)
        {
            buffer[outputPosition++] = GRB::Rule::Chain::alphabet_to_char(lenta[i]);
        }
        buffer[outputPosition] = '\0';
        return buffer;
    }

    char* Mfst::getDiagnosis(short index, char* buffer, MFSTSTACK::Size capacity)
    {
        if (buffer == nullptr || capacity == 0)
        {
            return nullptr;
        }

        if (index < 0 || index >= diagnosis_count)
        {
            buffer[0] = '\0';
            return buffer;
        }

        const Error::ERROR error = describeDiagnosis(diagnosis[index]);
        Error::format(error, buffer, capacity);
        return buffer;
    }

    Error::ERROR Mfst::describeDiagnosis(const MfstDiagnosis& failure)
    {
        int errorId = 600;
        if (failure.nrule >= 0)
        {
            const int ruleError = grebach.getRule(failure.nrule).iderror;
            if (ruleError >= 600 && ruleError <= 699)
            {
                errorId = ruleError;
            }
        }

        if (failure.lenta_position >= 0 && failure.lenta_position < lenta_size - 1)
        {
            const LT::Entry& token = lex.lextable.table[failure.lenta_position];
            return Error::getsyntaxerror(errorId, token.sn, token.column,
                token.lexema[0], token.spelling, failure.expected);
        }

        int line = lex.lextable.endLine;
        if (line < 0 && lenta_size > 1)
        {
            line = lex.lextable.table[lenta_size - 2].sn;
        }
        return Error::getsyntaxerror(errorId, line, lex.lextable.endColumn,
            '\0', "", failure.expected);
    }

    bool Mfst::savediagnosis(RC_STEP stepCode)
    {
        MfstDiagnosis current(lenta_position, stepCode, nrule, nrulechain);
        if ((stepCode == TS_NOK || stepCode == LENTA_END) &&
            !st.empty() && GRB::Rule::Chain::isT(st.top()))
        {
            current.nrule = st.topRule();
            current.addExpected(st.top());
        }
        else if (stepCode == NS_NORULECHAIN && nrule >= 0)
        {
            const GRB::Rule rule = grebach.getRule(nrule);
            for (int i = nrulechain + 1; i < rule.size; ++i)
            {
                const GRB::Rule::Chain& chain = rule.chains[i];
                if (chain.size > 0)
                {
                    current.addExpected(chain.nt[0]);
                }
            }
        }

        for (short i = 0; i < diagnosis_count; ++i)
        {
            MfstDiagnosis& saved = diagnosis[i];
            if (saved.lenta_position != current.lenta_position)
            {
                continue;
            }

            // Backtracking can reject several continuations at the same source token.
            for (const char* token = current.expected; *token != '\0'; ++token)
            {
                saved.addExpected(GRB::Rule::Chain::T(*token));
            }
            if (current.nrule >= 0 &&
                (saved.nrule < 0 || (stepCode == TS_NOK && saved.rc_step != TS_NOK)))
            {
                saved.nrule = current.nrule;
                saved.nrule_chain = current.nrule_chain;
                saved.rc_step = stepCode;
            }
            return true;
        }

        if (diagnosis_count < MFST_DIAGN_NUMBER)
        {
            diagnosis[diagnosis_count++] = current;
        }
        else
        {
            if (current.lenta_position < diagnosis[diagnosis_count - 1].lenta_position)
            {
                return true;
            }
            diagnosis[diagnosis_count - 1] = current;
        }

        for (short i = static_cast<short>(diagnosis_count - 1); i > 0; --i)
        {
            if (diagnosis[i].lenta_position > diagnosis[i - 1].lenta_position)
            {
                MfstDiagnosis previous = diagnosis[i - 1];
                diagnosis[i - 1] = diagnosis[i];
                diagnosis[i] = previous;
            }
        }
        return true;
    }

    Error::ERROR Mfst::getLastError() const
    {
        return lastError;
    }

}
