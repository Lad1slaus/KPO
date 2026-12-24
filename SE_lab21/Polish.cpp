#include "Polish.h"

#include <algorithm>
#include <sstream>

#include "Error.h"

namespace Polish {
    namespace {
        std::string itemText(const char code, int idxTI, IT::IdTable& idtable) {
            std::ostringstream text;
            switch (code) {
            case LEX_ID:
                if (idxTI >= 0 && idxTI < idtable.size) {
                    text << idtable.table[idxTI].id;
                }
                else {
                    text << "<идент>";
                }
                break;
            case LEX_LITERAL:
                if (idxTI >= 0 && idxTI < idtable.size) {
                    const IT::Entry& entry = idtable.table[idxTI];
                    if (entry.iddatatype == IT::CHAR) {
                        text << entry.id;
                    }
                    else {
                        text << entry.value.vint;
                    }
                }
                break;
            case LEX_PLUSPLUS: text << "++"; break;
            case LEX_MINUSMINUS: text << "--"; break;
            case LEX_TILDE: text << "~"; break;
            case LEX_QUESTION: text << "?:"; break;
            case LEX_POLIZ_PLACEHOLDER: text << "#"; break;
            default: text << code; break;
            }
            return text.str();
        }
    }

    Converter::Converter(LT::LexTable& lextableRef, IT::IdTable& idtableRef, std::string_view sourceText)
        : lextable(lextableRef), idtable(idtableRef), source(sourceText), position(0)
    {
    }

    char Converter::current() const {
        if (position < 0 || position >= lextable.size) {
            return '\0';
        }
        return lextable.table[position].lexema[0];
    }

    void Converter::expect(char code) const {
        if (current() != code) {
            throw Error::geterrorin(604, position < lextable.size ? lextable.table[position].sn : -1, -1);
        }
    }

    void Converter::emit(char code, int idxTI) {
        const bool available = position < lextable.size;
        output.push_back({ code, idxTI, available ? lextable.table[position].sn : -1,
            available ? lextable.table[position].col : -1 });
    }

    void Converter::parseArguments() {
        parseConditional();
        while (current() == LEX_COMMA) {
            ++position;
            parseConditional();
        }
    }

    void Converter::parsePrimary() {
        const char code = current();
        if (code == LEX_LEFTHESIS) {
            ++position;
            parseConditional();
            expect(LEX_RIGHTHESIS);
            ++position;
            return;
        }
        if (code == LEX_ID) {
            const int identifierIndex = lextable.table[position].idxTI;
            ++position;
            if (current() == LEX_LEFTHESIS) {
                ++position;
                if (current() != LEX_RIGHTHESIS) {
                    parseArguments();
                }
                expect(LEX_RIGHTHESIS);
                ++position;
                const LT::Entry& closing = lextable.table[position - 1];
                output.push_back(Item{ LEX_ID, identifierIndex, closing.sn, closing.col });
                return;
            }
            emit(LEX_ID, identifierIndex);
            return;
        }
        if (code == LEX_LITERAL) {
            emit(LEX_LITERAL, lextable.table[position].idxTI);
            ++position;
            return;
        }
        throw Error::geterrorin(604, position < lextable.size ? lextable.table[position].sn : -1, -1);
    }

    void Converter::parseUnary() {
        const char code = current();
        if (code == LEX_PLUSPLUS || code == LEX_MINUSMINUS) {
            const char operation = code;
            ++position;
            expect(LEX_ID);
            emit(LEX_ID, lextable.table[position].idxTI);
            ++position;
            emit(operation, LT_TI_NULLIDX);
            return;
        }
        if (code == LEX_TILDE) {
            ++position;
            parseUnary();
            emit(LEX_TILDE, LT_TI_NULLIDX);
            return;
        }
        parsePrimary();
    }

    void Converter::parseConditional() {
        parseUnary();
        if (current() == LEX_QUESTION) {
            const LT::Entry question = lextable.table[position];
            ++position;
            parseConditional();
            expect(LEX_COLON);
            ++position;
            parseConditional();
            output.push_back(Item{ LEX_QUESTION, LT_TI_NULLIDX, question.sn, question.col });
        }
    }

