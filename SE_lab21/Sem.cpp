#include "Sem.h"

#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace Sem {
    namespace {
        struct Symbol {
            std::string name;
            int tiIndex = TI_NULLIDX;
            IT::IDDATATYPE type = IT::NONE;
            IT::IDTYPE kind = IT::V;
            int declarationLE = -1;
            int definitionLE = -1;
            int nparams = 0;
            std::vector<IT::IDDATATYPE> paramTypes;
            bool used = false;
            bool isMain = false;
        };

        class Analyzer {
        public:
            Analyzer(LT::LexTable& lextableRef, IT::IdTable& idtableRef, Result& resultRef)
                : lextable(lextableRef), idtable(idtableRef), result(resultRef)
            {
                scopes.emplace_back();
                scopeNames.emplace_back();
                scopeIds.push_back(++nextScopeId);
            }

            void run(const Tree::Program& program);

        private:
            LT::LexTable& lextable;
            IT::IdTable& idtable;
            Result& result;

            std::vector<std::vector<Symbol>> scopes;
            std::vector<std::map<std::string, int>> scopeNames;
            std::vector<int> scopeIds;
            int nextScopeId = 0;
            std::map<std::string, int> declaredCount;
            const Symbol* activeDefinition = nullptr;

            bool insideFunction = false;
            IT::IDDATATYPE currentReturnType = IT::NONE;
            int mainDefinitions = 0;
            int mainDeclarationLE = -1;
            bool mainIsValid = false;
            int initializing = TI_NULLIDX;


            static bool isNonterminal(const Tree::Node& node) {
                return !node.isterminal();
            }

            static size_t headEnd(const Tree::Node& node) {
                size_t end = node.children.size();
                const size_t question = node.findLabel(LEX_QUESTION);
                if (question < end) {
                    end = question;
                }
                const size_t comma = node.findLabel(LEX_COMMA);
                if (comma < end) {
                    end = comma;
                }
                return end;
            }


            Error::ERROR atLexeme(int id, int leIndex) const {
                if (leIndex >= 0 && leIndex < lextable.size) {
                    const LT::Entry& entry = lextable.table[leIndex];
                    return Error::geterrorin(id, entry.sn, entry.col);
                }
                return Error::geterrorin(id, -1, -1);
            }

            int identifierName(int leIndex, std::string& name) const {
                if (leIndex < 0 || leIndex >= lextable.size) {
                    return TI_NULLIDX;
                }
                const int ti = lextable.table[leIndex].idxTI;
                if (ti < 0 || ti >= idtable.size) {
                    return TI_NULLIDX;
                }
                name.assign(idtable.table[ti].id);
                return ti;
            }

            [[noreturn]] void fail(int id, int leIndex) const {
                throw atLexeme(id, leIndex);
            }

            void warn(int id, int leIndex) {
                result.warnings.push_back(atLexeme(id, leIndex));
            }


            void pushScope() {
                scopes.emplace_back();
                scopeNames.emplace_back();
                scopeIds.push_back(++nextScopeId);
            }

            void popScope() {
                for (const Symbol& symbol : scopes.back()) {
                    if ((symbol.kind == IT::V || symbol.kind == IT::PA) && !symbol.used) {
                        warn(801, symbol.declarationLE);
                    }
                }
                scopes.pop_back();
                scopeNames.pop_back();
                scopeIds.pop_back();
            }

            Symbol* lookup(const std::string& name) {
                for (int depth = static_cast<int>(scopes.size()) - 1; depth >= 0; --depth) {
                    const std::map<std::string, int>& names = scopeNames[static_cast<size_t>(depth)];
                    const std::map<std::string, int>::const_iterator found = names.find(name);
                    if (found != names.end()) {
                        return &scopes[static_cast<size_t>(depth)][static_cast<size_t>(found->second)];
                    }
                }
                return nullptr;
            }

            bool declaredInCurrentScope(const std::string& name) const {
                return scopeNames.back().find(name) != scopeNames.back().end();
            }


            int allocateEntry(const std::string& name) {
                if (declaredCount[name] == 0) {
                    const int existing = IT::IsId(idtable, name.c_str());
                    if (existing != TI_NULLIDX) {
                        return existing;
                    }
                }

                IT::Entry entry = {};
                entry.idxfirstLE = lextable.size;
                strncpy_s(entry.id, name.c_str(), ID_MAXSIZE - 1);
                entry.iddatatype = IT::NONE;
                entry.idtype = IT::V;
                entry.value.vint = 0;
                entry.scope = scopeIds.back();
                entry.idxDefinition = -1;
                entry.idxfirstParam = TI_NULLIDX;
                entry.nparams = 0;
                entry.used = false;
                IT::Add(idtable, entry);
                return idtable.size - 1;
            }

            Symbol& addSymbol(const std::string& name, int tiIndex) {
                Symbol symbol;
                symbol.name = name;
                symbol.tiIndex = tiIndex;
                const int scopeIndex = static_cast<int>(scopes.size()) - 1;

                std::vector<Symbol>& scope = scopes[static_cast<size_t>(scopeIndex)];
                scope.push_back(symbol);
                const int localIndex = static_cast<int>(scope.size()) - 1;
                scopeNames[static_cast<size_t>(scopeIndex)][name] = localIndex;
                declaredCount[name] = declaredCount[name] + 1;
                return scope[static_cast<size_t>(localIndex)];
            }


            void checkReservedName(const std::string& name, int leIndex, bool allowMain) {
                if (name == "gcd" || name == "isqrt") {
                    fail(312, leIndex);
                }
                if (name == "main" && !allowMain) {
                    fail(312, leIndex);
                }
            }


            IT::IDDATATYPE typeOfTerminal(const Tree::Node& node) const {
                return node.islabel(LEX_UINT) ? IT::UINT : IT::CHAR;
            }

            Symbol& declareValue(const Tree::Node& typeNode, const Tree::Node& nameNode, IT::IDTYPE kind) {
                std::string name;
                identifierName(nameNode.position, name);

                checkReservedName(name, nameNode.position, false);
                if (declaredInCurrentScope(name)) {
                    fail(302, nameNode.position);
                }

                const int tiIndex = allocateEntry(name);
                IT::Entry& entry = idtable.table[tiIndex];
                entry.idxfirstLE = nameNode.position;
                entry.iddatatype = typeOfTerminal(typeNode);
                entry.idtype = kind;
                entry.scope = scopeIds.back();
                entry.used = false;
                lextable.table[nameNode.position].idxTI = tiIndex;

                Symbol& symbol = addSymbol(name, tiIndex);
                symbol.type = entry.iddatatype;
                symbol.kind = kind;
                symbol.declarationLE = nameNode.position;
                return symbol;
            }


            IT::IDDATATYPE typeOfExpression(const Tree::Node& node, int position = -1);
            IT::IDDATATYPE typeOfHead(const Tree::Node& node, size_t headEnd, int position);
            std::vector<IT::IDDATATYPE> analyzeArguments(const Tree::Node& arguments, int position);
            void checkCall(const Tree::Node& callNode, size_t headEnd, Symbol& target, int position);
            void validateCallTarget(Symbol& target, int position);

            void checkIncrementOperand(int position) {
                const Symbol& operand = resolveUse(position);
                if ((operand.kind != IT::V && operand.kind != IT::PA) || operand.type != IT::UINT) {
                    fail(308, position);
                }
            }

            Symbol& resolveUse(int leIndex) {
                std::string name;
                if (identifierName(leIndex, name) == TI_NULLIDX) {
                    fail(301, leIndex);
                }

                Symbol* symbol = lookup(name);
                if (symbol == nullptr || symbol->tiIndex == initializing) {
                    fail(301, leIndex);
                }

                symbol->used = true;
                idtable.table[symbol->tiIndex].used = true;
                lextable.table[leIndex].idxTI = symbol->tiIndex;
                return *symbol;
            }


            void analyzeDefinition(const Tree::Node& node);
            void analyzeBlock(const Tree::Node& block);
            void analyzeRemainder(const Tree::Node& remainder);
            void analyzeVariableDeclaration(const Tree::Node& node);
            bool remainderTerminates(const Tree::Node& remainder);
            bool blockTerminates(const Tree::Node& block);
            void collectParameters(const Tree::Node& parameters,
                std::vector<IT::IDDATATYPE>& types, std::vector<std::string>& names);
            void registerStandardLibrary();
            void checkMain();
        };

        void Analyzer::registerStandardLibrary() {
            struct Builtin {
                const char* name;
                int nparams;
                IT::IDDATATYPE parameters[2];
            };

            const Builtin builtins[] =
            {
                { "isqrt", 1, { IT::UINT, IT::NONE } },
                { "gcd",   2, { IT::UINT, IT::UINT } }
            };

            for (const Builtin& builtin : builtins) {
                const int tiIndex = allocateEntry(builtin.name);
                IT::Entry& entry = idtable.table[tiIndex];
                entry.iddatatype = IT::UINT;
                entry.idtype = IT::F;
                entry.scope = 0;
                entry.nparams = builtin.nparams;
                entry.idxDefinition = -1;
                entry.used = true;

                Symbol& symbol = addSymbol(builtin.name, tiIndex);
                symbol.type = IT::UINT;
                symbol.kind = IT::F;
                symbol.definitionLE = -1;
                symbol.nparams = builtin.nparams;
                symbol.used = true;
                for (int i = 0; i < builtin.nparams; ++i) {
                    symbol.paramTypes.push_back(builtin.parameters[i]);
                }
            }
        }

        IT::IDDATATYPE Analyzer::typeOfExpression(const Tree::Node& node, int position) {
            if (node.children.empty()) {
                return IT::NONE;
            }

            if (position < 0) {
                position = node.children.front().position;
            }
            const IT::IDDATATYPE headType = typeOfHead(node, headEnd(node), position);

            const size_t question = node.findLabel(LEX_QUESTION);
            if (question >= node.children.size()) {
                return headType;
            }

            if (headType != IT::UINT) {
                fail(309, node.children[0].position);
            }

            const Tree::Node& first = node.children[question + 1];
            const Tree::Node& second = node.children[question + 3];
            const IT::IDDATATYPE firstType = typeOfExpression(first);
            const IT::IDDATATYPE secondType = typeOfExpression(second);
            if (firstType != secondType) {
                fail(303, second.children.empty() ? position : second.children[0].position);
            }
            return firstType;
        }

        IT::IDDATATYPE Analyzer::typeOfHead(const Tree::Node& node, size_t end, int position) {
            const Tree::Node& first = node.children[0];

            if (first.islabel(LEX_ID)) {
                const bool isCall = end >= 2 && node.children[1].islabel(LEX_LEFTHESIS);
                Symbol& symbol = resolveUse(first.position);

                if (!isCall) {
                    if (symbol.kind == IT::F || symbol.kind == IT::P) {
                        fail(311, first.position);
                    }
                    return symbol.type;
                }

                if (symbol.kind != IT::F) {
                    fail(311, first.position);
                }
                validateCallTarget(symbol, first.position);

                checkCall(node, end, symbol, position);
                return symbol.type;
            }

            if (first.islabel(LEX_LITERAL)) {
                const int ti = lextable.table[first.position].idxTI;
                if (ti < 0 || ti >= idtable.size) {
                    fail(301, first.position);
                }
                idtable.table[ti].used = true;
                return idtable.table[ti].iddatatype;
            }

            if (first.islabel(LEX_LEFTHESIS)) {
                return typeOfExpression(node.children[1]);
            }

            if (first.islabel(LEX_PLUSPLUS) || first.islabel(LEX_MINUSMINUS)) {
                checkIncrementOperand(node.children[1].position);
                return IT::UINT;
            }

            if (first.islabel(LEX_TILDE)) {
                const IT::IDDATATYPE operandType = typeOfExpression(node.children[1]);
                if (operandType != IT::UINT) {
                    fail(308, node.children[1].children.empty() ? position : node.children[1].children[0].position);
                }
                return IT::UINT;
            }

            fail(604, position);
        }

        std::vector<IT::IDDATATYPE> Analyzer::analyzeArguments(const Tree::Node& arguments, int position) {
            std::vector<IT::IDDATATYPE> types;

            const Tree::Node* current = &arguments;
            while (current != nullptr && !current->children.empty()) {
                types.push_back(typeOfExpression(*current, position));
                const size_t comma = current->findLabel(LEX_COMMA);
                if (comma < current->children.size() && comma + 1 < current->children.size()) {
                    current = &current->children[comma + 1];
                }
                else {
                    current = nullptr;
                }
            }

            return types;
        }

        void Analyzer::validateCallTarget(Symbol& target, int position) {
            if (target.definitionLE >= 0 && target.definitionLE > position) {
                fail(313, position);
            }
            if (activeDefinition == &target) {
                fail(314, position);
            }
        }

        void Analyzer::checkCall(const Tree::Node& callNode, size_t end, Symbol& target, int position) {
            std::vector<IT::IDDATATYPE> argumentTypes;
            if (end >= 3 && isNonterminal(callNode.children[2])) {
                argumentTypes = analyzeArguments(callNode.children[2], position);
            }

            if (static_cast<int>(argumentTypes.size()) != target.nparams) {
                fail(304, callNode.children[0].position);
            }

            for (size_t i = 0; i < argumentTypes.size(); ++i) {
                if (argumentTypes[i] != target.paramTypes[i]) {
                    fail(305, callNode.children[0].position);
                }
            }
        }

        void Analyzer::collectParameters(const Tree::Node& parameters,
            std::vector<IT::IDDATATYPE>& types, std::vector<std::string>& names)
        {
            const Tree::Node* current = &parameters;
            while (current != nullptr && !current->children.empty()) {
                const Tree::Node& typeNode = current->children[0];
                const Tree::Node& nameNode = current->children[1];

                Symbol& symbol = declareValue(typeNode, nameNode, IT::PA);
                types.push_back(symbol.type);
                names.push_back(symbol.name);

                const size_t comma = current->findLabel(LEX_COMMA);
                if (comma < current->children.size() && comma + 1 < current->children.size()) {
                    current = &current->children[comma + 1];
                }
                else {
                    current = nullptr;
                }
            }
        }

        void Analyzer::analyzeDefinition(const Tree::Node& node) {
            const bool isFunction = node.children[0].islabel(LEX_FUNCTION);
            std::string name;
            identifierName(node.children[1].position, name);

            size_t index = 2;
            ++index;
            const Tree::Node* parameters = nullptr;
            if (index < node.children.size() && isNonterminal(node.children[index])) {
                parameters = &node.children[index];
                ++index;
            }
            ++index;
            if (isFunction) {
                ++index;
                ++index;
            }
            const Tree::Node& body = node.children[index];

            Symbol* symbol = lookup(name);
            if (symbol == nullptr) {
                fail(301, node.children[1].position);
            }

            pushScope();
            std::vector<IT::IDDATATYPE> parameterTypes;
            std::vector<std::string> parameterNames;
            if (parameters != nullptr) {
                collectParameters(*parameters, parameterTypes, parameterNames);
            }

            symbol->paramTypes = parameterTypes;
            symbol->nparams = static_cast<int>(parameterTypes.size());

            IT::Entry& entry = idtable.table[symbol->tiIndex];
            entry.nparams = symbol->nparams;

            symbol->used = true;
            idtable.table[symbol->tiIndex].used = true;
            lextable.table[node.children[1].position].idxTI = symbol->tiIndex;

            insideFunction = isFunction;
            currentReturnType = symbol->type;
            activeDefinition = symbol;

            analyzeBlock(body);

            if (isFunction && !blockTerminates(body)) {
                fail(307, node.children[1].position);
            }

            activeDefinition = nullptr;
            insideFunction = false;
            currentReturnType = IT::NONE;

            popScope();
        }

        void Analyzer::analyzeBlock(const Tree::Node& block) {
            pushScope();
            if (!block.children.empty()) {
                analyzeRemainder(block.children.back());
            }
            popScope();
        }

        bool Analyzer::blockTerminates(const Tree::Node& block) {
            if (block.children.empty()) {
                return false;
            }
            return remainderTerminates(block.children.back());
        }

        bool Analyzer::remainderTerminates(const Tree::Node& remainder) {
            const Tree::Node* current = &remainder;
            while (current != nullptr && !current->children.empty()) {
                const Tree::Node& first = current->children[0];
                if (first.islabel(LEX_RIGHTBRACE)) {
                    return false;
                }

                if (first.islabel(LEX_RETURN)) {
                    return true;
                }

                if (first.islabel(LEX_IF)) {
                    const size_t elseIndex = current->findLabel(LEX_ELSE);
                    if (elseIndex < current->children.size()) {
                        const Tree::Node& thenBlock = current->children[elseIndex - 1];
                        const Tree::Node& elseBlock = current->children[elseIndex + 1];
                        if (blockTerminates(thenBlock) && blockTerminates(elseBlock)) {
                            return true;
                        }
                    }
                }

                if (first.islabel(LEX_LEFTBRACE)) {
                    if (remainderTerminates(current->children[1])) {
                        return true;
                    }
                    current = &current->children[2];
                    continue;
                }

                current = &current->children.back();
            }
            return false;
        }

        void Analyzer::analyzeVariableDeclaration(const Tree::Node& node) {
            const Tree::Node& name = node.children[1];
            Symbol& symbol = declareValue(node.children[0], name, IT::V);
            if (node.children.size() > 3 && node.children[2].islabel(LEX_ASSIGN)) {
                initializing = symbol.tiIndex;
                const IT::IDDATATYPE type = typeOfExpression(node.children[3]);
                initializing = TI_NULLIDX;
                if (type != symbol.type) {
                    fail(303, name.position);
                }
            }
        }

        void Analyzer::analyzeRemainder(const Tree::Node& remainder) {
            const Tree::Node* current = &remainder;
            while (current != nullptr && !current->children.empty()) {
                const Tree::Node& node = *current;
                const Tree::Node& first = node.children[0];

                switch (first.symbol) {
                case LEX_RIGHTBRACE:
                    return;
                case LEX_UINT:
                case LEX_CHAR:
                    analyzeVariableDeclaration(node);
                    break;
                case LEX_ID:
                    if (node.children.size() > 1 && node.children[1].islabel(LEX_ASSIGN)) {
                        Symbol& target = resolveUse(first.position);
                        if (target.kind != IT::V && target.kind != IT::PA) {
                            fail(303, first.position);
                        }
                        const IT::IDDATATYPE type = typeOfExpression(node.children[2]);
                        if (type != target.type) {
                            fail(303, first.position);
                        }
                    }
                    else {
                        Symbol& target = resolveUse(first.position);
                        if (target.kind != IT::P) {
                            fail(311, first.position);
                        }
                        validateCallTarget(target, first.position);
                        checkCall(node, node.children.size() - 2, target, first.position);
                    }
                    break;
                case LEX_INPUT:
                {
                    const Tree::Node& operand = node.children[2];
                    if (operand.isterminal() && operand.islabel(LEX_ID)) {
                        Symbol& target = resolveUse(operand.position);
                        if (target.kind != IT::V && target.kind != IT::PA) {
                            fail(303, operand.position);
                        }
                    }
                    break;
                }
                case LEX_OUTPUT:
                    result.outputTypes.emplace(node.children[2].children.front().position,
                        typeOfExpression(node.children[2]));
                    break;
                case LEX_RETURN:
                {
                    if (!insideFunction) {
                        fail(306, first.position);
                    }
                    const IT::IDDATATYPE type = typeOfExpression(node.children[1]);
                    if (type != currentReturnType) {
                        fail(306, first.position);
                    }

                    const Tree::Node& continuation = node.children.back();
                    if (!continuation.children.empty() && !continuation.children[0].islabel(LEX_RIGHTBRACE)) {
                        warn(802, continuation.children[0].position);
                    }
                    break;
                }
                case LEX_PLUSPLUS:
                case LEX_MINUSMINUS:
                    checkIncrementOperand(node.children[1].position);
                    break;
                case LEX_IF:
                {
                    const IT::IDDATATYPE type = typeOfExpression(node.children[2]);
                    if (type != IT::UINT) {
                        fail(309, node.children[2].children.empty()
                            ? first.position
                            : node.children[2].children[0].position);
                    }

                    const size_t elseIndex = node.findLabel(LEX_ELSE);
                    analyzeBlock(node.children[4]);
                    if (elseIndex < node.children.size()) {
                        analyzeBlock(node.children[elseIndex + 1]);
                    }

                    const Tree::Node& continuation = node.children.back();
                    if (elseIndex < node.children.size()) {
                        const Tree::Node& thenBlock = node.children[4];
                        const Tree::Node& elseBlock = node.children[elseIndex + 1];
                        if (blockTerminates(thenBlock) && blockTerminates(elseBlock) &&
                            !continuation.children.empty() && !continuation.children[0].islabel(LEX_RIGHTBRACE))
                        {
                            warn(802, continuation.children[0].position);
                        }
                    }
                    break;
                }
                case LEX_LEFTBRACE:
                    pushScope();
                    analyzeRemainder(node.children[1]);
                    popScope();
                    break;
                default:
                    fail(601, first.position);
                }
                current = &node.children.back();
            }
        }

        void Analyzer::checkMain() {
            if (mainDefinitions != 1 || !mainIsValid) {
                fail(310, mainDeclarationLE >= 0 ? mainDeclarationLE : 0);
            }
        }

        void Analyzer::run(const Tree::Program& program) {
            registerStandardLibrary();

            for (const Tree::Node* definition : program.definitions) {
                std::string name;
                identifierName(definition->children[1].position, name);

                if (declaredInCurrentScope(name)) {
                    fail(302, definition->children[1].position);
                }

                const bool isFunction = definition->children[0].islabel(LEX_FUNCTION);
                const bool isMainCandidate = name == "main";

                if (isMainCandidate) {
                    ++mainDefinitions;
                    result.main = definition;
                    mainDeclarationLE = definition->children[1].position;
                    mainIsValid = !isFunction;
                }
                if (name == "gcd" || name == "isqrt") {
                    fail(312, definition->children[1].position);
                }

                size_t index = 2;
                ++index;
                const Tree::Node* parameters = nullptr;
                if (index < definition->children.size() && isNonterminal(definition->children[index])) {
                    parameters = &definition->children[index];
                    ++index;
                }
                ++index;
                IT::IDDATATYPE returnType = IT::NONE;
                if (isFunction) {
                    returnType = typeOfTerminal(definition->children[index + 1]);
                }
                if (isMainCandidate && parameters != nullptr) {
                    mainIsValid = false;
                }

                const int tiIndex = allocateEntry(name);
                IT::Entry& entry = idtable.table[tiIndex];
                entry.idxfirstLE = definition->children[1].position;
                entry.iddatatype = returnType;
                entry.idtype = isFunction ? IT::F : IT::P;
                entry.scope = 0;
                entry.idxDefinition = definition->children[0].position;
                entry.nparams = 0;
                entry.used = false;
                lextable.table[definition->children[1].position].idxTI = tiIndex;

                Symbol& symbol = addSymbol(name, tiIndex);
                symbol.type = returnType;
                symbol.kind = isFunction ? IT::F : IT::P;
                symbol.declarationLE = definition->children[1].position;
                symbol.definitionLE = definition->children[0].position;
                symbol.isMain = isMainCandidate;
            }

            for (const Tree::Node* declaration : program.globals) {
                analyzeVariableDeclaration(*declaration);
            }

            for (const Tree::Node* definition : program.definitions) {
                analyzeDefinition(*definition);
            }

            for (const Symbol& symbol : scopes[0]) {
                if (symbol.kind == IT::V && !symbol.used) {
                    warn(801, symbol.declarationLE);
                }
            }

            checkMain();
        }

    }

    Result analysis(const Tree::Program& program, LT::LexTable& lextable, IT::IdTable& idtable) {
        Result result;
        Analyzer analyzer(lextable, idtable, result);
        analyzer.run(program);

        for (int i = 0; i < lextable.size; ++i) {
            const char code = lextable.table[i].lexema[0];
            const int ti = lextable.table[i].idxTI;
            if ((code == LEX_ID || code == LEX_LITERAL) && ti != LT_TI_NULLIDX && ti >= 0) {
                result.resolution[i] = ti;
            }
        }
        return result;
    }
}
