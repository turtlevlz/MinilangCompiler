#include <getopt.h>

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "ast.h"
#include "ir.h"
#include "lexer.h"
#include "parser.h"

int main(int argc, char *argv[]) {
    bool lexeropt = false;
    bool parseropt = false;
    bool iropt = false;

    struct option long_options[] = {{"lexer", no_argument, nullptr, 'l'},
                                    {"parser", no_argument, nullptr, 'p'},
                                    {"ir", no_argument, nullptr, 'i'},
                                    {nullptr, 0, nullptr, 0}};

    int opt;
    while ((opt = getopt_long(argc, argv, "lpi", long_options, nullptr)) !=
           -1) {
        switch (opt) {
        case 'l':
            lexeropt = true;
            break;
        case 'p':
            parseropt = true;
            break;
        case 'i':
            iropt = true;
            break;
        default:
            std::cerr << "Usage: ./compiler [--lexer|--parser|--ir] [file]\n";
            return 1;
        }
    }

    if (optind >= argc) {
        std::cerr << "Input file not provided. Usage: ./compiler "
                     "[--lexer|--parser|--ir] [file]\n";
        return 2;
    }

    std::string filename = argv[optind];
    std::ifstream file(filename);

    if (!file.is_open()) {
        std::cerr << "Error: could not open file\n";
        return 3;
    }

    if (filename.substr(filename.size() - 4) != ".min") {
        std::cerr << "Error: expected a .min file\n";
        return 4;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    std::string src = buffer.str();

    if (lexeropt) {
        Lexer lexer(src);
        std::vector<Token> tokens = lexer.tokenize();
        for (const Token &tok : tokens)
            std::cout << TOKEN_NAMES[tok.type] << " " << tok.value << " "
                      << tok.line << " " << tok.col << "\n";
        return 0;
    }

    Parser parser(src);
    programNode *ast = parser.parse();
    IR ir(ast);
    std::vector<instruction> instructions = ir.generate();

    if (parseropt) {
        prettyPrintAST(ast);
        delete ast;
        return 0;
    } else if (iropt) {
        for (const instruction &ins : instructions) {
            std::cout << INS_NAMES[ins.type] << " " << ins.destination << " "
                      << ins.source1 << " " << ins.source2 << "\n";
        }

        delete ast;
        return 0;
    } else {
        ir.prettyPrintIR(instructions);
        delete ast;
        return 0;
    }
}
