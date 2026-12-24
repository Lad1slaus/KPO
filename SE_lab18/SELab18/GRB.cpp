#include "GRB.h"
#include <climits>

#define GRB_ERROR_SERIES 600

namespace GRB
{
    Rule::Chain::Chain()
        : size(0), nt(nullptr)
    {
    }

    Rule::Chain::Chain(short psize, int first, ...)
        : size(0), nt(nullptr)
    {
        if (psize <= 0)
        {
            throw Error::geterrorf(1, -1, -1, "Цепочка должна содержать как минимум один символ, передано: %d", psize);
        }

        nt = new GRBALPHABET[psize];
        size = psize;
        nt[0] = static_cast<GRBALPHABET>(first);

        va_list args;
        va_start(args, first);
        for (short i = 1; i < psize; ++i)
        {
            nt[i] = static_cast<GRBALPHABET>(va_arg(args, int));
        }
        va_end(args);
    }

    Rule::Chain::Chain(std::initializer_list<GRBALPHABET> symbols)
        : size(0), nt(nullptr)
    {
        if (symbols.size() > static_cast<size_t>(SHRT_MAX))
        {
            throw Error::geterrorf(1, -1, -1, "В цепочке %zu символов, допустимо не более %d", symbols.size(), SHRT_MAX);
        }

        if (symbols.size() == 0)
        {
            return;
        }

        nt = new GRBALPHABET[symbols.size()];
        size = static_cast<short>(symbols.size());

        short index = 0;
        for (std::initializer_list<GRBALPHABET>::const_iterator it = symbols.begin();
            it != symbols.end(); ++it)
        {
            nt[index++] = *it;
        }
    }

    Rule::Chain::Chain(const Chain& other)
        : size(other.size), nt(nullptr)
    {
        if (size > 0)
        {
            nt = new GRBALPHABET[size];
            for (short i = 0; i < size; ++i)
            {
                nt[i] = other.nt[i];
            }
        }
    }

    Rule::Chain::Chain(Chain&& other) noexcept
        : size(other.size), nt(other.nt)
    {
        other.size = 0;
        other.nt = nullptr;
    }

    Rule::Chain& Rule::Chain::operator=(const Chain& other)
    {
        if (this != &other)
        {
            GRBALPHABET* newNt = nullptr;

            if (other.size > 0)
            {
                newNt = new GRBALPHABET[other.size];
                for (short i = 0; i < other.size; ++i)
                {
                    newNt[i] = other.nt[i];
                }
            }

            delete[] nt;
            nt = newNt;
            size = other.size;
        }

        return *this;
    }

    Rule::Chain& Rule::Chain::operator=(Chain&& other) noexcept
    {
        if (this != &other)
        {
            delete[] nt;
            size = other.size;
            nt = other.nt;
            other.size = 0;
            other.nt = nullptr;
        }

        return *this;
    }

    Rule::Chain::~Chain()
    {
        delete[] nt;
        nt = nullptr;
        size = 0;
    }

    char* Rule::Chain::getCChain(char* buffer)
    {
        if (buffer == nullptr)
        {
            return nullptr;
        }

        for (short i = 0; i < size; ++i)
        {
            buffer[i] = alphabet_to_char(nt[i]);
        }

        buffer[size] = '\0';
        return buffer;
    }

    Rule::Rule()
        : nn(0), iderror(0), size(0), chains(nullptr)
    {
    }

    Rule::Rule(GRBALPHABET left, int errorId, std::initializer_list<Chain> right)
        : nn(left), iderror(errorId), size(0), chains(nullptr)
    {
        if (right.size() > static_cast<size_t>(SHRT_MAX))
        {
            throw Error::geterrorf(1, -1, -1, "У правила грамматики %zu вариантов, допустимо не более %d", right.size(), SHRT_MAX);
        }

        if (right.size() == 0)
        {
            return;
        }

        chains = new Chain[right.size()];
        try
        {
            for (std::initializer_list<Chain>::const_iterator it = right.begin();
                it != right.end(); ++it)
            {
                chains[size] = *it;
                ++size;
            }
        }
        catch (...)
        {
            delete[] chains;
            chains = nullptr;
            size = 0;
            throw;
        }
    }

