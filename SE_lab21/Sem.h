#pragma once

#include <map>
#include <vector>

#include "Error.h"
#include "IT.h"
#include "LT.h"
#include "Tree.h"


namespace Sem {
    struct Result {
        std::vector<Error::ERROR> warnings;
        const Tree::Node* main = nullptr;

        std::map<int, int> resolution;
        std::map<int, IT::IDDATATYPE> outputTypes;
    };

    Result analysis(const Tree::Program& program, LT::LexTable& lextable, IT::IdTable& idtable);
}
