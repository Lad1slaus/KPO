#include <iostream>
#include <memory>
#include <string>

#include "Error.h"
#include "Parm.h"
#include "Log.h"
#include "In.h"
#include "Out.h"
#include "LT.h"
#include "IT.h"
#include "Lex.h"
#include "GRB.h"
#include "MFST.h"
#include "Tree.h"
#include "Sem.h"
#include "Polish.h"
#include "Asm.h"

namespace {
    std::string toNarrow(const wchar_t* text) {
        return Log::utf8FromWide(text);
    }
}

int wmain(int argc, wchar_t* argv[]) {
    std::ios_base::sync_with_stdio(false);
    std::cout.tie(nullptr);

    Log::setupConsole();

    Log::LOG log = Log::INITLOG;
    Parm::PARM parm = {};
    bool parmReady = false;
    int exitCode = 0;

    try {
        parm = Parm::getparm(argc, argv);
        parmReady = true;

        log = Log::getlog(parm.log);
        Log::WriteLog(log);
        Log::WriteParm(log, parm);

        In::IN input = In::getin(parm.in);
        std::unique_ptr<char[]> inputOwner(input.text);
        std::unique_ptr<int[]> columnsOwner(input.sourceColumns);
        Log::WriteIn(log, input);
        Log::WriteSource(log, input);

        LT::LexTable lextable = LT::Create(LT_MAXSIZE);
        const std::unique_ptr<LT::LexTable, decltype([](LT::LexTable* table) {
            LT::Delete(*table);
        })> lexemes(&lextable);

        IT::IdTable idtable = IT::Create(TI_MAXSIZE);
        const std::unique_ptr<IT::IdTable, decltype([](IT::IdTable* table) {
            IT::Delete(*table);
        })> identifiers(&idtable);

        Lexer::lexicalAnalysis(input, lextable, idtable);
        Log::WriteLexTable(log, lextable, idtable);
        Log::WriteIdTable(log, idtable);

        GRB::Greibach grammar = GRB::getGreibach();
        LEX::LEX lexical = { lextable, idtable };

        {
            int chains = 0;
            for (const GRB::Rule& rule : grammar.rules) {
                chains += static_cast<int>(rule.chains.size());
            }
            Log::WriteLine(log, ("---- Грамматика: правил " + std::to_string(grammar.rules.size()) +
                ", цепочек " + std::to_string(chains) + " ----").c_str());
        }

        Tree::Node tree;
        {
            MFST::Mfst parser(lexical, grammar);
            if (!parser.start()) {
                throw parser.getLastError();
            }
            tree = parser.getTree();
        }

        std::string treeText;
        Tree::dump(tree, treeText);
        Log::WriteLine(log, "");
        Log::WriteLine(log, "---- Дерево разбора ----");
        Log::WriteLine(log, treeText.c_str());
        Log::WriteLine(log, "");

        std::string treeEdges;
        Tree::dumpEdges(tree, treeEdges);
        Log::WriteLine(log, "---- Граф дерева разбора (DOT) ----");
        Log::WriteLine(log, "digraph LVDParseTree {");
        Log::WriteLine(log, treeEdges.c_str());
        Log::WriteLine(log, "}");
        Log::WriteLine(log, "");

        Log::WriteLine(log, "---- Семантический анализ ----");
        const Tree::Program program = Tree::collectProgram(tree);
        const Sem::Result semantics = Sem::analysis(program, lextable, idtable);
        for (const Error::ERROR& warning : semantics.warnings) {
            Log::WriteDiagnostic(log, warning);
            std::cerr << Error::format(warning) << '\n';
        }
        Log::WriteLine(log, "Семантических ошибок не обнаружено");
        std::cout << "Семантических ошибок не обнаружено\n";
        Log::WriteIdTable(log, idtable);

        Log::WriteLine(log, "---- Обратная польская запись ----");
        Polish::Converter poliz(lextable, idtable, std::string_view(input.text, input.size));
        Polish::convertProgram(program, *semantics.main, poliz);

        for (int start : poliz.order()) {
            const std::string sourceExpression = "Выражение: " + poliz.originalText(start);
            const std::string postfix = "ПОЛИЗ: " + poliz.text(start);
            Log::WriteLine(log, sourceExpression.c_str());
            Log::WriteLine(log, postfix.c_str());
        }

        Log::WriteLine(log, "");
        Log::WriteLine(log, "---- Результат генерации кода MASM x86 ----");
        const Asm::Result generated = Asm::generate(program, *semantics.main, idtable, semantics);
        Log::WriteLine(log, generated.code.c_str());

        Out::writeCode(parm.out, generated.code);
        std::cout << "Код MASM x86 записан в файл: " << toNarrow(parm.out) << std::endl;
    }
    catch (Error::ERROR error) {
        Log::WriteDiagnostic(log, error);
        std::cerr << Error::format(error) << '\n';
        if (parmReady) {
            try {
                Out::writeError(parm.out, error);
            }
            catch (const Error::ERROR& nested) {
                Log::WriteDiagnostic(log, nested);
            }
        }
        exitCode = 1;
    }
    catch (const std::exception& error) {
        std::cerr << "Необработанное исключение: " << error.what() << std::endl;
        exitCode = 1;
    }

    Log::Close(log);
    return exitCode;
}
