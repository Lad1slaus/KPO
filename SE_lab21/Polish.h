#pragma once

#include <map>
#include <string>
#include <string_view>
#include <vector>

#include "IT.h"
#include "LT.h"
#include "Tree.h"


namespace Polish {
    class Converter {
    public:
        Converter(LT::LexTable& lextable, IT::IdTable& idtable, std::string_view source = {});

        int convert(int position);

        bool converted(int position) const;
        int length(int position) const;

        std::string text(int position) const;
        std::string originalText(int position) const;

        const std::vector<int>& order() const;

    private:
        LT::LexTable& lextable;
        IT::IdTable& idtable;
        std::string_view source;
        std::map<int, std::string> originalExpressions;
        std::map<int, int> lengths;
        std::vector<int> conversionOrder;

        struct Item {
            char code;
            int idxTI;
            int sn;
            int col;
        };

        int position;
        std::vector<Item> output;

        void emit(char code, int idxTI);
        char current() const;
        void parseConditional();
        void parseUnary();
        void parsePrimary();
        void parseArguments();
        void expect(char code) const;
    };

    void convertProgram(const Tree::Program& program, const Tree::Node& main, Converter& converter);

    bool PolishNotation(int position, LT::LexTable& lextable, IT::IdTable& idtable);
}
