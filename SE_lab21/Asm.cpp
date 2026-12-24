#include "Asm.h"

#include <cstdio>
#include <map>
#include <sstream>
#include <string>
#include <vector>

#include "Error.h"
#include "LT.h"

namespace Asm {
    namespace {
        std::string formatOperand(const char* pattern, int index) {
            char buffer[48];
            sprintf_s(buffer, pattern, index);
            return std::string(buffer);
        }

        const char* RUNTIME = R"(
lvd_fail proc
    push offset lvd_fmt_err
    call printf
    add  esp, 8
    push 1
    call exit
lvd_fail endp

lvd_read_u proc
    push ebx
    xor  ebx, ebx
lvd_read_u_skip:
    call getchar
    cmp  eax, -1
    je   lvd_read_u_fail
    cmp  eax, 32
    je   lvd_read_u_skip
    cmp  eax, 9
    jb   lvd_read_u_digit
    cmp  eax, 13
    jbe  lvd_read_u_skip
lvd_read_u_digit:
    sub  eax, '0'
    cmp  eax, 9
    ja   lvd_read_u_fail
    mov  ecx, eax
    mov  eax, ebx
    mov  edx, 10
    mul  edx
    test edx, edx
    jnz  lvd_read_u_fail
    add  eax, ecx
    jc   lvd_read_u_fail
    mov  ebx, eax
    call getchar
    cmp  eax, -1
    je   lvd_read_u_done
    cmp  eax, 32
    je   lvd_read_u_done
    cmp  eax, 9
    jb   lvd_read_u_digit
    cmp  eax, 13
    ja   lvd_read_u_digit
lvd_read_u_done:
    mov  eax, ebx
    pop  ebx
    ret
lvd_read_u_fail:
    push offset lvd_msg_u
    jmp  lvd_fail
lvd_read_u endp

lvd_read_c proc
    push offset lvd_charbuf
    push offset lvd_fmt_readc
    call scanf
    add  esp, 8
    cmp  eax, 1
    jne  lvd_read_c_fail
    movzx eax, byte ptr [lvd_charbuf]
    cmp  eax, 32
    jb   lvd_read_c_fail
    cmp  eax, 126
    ja   lvd_read_c_fail
    ret
lvd_read_c_fail:
    push offset lvd_msg_c
    jmp  lvd_fail
lvd_read_c endp

lvd_isqrt proc
    xor  ecx, ecx
lvd_isqrt_loop:
    inc  ecx
    mov  eax, dword ptr [esp+4]
    xor  edx, edx
    div  ecx
    cmp  ecx, eax
    jbe  lvd_isqrt_loop
    lea  eax, [ecx-1]
    ret
lvd_isqrt endp

lvd_gcd proc
    mov  eax, dword ptr [esp+4]
    mov  ecx, dword ptr [esp+8]
lvd_gcd_loop:
    test ecx, ecx
    jz   lvd_gcd_done
    xor  edx, edx
    div  ecx
    mov  eax, ecx
    mov  ecx, edx
    jmp  lvd_gcd_loop
lvd_gcd_done:
    ret
lvd_gcd endp
)";

        class Builder {
        public:
            Builder(const IT::IdTable& idtableRef, const Sem::Result& analysis,
                const std::vector<const Tree::Node*>& globals)
                : idtable(idtableRef), semantics(analysis), labelCounter(0),
                  nextLocal(0), maxLocal(0), globalDeclarations(globals)
            {
            }

            std::string generate(const Tree::Program& program, const Tree::Node& main);

        private:
            const IT::IdTable& idtable;
            const Sem::Result& semantics;

            std::ostringstream fileText;
            std::ostringstream fnText;
            int labelCounter;
            int nextLocal;
            int maxLocal;
            std::string returnLabel;
            std::map<int, std::string> storage;
            const std::vector<const Tree::Node*>& globalDeclarations;

            static bool isNonterminal(const Tree::Node& node) {
                return !node.isterminal();
            }

            void out(const std::string& text) {
                fileText << text << '\n';
            }

            void line(const std::string& text) {
                fnText << "    " << text << '\n';
            }

            std::string label() {
                char buffer[32];
                sprintf_s(buffer, "lvd_L%d", ++labelCounter);
                return std::string(buffer);
            }


