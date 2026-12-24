#include "GRB.h"
#include "LT.h"

namespace GRB {
    short Rule::getNextChain(GRBALPHABET terminal, short index) const {
        while (index < static_cast<short>(chains.size()) && chains[index].front() != terminal) {
            ++index;
        }
        return index < static_cast<short>(chains.size()) ? index : -1;
    }

    std::string Rule::getCRule(short index) const {
        std::string text(1, Chain::alphabet_to_char(nn));
        text += "->";
        for (GRBALPHABET symbol : chains[index]) {
            text += Chain::alphabet_to_char(symbol);
        }
        return text;
    }

    short Greibach::getRule(GRBALPHABET left) const {
        short index = 0;
        while (index < static_cast<short>(rules.size()) && rules[index].nn != left) {
            ++index;
        }
        return index < static_cast<short>(rules.size()) ? index : -1;
    }

    Greibach getGreibach() {
        using Chain = Rule::Chain;

        const GRBALPHABET nS = Chain::N('S');
        const GRBALPHABET nK = Chain::N('K');
        const GRBALPHABET nB = Chain::N('B');
        const GRBALPHABET nR = Chain::N('R');
        const GRBALPHABET nP = Chain::N('P');
        const GRBALPHABET nV = Chain::N('V');
        const GRBALPHABET nE = Chain::N('E');
        const GRBALPHABET nA = Chain::N('A');

        const GRBALPHABET tFunction = Chain::T(LEX_FUNCTION);
        const GRBALPHABET tProcedure = Chain::T(LEX_PROCEDURE);
        const GRBALPHABET tReturn = Chain::T(LEX_RETURN);
        const GRBALPHABET tIf = Chain::T(LEX_IF);
        const GRBALPHABET tElse = Chain::T(LEX_ELSE);
        const GRBALPHABET tInput = Chain::T(LEX_INPUT);
        const GRBALPHABET tOutput = Chain::T(LEX_OUTPUT);
        const GRBALPHABET tId = Chain::T(LEX_ID);
        const GRBALPHABET tLiteral = Chain::T(LEX_LITERAL);
        const GRBALPHABET tIncrement = Chain::T(LEX_PLUSPLUS);
        const GRBALPHABET tDecrement = Chain::T(LEX_MINUSMINUS);
        const GRBALPHABET tTilde = Chain::T(LEX_TILDE);
        const GRBALPHABET tQuestion = Chain::T(LEX_QUESTION);
        const GRBALPHABET tAssign = Chain::T(LEX_ASSIGN);
        const GRBALPHABET tOpen = Chain::T(LEX_LEFTHESIS);
        const GRBALPHABET tClose = Chain::T(LEX_RIGHTHESIS);
        const GRBALPHABET tBlockOpen = Chain::T(LEX_LEFTBRACE);
        const GRBALPHABET tBlockClose = Chain::T(LEX_RIGHTBRACE);
        const GRBALPHABET tComma = Chain::T(LEX_COMMA);
        const GRBALPHABET tSemicolon = Chain::T(LEX_SEMICOLON);
        const GRBALPHABET tColon = Chain::T(LEX_COLON);

        const std::vector<GRBALPHABET> types = { Chain::T(LEX_UINT), Chain::T(LEX_CHAR) };

        const std::vector<Chain> heads{
            { tId, tOpen, nA, tClose },
            { tId, tOpen, tClose },
            { tId },
            { tLiteral },
            { tOpen, nE, tClose },
            { tIncrement, tId },
            { tDecrement, tId },
            { tTilde, nV },
        };

        const auto extend = [](Chain chain, const std::vector<GRBALPHABET>& tail) {
            chain.insert(chain.end(), tail.begin(), tail.end());
            return chain;
        };

        const std::vector<GRBALPHABET> conditionalTail = { tQuestion, nE, tColon, nE };
        const std::vector<GRBALPHABET> listTail = { tComma, nA };

        std::vector<Chain> eChains;
        for (const Chain& head : heads) {
            eChains.push_back(head);
            eChains.push_back(extend(head, conditionalTail));
        }

        std::vector<Chain> aChains;
        for (const Chain& head : heads) {
            const Chain withSuffix = extend(head, conditionalTail);
            aChains.push_back(head);
            aChains.push_back(extend(head, listTail));
            aChains.push_back(withSuffix);
            aChains.push_back(extend(withSuffix, listTail));
        }

        const std::vector<Chain> bChains = {
            { tBlockOpen, nR }
        };

        std::vector<Chain> rChains;
        for (GRBALPHABET type : types) {
            rChains.push_back({ type, tId, tSemicolon, nR });
            rChains.push_back({ type, tId, tAssign, nE, tSemicolon, nR });
        }
        rChains.push_back({ tBlockClose });
        rChains.push_back({ tId, tAssign, nE, tSemicolon, nR });
        rChains.push_back({ tId, tOpen, nA, tClose, tSemicolon, nR });
        rChains.push_back({ tId, tOpen, tClose, tSemicolon, nR });
        rChains.push_back({ tInput, tOpen, tId, tClose, tSemicolon, nR });
        rChains.push_back({ tOutput, tOpen, nE, tClose, tSemicolon, nR });
        rChains.push_back({ tReturn, nE, tSemicolon, nR });
        rChains.push_back({ tIncrement, tId, tSemicolon, nR });
        rChains.push_back({ tDecrement, tId, tSemicolon, nR });
        rChains.push_back({ tIf, tOpen, nE, tClose, nB, nR });
        rChains.push_back({ tIf, tOpen, nE, tClose, nB, tElse, nB, nR });
        rChains.push_back({ tBlockOpen, nR, nR });

        std::vector<Chain> pChains;
        for (GRBALPHABET type : types) {
            pChains.push_back({ type, tId });
            pChains.push_back({ type, tId, tComma, nP });
        }

        const auto functionWithParameters = [&](GRBALPHABET type) {
            return Chain{ tFunction, tId, tOpen, nP, tClose, tColon, type, nB };
        };
        const auto functionWithoutParameters = [&](GRBALPHABET type) {
            return Chain{ tFunction, tId, tOpen, tClose, tColon, type, nB };
        };
        const Chain procedureWithParameters{ tProcedure, tId, tOpen, nP, tClose, nB };
        const Chain procedureWithoutParameters{ tProcedure, tId, tOpen, tClose, nB };

        std::vector<Chain> kChains;
        for (GRBALPHABET type : types) {
            const Chain withParameters = functionWithParameters(type);
            const Chain withoutParameters = functionWithoutParameters(type);
            kChains.push_back(withParameters);
            kChains.push_back(extend(withParameters, { nK }));
            kChains.push_back(withoutParameters);
            kChains.push_back(extend(withoutParameters, { nK }));
        }
        kChains.push_back(procedureWithParameters);
        kChains.push_back(extend(procedureWithParameters, { nK }));
        kChains.push_back(procedureWithoutParameters);
        kChains.push_back(extend(procedureWithoutParameters, { nK }));

        std::vector<Chain> sChains;
        for (GRBALPHABET type : types) {
            sChains.push_back({ type, tId, tSemicolon, nS });
            sChains.push_back({ type, tId, tAssign, nE, tSemicolon, nS });
        }
        sChains.insert(sChains.end(), kChains.begin(), kChains.end());

        return { nS, Chain::T('$'), {
            { nS, 600, sChains },
            { nK, 605, kChains },
            { nB, 603, bChains },
            { nR, 601, rChains },
            { nP, 605, pChains },
            { nV, 604, heads },
            { nE, 604, eChains },
            { nA, 604, aChains }
        } };
    }
}