    Rule::Rule(const Rule& other)
        : nn(other.nn), iderror(other.iderror), size(0), chains(nullptr)
    {
        if (other.size <= 0)
        {
            return;
        }

        chains = new Chain[other.size];
        try
        {
            for (short i = 0; i < other.size; ++i)
            {
                chains[i] = other.chains[i];
                ++size;
            }
        }
        catch (...)
        {
            delete[] chains;
            chains = nullptr;
            size = 0;
            throw;
        }
    }

    Rule::Rule(Rule&& other) noexcept
        : nn(other.nn), iderror(other.iderror), size(other.size), chains(other.chains)
    {
        other.nn = 0;
        other.iderror = 0;
        other.size = 0;
        other.chains = nullptr;
    }

    Rule& Rule::operator=(const Rule& other)
    {
        if (this != &other)
        {
            Rule copy(other);
            *this = static_cast<Rule&&>(copy);
        }

        return *this;
    }

    Rule& Rule::operator=(Rule&& other) noexcept
    {
        if (this != &other)
        {
            delete[] chains;

            nn = other.nn;
            iderror = other.iderror;
            size = other.size;
            chains = other.chains;

            other.nn = 0;
            other.iderror = 0;
            other.size = 0;
            other.chains = nullptr;
        }

        return *this;
    }

    Rule::~Rule()
    {
        delete[] chains;
        chains = nullptr;
        size = 0;
    }

    char* Rule::getCRule(char* buffer, short chainIndex)
    {
        if (buffer == nullptr)
        {
            return nullptr;
        }

        buffer[0] = Chain::alphabet_to_char(nn);
        buffer[1] = '-';
        buffer[2] = '>';
        buffer[3] = '\0';

        if (chainIndex >= 0 && chainIndex < size)
        {
            chains[chainIndex].getCChain(buffer + 3);
        }

        return buffer;
    }

    short Rule::getNextChain(GRBALPHABET first, Chain& result, short startIndex)
    {
        if (startIndex < 0)
        {
            startIndex = 0;
        }

        for (short i = startIndex; i < size; ++i)
        {
            if (chains[i].size > 0 && chains[i].nt[0] == first)
            {
                result = chains[i];
                return i;
            }
        }

        return -1;
    }

    Greibach::Greibach()
        : size(0), startN(0), stbottomT(0), rules(nullptr)
    {
    }

    Greibach::Greibach(GRBALPHABET start, GRBALPHABET bottom,
        std::initializer_list<Rule> grammarRules)
        : size(0), startN(start), stbottomT(bottom), rules(nullptr)
    {
        if (grammarRules.size() > static_cast<size_t>(SHRT_MAX))
        {
            throw Error::geterrorf(1, -1, -1, "В грамматике %zu правил, допустимо не более %d", grammarRules.size(), SHRT_MAX);
        }

        if (grammarRules.size() == 0)
        {
            return;
        }

        rules = new Rule[grammarRules.size()];
        try
        {
            for (std::initializer_list<Rule>::const_iterator it = grammarRules.begin();
                it != grammarRules.end(); ++it)
            {
                rules[size] = *it;
                ++size;
            }
        }
        catch (...)
        {
            delete[] rules;
            rules = nullptr;
            size = 0;
            throw;
        }
    }

    Greibach::Greibach(const Greibach& other)
        : size(0), startN(other.startN), stbottomT(other.stbottomT), rules(nullptr)
    {
        if (other.size <= 0)
        {
            return;
        }

        rules = new Rule[other.size];
        try
        {
            for (short i = 0; i < other.size; ++i)
            {
                rules[i] = other.rules[i];
                ++size;
            }
        }
        catch (...)
        {
            delete[] rules;
            rules = nullptr;
            size = 0;
            throw;
        }
    }

    Greibach::Greibach(Greibach&& other) noexcept
        : size(other.size), startN(other.startN), stbottomT(other.stbottomT), rules(other.rules)
    {
        other.size = 0;
        other.startN = 0;
        other.stbottomT = 0;
        other.rules = nullptr;
    }

    Greibach& Greibach::operator=(const Greibach& other)
    {
        if (this != &other)
        {
            Greibach copy(other);
            *this = static_cast<Greibach&&>(copy);
        }

        return *this;
    }