    int Converter::convert(int start) {
        const std::map<int, int>::const_iterator known = lengths.find(start);
        if (known != lengths.end()) {
            return known->second;
        }

        position = start;
        output.clear();
        parseConditional();

        const int consumed = position - start;
        const int length = static_cast<int>(output.size());
        if (length <= 0 || length > consumed) {
            throw Error::geterror(1);
        }

        if (!source.empty()) {
            const size_t first = static_cast<size_t>(lextable.table[start].sourceOffset);
            const size_t last = position < lextable.size
                ? static_cast<size_t>(lextable.table[position].sourceOffset) : source.size();
            std::string expression(source.substr(first, last - first));
            std::replace(expression.begin(), expression.end(), '\n', ' ');
            while (!expression.empty() && expression.back() == ' ') {
                expression.pop_back();
            }
            originalExpressions.emplace(start, expression);
        }

        for (int i = 0; i < length; ++i) {
            LT::Entry& entry = lextable.table[start + i];
            entry.lexema[0] = output[static_cast<size_t>(i)].code;
            entry.idxTI = output[static_cast<size_t>(i)].idxTI;
            entry.sn = output[static_cast<size_t>(i)].sn;
            entry.col = output[static_cast<size_t>(i)].col;
        }
        for (int i = length; i < consumed; ++i) {
            LT::Entry& entry = lextable.table[start + i];
            entry.lexema[0] = LEX_POLIZ_PLACEHOLDER;
            entry.idxTI = LT_TI_NULLIDX;
        }

        lengths[start] = length;
        conversionOrder.push_back(start);
        return length;
    }

    bool Converter::converted(int start) const {
        return lengths.find(start) != lengths.end();
    }

    int Converter::length(int start) const {
        const std::map<int, int>::const_iterator known = lengths.find(start);
        return known == lengths.end() ? -1 : known->second;
    }

    std::string Converter::text(int start) const {
        const std::map<int, int>::const_iterator known = lengths.find(start);
        if (known == lengths.end()) {
            return std::string();
        }

        std::ostringstream text;
        for (int i = 0; i < known->second; ++i) {
            if (i > 0) {
                text << ' ';
            }
            const LT::Entry& entry = lextable.table[start + i];
            text << itemText(entry.lexema[0], entry.idxTI, idtable);
        }
        return text.str();
    }

    std::string Converter::originalText(int start) const {
        const auto found = originalExpressions.find(start);
        return found == originalExpressions.end() ? std::string() : found->second;
    }

    const std::vector<int>& Converter::order() const {
        return conversionOrder;
    }

    namespace {
        void convertExpressions(const Tree::Node& node, Converter& converter) {
            if (node.symbol == GRB::Rule::Chain::N('E')) {
                converter.convert(node.children.front().position);
                return;
            }
            if (node.symbol == GRB::Rule::Chain::N('A')) {
                const Tree::Node* argument = &node;
                while (argument != nullptr) {
                    converter.convert(argument->children.front().position);
                    const size_t comma = argument->findLabel(LEX_COMMA);
                    argument = comma == argument->children.size() ? nullptr : &argument->children[comma + 1];
                }
                return;
            }
            for (const Tree::Node& child : node.children) {
                convertExpressions(child, converter);
            }
        }

        void convertChild(const Tree::Node& node, char nonterminal, Converter& converter) {
            for (const Tree::Node& child : node.children) {
                if (child.symbol == GRB::Rule::Chain::N(nonterminal)) {
                    convertExpressions(child, converter);
                    return;
                }
            }
        }
    }

    void convertProgram(const Tree::Program& program, const Tree::Node& main, Converter& converter) {
        for (const Tree::Node* definition : program.definitions) {
            if (definition != &main) {
                convertChild(*definition, 'B', converter);
            }
        }
        for (const Tree::Node* declaration : program.globals) {
            convertChild(*declaration, 'E', converter);
        }
        convertChild(main, 'B', converter);
    }

    bool PolishNotation(int start, LT::LexTable& lextable, IT::IdTable& idtable) {
        Converter converter(lextable, idtable);
        converter.convert(start);
        return converter.converted(start);
    }
}
