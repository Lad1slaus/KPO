#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "GRB.h"


namespace Tree {
    struct Node {
        GRBALPHABET symbol = 0;
        int position = -1;
        int rule = -1;
        int chain = -1;
        std::vector<Node> children;

        bool isterminal() const {
            return GRB::Rule::Chain::isT(symbol);
        }

        std::size_t findLabel(char code) const;

        bool islabel(char code) const {
            return isterminal() && GRB::Rule::Chain::alphabet_to_char(symbol) == code;
        }
    };

    struct Program {
        std::vector<const Node*> globals;
        std::vector<const Node*> definitions;
    };

    Program collectProgram(const Node& root);

    void dump(const Node& root, std::string& out);

    void dumpEdges(const Node& root, std::string& out);
}