            std::string newLocal() {
                ++nextLocal;
                if (nextLocal > maxLocal) {
                    maxLocal = nextLocal;
                }
                return formatOperand("[ebp-%d]", 4 * nextLocal);
            }

            int resolveId(int position) const {
                const std::map<int, int>::const_iterator found = semantics.resolution.find(position);
                if (found == semantics.resolution.end()) {
                    throw Error::geterror(1);
                }
                return found->second;
            }

            std::string storageOf(int ti) const {
                const std::map<int, std::string>::const_iterator found = storage.find(ti);
                if (found == storage.end()) {
                    throw Error::geterror(1);
                }
                return found->second;
            }

            void emitGlobals(const std::vector<const Tree::Node*>& globals);
            void emitFunction(const Tree::Node& node, bool isMain);
            void emitStatements(const Tree::Node& remainder);

            void emitExpression(const Tree::Node& node);
            void emitHead(const Tree::Node& node);
            void emitCall(const Tree::Node& callNode);
            void emitArguments(const Tree::Node& arguments, std::vector<std::string>& slots);

            std::string calleeName(int ti) const;

            std::string literalText(int ti) const;
            std::string intLiteral(int value) const;
        };

        std::string Builder::calleeName(int ti) const {
            const IT::Entry& entry = idtable.table[ti];
            const std::string name(entry.id);
            if (name == "isqrt") {
                return "lvd_isqrt";
            }
            if (name == "gcd") {
                return "lvd_gcd";
            }
            char buffer[32];
            sprintf_s(buffer, "lvd_f%d", ti);
            return std::string(buffer);
        }

        std::string Builder::intLiteral(int value) const {
            char buffer[24];
            sprintf_s(buffer, "%d", value);
            return std::string(buffer);
        }

        std::string Builder::literalText(int ti) const {
            const IT::Entry& entry = idtable.table[ti];
            if (entry.iddatatype == IT::CHAR) {
                return intLiteral(static_cast<int>(entry.value.vchar));
            }
            return intLiteral(static_cast<int>(entry.value.vint));
        }

        void Builder::emitArguments(const Tree::Node& arguments, std::vector<std::string>& slots) {
            const Tree::Node* current = &arguments;
            while (current != nullptr && !current->children.empty()) {
                emitExpression(*current);
                const std::string slot = newLocal();
                line("mov dword ptr " + slot + ", eax");
                slots.push_back(slot);

                const size_t comma = current->findLabel(LEX_COMMA);
                if (comma < current->children.size() && comma + 1 < current->children.size()) {
                    current = &current->children[comma + 1];
                }
                else {
                    current = nullptr;
                }
            }
        }

        void Builder::emitCall(const Tree::Node& callNode) {
            const int ti = resolveId(callNode.children[0].position);
            const int savedLocal = nextLocal;

            std::vector<std::string> slots;
            if (callNode.children.size() > 2 && isNonterminal(callNode.children[2])) {
                emitArguments(callNode.children[2], slots);
            }

            for (auto slot = slots.rbegin(); slot != slots.rend(); ++slot) {
                line("push dword ptr " + *slot);
            }
            line("call " + calleeName(ti));
            if (!slots.empty()) {
                line("add esp, " + std::to_string(4 * slots.size()));
            }
            nextLocal = savedLocal;
        }

        void Builder::emitHead(const Tree::Node& node) {
            const Tree::Node& first = node.children[0];

            if (first.islabel(LEX_ID)) {
                if (node.children.size() > 1 && node.children[1].islabel(LEX_LEFTHESIS)) {
                    emitCall(node);
                    return;
                }
                line("mov eax, dword ptr " + storageOf(resolveId(first.position)));
                return;
            }

            if (first.islabel(LEX_LITERAL)) {
                line("mov eax, " +
                    literalText(resolveId(first.position)));
                return;
            }

            if (first.islabel(LEX_LEFTHESIS)) {
                emitExpression(node.children[1]);
                return;
            }

            if (first.islabel(LEX_PLUSPLUS) || first.islabel(LEX_MINUSMINUS)) {
                const std::string slot = storageOf(resolveId(node.children[1].position));
                line(std::string(first.islabel(LEX_PLUSPLUS) ? "inc" : "dec") +
                    " dword ptr " + slot);
                line("mov eax, dword ptr " + slot);
                return;
            }

            if (first.islabel(LEX_TILDE)) {
                emitExpression(node.children[1]);
                line("not eax");
                return;
            }

            throw Error::geterror(1);
        }

