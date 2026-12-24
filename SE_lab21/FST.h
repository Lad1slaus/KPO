#pragma once

#include <string_view>
#include <vector>

namespace FST {
    struct RELATION {
        char symbol;
        short nnode;
    };

    using NODE = std::vector<RELATION>;

    bool execute(std::string_view text, const std::vector<NODE>& nodes);
}