    Greibach& Greibach::operator=(Greibach&& other) noexcept
    {
        if (this != &other)
        {
            delete[] rules;

            size = other.size;
            startN = other.startN;
            stbottomT = other.stbottomT;
            rules = other.rules;

            other.size = 0;
            other.startN = 0;
            other.stbottomT = 0;
            other.rules = nullptr;
        }

        return *this;
    }

    Greibach::~Greibach()
    {
        delete[] rules;
        rules = nullptr;
        size = 0;
    }

    short Greibach::getRule(GRBALPHABET left, Rule& result)
    {
        for (short i = 0; i < size; ++i)
        {
            if (rules[i].nn == left)
            {
                result = rules[i];
                return i;
            }
        }

        return -1;
    }

    Rule Greibach::getRule(short index)
    {
        if (index < 0 || index >= size)
        {
            return Rule();
        }

        return rules[index];
    }

    Greibach getGreibach()
    {
        using Chain = Rule::Chain;
        using RuleType = Rule;

        return Greibach(Chain::N('S'), Chain::T('$'), {
            RuleType(Chain::N('S'), GRB_ERROR_SERIES + 0, {
                Chain({Chain::T('t'), Chain::T('f'), Chain::T('i'), Chain::T('('), Chain::N('F'),
                    Chain::T(')'), Chain::T('{'), Chain::N('N'), Chain::T(';'), Chain::N('S')}),
                Chain({Chain::T('t'), Chain::T('f'), Chain::T('i'), Chain::T('('), Chain::T(')'),
                    Chain::T('{'), Chain::N('N'), Chain::T(';'), Chain::N('S')}),
                Chain({Chain::T('m'), Chain::T('{'), Chain::N('N'), Chain::T(';'), Chain::N('S')}),
                Chain({Chain::T('m'), Chain::T('{'), Chain::N('N'), Chain::N('S')}),
                Chain({Chain::T('$')})
            }),
            RuleType(Chain::N('N'), GRB_ERROR_SERIES + 1, {
                Chain({Chain::T('d'), Chain::T('t'), Chain::T('i'), Chain::T(';'), Chain::N('N')}),
                Chain({Chain::T('d'), Chain::T('t'), Chain::T('f'), Chain::T('i'), Chain::T('('),
                    Chain::N('F'), Chain::T(')'), Chain::T(';'), Chain::N('N')}),
                Chain({Chain::T('i'), Chain::T('='), Chain::N('E'), Chain::T(';'), Chain::N('N')}),
                Chain({Chain::T('p'), Chain::N('E'), Chain::T(';'), Chain::N('N')}),
                Chain({Chain::T('r'), Chain::N('E'), Chain::T(';'), Chain::N('N')}),
                Chain({Chain::T('}')})
            }),
            RuleType(Chain::N('E'), GRB_ERROR_SERIES + 2, {
                Chain({Chain::T('i')}),
                Chain({Chain::T('l')}),
                Chain({Chain::T('i'), Chain::T('('), Chain::N('W'), Chain::T(')')}),
                Chain({Chain::T('('), Chain::N('E'), Chain::T(')')}),
                Chain({Chain::T('i'), Chain::N('M')}),
                Chain({Chain::T('l'), Chain::N('M')}),
                Chain({Chain::T('i'), Chain::T('('), Chain::N('W'), Chain::T(')'), Chain::N('M')}),
                Chain({Chain::T('('), Chain::N('E'), Chain::T(')'), Chain::N('M')})
            }),
            RuleType(Chain::N('M'), GRB_ERROR_SERIES + 4, {
                // The lexer assigns the same token code to +, -, * and /.
                Chain({Chain::T('v'), Chain::N('E')})
            }),
            RuleType(Chain::N('F'), GRB_ERROR_SERIES + 3, {
                Chain({Chain::T('t'), Chain::T('i')}),
                Chain({Chain::T('t'), Chain::T('i'), Chain::T(','), Chain::N('F')})
            }),
            RuleType(Chain::N('W'), GRB_ERROR_SERIES + 5, {
                Chain({Chain::T('i')}),
                Chain({Chain::T('l')}),
                Chain({Chain::T('i'), Chain::T(','), Chain::N('W')}),
                Chain({Chain::T('l'), Chain::T(','), Chain::N('W')})
            })
        });
    }
}
