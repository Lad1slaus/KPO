#include "MFST.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>

namespace MFST
{
    Mfst::Mfst(LEX::LEX lexicalResult, const GRB::Greibach& grammar)
        : grebach(grammar), lextable(lexicalResult.lextable)
    {
        if (lextable.size < 0 || lextable.size > LT_MAXSIZE)
        {
            throw Error::geterror(125);
        }
        if ((lextable.size > 0 && lextable.table == nullptr) ||
            (lexicalResult.idtable.size > 0 && lexicalResult.idtable.table == nullptr))
        {
            throw Error::geterror(0);
        }

        lenta.reserve(static_cast<size_t>(lextable.size) + 1);
        for (int i = 0; i < lextable.size; ++i)
        {
            lenta.push_back(GRB::Rule::Chain::T(lextable.table[i].lexema[0]));
        }
        lenta.push_back(grebach.stbottomT);
        push(grebach.stbottomT);
        push(grebach.startN);
    }

    void Mfst::push(GRBALPHABET symbol)
    {
        stack.push_back({ symbol, top });
        top = stack.size() - 1;
    }

    void Mfst::savestate(short alternative)
    {
        storestate.push_back({ lenta_position, top, stack.size(), productions.size(), alternative });
        std::cout << "         SAVESTATE: " << storestate.size() << '\n';
    }

    bool Mfst::reststate()
    {
        if (storestate.empty())
        {
            return false;
        }
        const MfstState state = storestate.back();
        storestate.pop_back();
        lenta_position = state.position;
        top = state.top;
        stack.resize(state.stackSize);
        productions.resize(state.productionCount);
        nextChain = state.nextChain;
        std::cout << "         RESTSTATE\n";
        return true;
    }

    Mfst::RC_STEP Mfst::step()
    {
        const GRBALPHABET symbol = stack[top].symbol;
        const GRBALPHABET terminal = lenta[lenta_position];
        traced = {};
        if (GRB::Rule::Chain::isT(symbol))
        {
            if (symbol != terminal)
            {
                return TS_NOK;
            }
            top = stack[top].previous;
            ++lenta_position;
            return TS_OK;
        }

        active = { grebach.getRule(symbol), -1 };
        if (active.rule < 0)
        {
            return NS_NORULE;
        }
        const GRB::Rule& rule = grebach.rules[active.rule];
        active.chain = rule.getNextChain(terminal, nextChain);
        nextChain = 0;
        if (active.chain < 0)
        {
            return NS_NORULECHAIN;
        }

        const short alternative = rule.getNextChain(terminal, static_cast<short>(active.chain + 1));
        if (alternative >= 0)
        {
            savestate(alternative);
        }
        top = stack[top].previous;
        const auto& chain = rule.chains[active.chain];
        for (auto it = chain.rbegin(); it != chain.rend(); ++it)
        {
            push(*it);
        }
        productions.push_back(active);
        traced = active;
        return NS_OK;
    }

    bool Mfst::start()
    {
        std::cout << std::left << std::setw(5) << "Шаг" << "| "
            << std::setw(34) << "Действующее правило" << "| "
            << std::setw(26) << "Входная лента" << "| Стек\n"
            << "-----+-----------------------------------+---------------------------+------------------------\n";

        constexpr int maxSteps = 4000000;
        for (int number = 0; number < maxSteps; ++number)
        {
            printTrace(number);
            if (stack[top].symbol == grebach.stbottomT && lenta_position == lextable.size)
            {
                size_t productionIndex = 0;
                int tokenIndex = 0;
                tree = buildNode(grebach.startN, productionIndex, tokenIndex);
                std::cout << "\nВходная цепочка разобрана без ошибок\n";
                return true;
            }

            const RC_STEP result = step();
            if (result == NS_OK || result == TS_OK)
            {
                continue;
            }
            savediagnosis(result);
            std::cout << "         " << stepName(result) << '\n';
            if (!reststate())
            {
                return fail();
            }
        }

        std::cout << "\nПревышен лимит шагов разбора\n";
        throw Error::geterror(119);
    }

    void Mfst::printTrace(int number) const
    {
        std::string tape;
        std::string stackText;
        for (size_t i = static_cast<size_t>(lenta_position); i < lenta.size() && tape.size() < 22; ++i)
        {
            tape += GRB::Rule::Chain::alphabet_to_char(lenta[i]);
        }
        size_t node = top;
        for (; node != 0 && stackText.size() < 24; node = stack[node].previous)
        {
            stackText += GRB::Rule::Chain::alphabet_to_char(stack[node].symbol);
        }
        if (node != 0)
        {
            stackText += "...";
        }

        std::string rule;
        if (traced.rule >= 0)
        {
            rule = grebach.rules[traced.rule].getCRule(traced.chain);
        }
        std::cout << std::left << std::setw(5) << number << "| "
            << std::setw(34) << rule << "| " << std::setw(26) << tape << "| " << stackText << '\n';
    }