        void Builder::emitExpression(const Tree::Node& node) {
            const size_t question = node.findLabel(LEX_QUESTION);
            if (question >= node.children.size()) {
                emitHead(node);
                return;
            }

            const std::string elseLabel = label();
            const std::string endLabel = label();

            emitHead(node);
            line("test eax, eax");
            line("jz " + elseLabel);

            emitExpression(node.children[question + 1]);
            line("jmp " + endLabel);

            line(elseLabel + ":");
            emitExpression(node.children[question + 3]);
            line(endLabel + ":");
        }

        void Builder::emitStatements(const Tree::Node& remainder) {
            const Tree::Node* current = &remainder;
            while (current != nullptr && !current->children.empty()) {
                const Tree::Node& node = *current;
                const Tree::Node& first = node.children[0];

                switch (first.symbol) {
                case LEX_RIGHTBRACE:
                    return;
                case LEX_UINT:
                case LEX_CHAR:
                {
                    const int ti = resolveId(node.children[1].position);
                    const std::string slot = newLocal();
                    storage[ti] = slot;

                    const size_t assignIndex = node.findLabel(LEX_ASSIGN);
                    if (assignIndex < node.children.size() && assignIndex + 1 < node.children.size()) {
                        emitExpression(node.children[assignIndex + 1]);
                    }
                    else {
                        line("xor eax, eax");
                    }
                    line("mov dword ptr " + slot + ", eax");
                    break;
                }
                case LEX_ID:
                    if (node.children.size() > 1 && node.children[1].islabel(LEX_ASSIGN)) {
                        const int ti = resolveId(first.position);
                        emitExpression(node.children[2]);
                        line("mov dword ptr " + storageOf(ti) + ", eax");
                    }
                    else {
                        emitCall(node);
                    }
                    break;
                case LEX_INPUT:
                {
                    const Tree::Node& operand = node.children[2];
                    const int ti = resolveId(operand.position);
                    const IT::IDDATATYPE type = idtable.table[ti].iddatatype;
                    line(std::string("call ") + (type == IT::CHAR ? "lvd_read_c" : "lvd_read_u"));
                    line("mov dword ptr " + storageOf(ti) + ", eax");
                    break;
                }
                case LEX_OUTPUT:
                {
                    const IT::IDDATATYPE type = semantics.outputTypes.at(node.children[2].children.front().position);
                    emitExpression(node.children[2]);
                    line("push eax");
                    line(std::string("push offset ") + (type == IT::CHAR ? "lvd_fmt_c" : "lvd_fmt_u"));
                    line("call printf");
                    line("add esp, 8");
                    break;
                }
                case LEX_RETURN:
                    emitExpression(node.children[1]);
                    line("jmp " + returnLabel);
                    break;
                case LEX_PLUSPLUS:
                case LEX_MINUSMINUS:
                {
                    const int ti = resolveId(node.children[1].position);
                    line(std::string(first.islabel(LEX_PLUSPLUS) ? "inc" : "dec") +
                        " dword ptr " + storageOf(ti));
                    break;
                }
                case LEX_IF:
                {
                    const std::string elseLabel = label();
                    const std::string endLabel = label();
                    emitExpression(node.children[2]);
                    line("test eax, eax");

                    const size_t elseIndex = node.findLabel(LEX_ELSE);
                    line("jz " + (elseIndex < node.children.size() ? elseLabel : endLabel));

                    emitStatements(node.children[4].children.back());
                    if (elseIndex < node.children.size()) {
                        line("jmp " + endLabel);
                        line(elseLabel + ":");
                        emitStatements(node.children[elseIndex + 1].children.back());
                    }
                    line(endLabel + ":");
                    break;
                }
                case LEX_LEFTBRACE:
                    emitStatements(node.children[1]);
                    break;
                default:
                    throw Error::geterror(1);
                }
                current = &node.children.back();
            }
        }

        void Builder::emitGlobals(const std::vector<const Tree::Node*>& globals) {
            out(".data");
            for (const Tree::Node* declaration : globals) {
                const int ti = resolveId((*declaration).children[1].position);
                char buffer[48];
                sprintf_s(buffer, "lvd_g%d dd 0", ti);
                storage[ti] = formatOperand("[lvd_g%d]", ti);
                out(buffer);
            }
            out("");
        }

        void Builder::emitFunction(const Tree::Node& node, bool isMain) {
            const bool isFunction = node.children[0].islabel(LEX_FUNCTION);
            const int nameTi = resolveId(node.children[1].position);

            size_t index = 2;
            ++index;
            const Tree::Node* parameterList = nullptr;
            if (index < node.children.size() && isNonterminal(node.children[index])) {
                parameterList = &node.children[index];
                ++index;
            }
            ++index;
            if (isFunction) {
                ++index;
                ++index;
            }
            const Tree::Node& body = node.children[index];

            nextLocal = 0;
            maxLocal = 0;
            returnLabel = label();
            fnText.str(std::string());
            fnText.clear();

            if (parameterList != nullptr) {
                int parameterOffset = 8;
                const Tree::Node* current = parameterList;
                while (current != nullptr && !current->children.empty()) {
                    const int ti = resolveId(current->children[1].position);
                    storage[ti] = formatOperand("[ebp+%d]", parameterOffset);
                    parameterOffset += 4;

                    const size_t comma = current->findLabel(LEX_COMMA);
                    if (comma < current->children.size() && comma + 1 < current->children.size()) {
                        current = &current->children[comma + 1];
                    }
                    else {
                        current = nullptr;
                    }
                }
            }

            if (isMain) {
                for (const Tree::Node* declaration : globalDeclarations) {
                    const size_t assignIndex = declaration->findLabel(LEX_ASSIGN);
                    if (assignIndex < (*declaration).children.size() &&
                        assignIndex + 1 < (*declaration).children.size())
                    {
                        const int ti = resolveId((*declaration).children[1].position);
                        emitExpression((*declaration).children[assignIndex + 1]);
                        line("mov dword ptr " + storageOf(ti) + ", eax");
                    }
                }
            }

            emitStatements(body.children.back());
            if (!isFunction) {
                line("xor eax, eax");
            }

            const int frame = 4 * maxLocal;

            std::string name;
            if (isMain) {
                name = "main";
            }
            else {
                char buffer[32];
                sprintf_s(buffer, "lvd_f%d", nameTi);
                name = buffer;
            }

            out(name + " proc");
            out("    push ebp");
            out("    mov  ebp, esp");
            if (frame >= 4096) {
                out("    mov  eax, " + intLiteral(frame));
                out("    call _chkstk");
            }
            else if (frame != 0) {
                out("    sub  esp, " + intLiteral(frame));
            }

            fileText << fnText.str();
            out(returnLabel + ":");
            out("    leave");
            out("    ret");
            out(name + " endp");
            out("");
        }

        std::string Builder::generate(const Tree::Program& program, const Tree::Node& main) {
            out(".686");
            out(".model flat, c");
            out("option casemap:none");
            out("");
            out("includelib libcmt.lib");
            out("includelib libucrt.lib");
            out("includelib libvcruntime.lib");
            out("includelib legacy_stdio_definitions.lib");
            out("includelib kernel32.lib");
            out("");
            out("extern printf:proc");
            out("extern scanf:proc");
            out("extern getchar:proc");
            out("extern exit:proc");
            out("extern _chkstk:proc");
            out("");

            emitGlobals(program.globals);

            out("lvd_fmt_u      db \"%u\", 10, 0");
            out("lvd_fmt_c      db \"%c\", 10, 0");
            out("lvd_fmt_readc  db \" %c\", 0");
            out("lvd_fmt_err    db \"R401: %s\", 10, 0");
            out("lvd_msg_u      db \"cannot read unsigned int value\", 0");
            out("lvd_msg_c      db \"cannot read printable ASCII character\", 0");
            out("lvd_charbuf    db 0");
            out("");
            out(".code");
            out("public main");
            out(RUNTIME);

            for (const Tree::Node* definition : program.definitions) {
                if (definition != &main) {
                    emitFunction(*definition, false);
                }
            }
            emitFunction(main, true);

            out("end");
            return fileText.str();
        }
    }

    Result generate(const Tree::Program& program, const Tree::Node& main,
        const IT::IdTable& idtable, const Sem::Result& semantics)
    {
        Builder builder(idtable, semantics, program.globals);
        return { builder.generate(program, main) };
    }
}