    Tree::Node Mfst::buildNode(GRBALPHABET symbol, size_t& productionIndex, int& tokenIndex) const
    {
        Tree::Node node;
        node.symbol = symbol;
        if (GRB::Rule::Chain::isT(symbol))
        {
            node.position = tokenIndex++;
            return node;
        }

        const Production production = productions[productionIndex++];
        node.rule = production.rule;
        node.chain = production.chain;
        const auto& chain = grebach.rules[node.rule].chains[node.chain];
        node.children.reserve(chain.size());
        for (GRBALPHABET child : chain)
        {
            node.children.push_back(buildNode(child, productionIndex, tokenIndex));
        }
        return node;
    }

    const char* Mfst::stepName(RC_STEP result)
    {
        switch (result)
        {
        case NS_NORULE: return "NS_NORULE";
        case NS_NORULECHAIN: return "NS_NORULECHAIN";
        case TS_NOK: return "TS_NOK";
        case NS_OK: return "NS_OK";
        case TS_OK: return "TS_OK";
        }
        return "";
    }

    static bool isBracket(GRBALPHABET symbol)
    {
        return symbol == LEX_LEFTBRACE || symbol == LEX_RIGHTBRACE ||
            symbol == LEX_LEFTHESIS || symbol == LEX_RIGHTHESIS;
    }

    int Mfst::diagnosisWeight(const MfstDiagnosis& candidate)
    {
        if (candidate.expected == LEX_SEMICOLON)
        {
            return 4;
        }
        if (candidate.expected == 0)
        {
            return 2;
        }
        return isBracket(candidate.expected) ? 1 : 3;
    }

    void Mfst::savediagnosis(RC_STEP result)
    {
        const GRBALPHABET expected = result == TS_NOK ? stack[top].symbol : 0;
        const MfstDiagnosis current{ lenta_position, result, active, expected };
        auto index = diagnosis.begin();
        while (index != diagnosis.end() && index->position >= current.position)
        {
            if (index->position == current.position && index->step == current.step &&
                index->production.rule == current.production.rule &&
                index->production.chain == current.production.chain && index->expected == current.expected)
            {
                return;
            }
            if (index->position == current.position && diagnosisWeight(*index) < diagnosisWeight(current))
            {
                break;
            }
            ++index;
        }
        if (index != diagnosis.end())
        {
            std::move_backward(index, diagnosis.end() - 1, diagnosis.end());
            *index = current;
        }
    }

    bool Mfst::fail()
    {
        const MfstDiagnosis& best = diagnosis.front();
        int errorId = 600;
        if (best.expected == LEX_SEMICOLON)
        {
            errorId = 602;
        }
        else if (isBracket(best.expected))
        {
            errorId = 603;
        }
        else if (best.production.rule >= 0)
        {
            const GRB::Rule& rule = grebach.rules[best.production.rule];
            const bool block = rule.nn == GRB::Rule::Chain::N('R') || rule.nn == GRB::Rule::Chain::N('B');
            errorId = best.position == lextable.size && block ? 603 : rule.iderror;
        }

        int line = -1;
        int column = -1;
        if (lextable.size > 0)
        {
            const LT::Entry& token = lextable.table[(std::min)(best.position, lextable.size - 1)];
            line = token.sn;
            column = token.col;
        }
        lastError = Error::geterrorin(errorId, line, column);
        std::cout << "\nСинтаксический анализ завершился с ошибкой\n";
        for (size_t i = 0; i < diagnosis.size() && diagnosis[i].position >= 0; ++i)
        {
            const MfstDiagnosis& candidate = diagnosis[i];
            std::cout << "  диагностика " << (i + 1) << ": " << stepName(candidate.step);
            if (candidate.expected != 0)
            {
                std::cout << " (ожидался '" << GRB::Rule::Chain::alphabet_to_char(candidate.expected) << "')";
            }
            std::cout << " (позиция " << candidate.position << ")\n";
        }
        return false;
    }

    Error::ERROR Mfst::getLastError() const
    {
        return lastError;
    }

    const Tree::Node& Mfst::getTree() const
    {
        return tree;
    }
}
