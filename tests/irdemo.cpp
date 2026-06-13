#include <iostream>
#include <string>
#include <vector>

#include "../src/ir.h"
#include "../src/parser.h"

const std::string INS_NAMES[] = {
    "INS_COPY",    "INS_NEGATE",       "INS_DECL",
    "INS_PRINT",   "INS_ADD",          "INS_SUB",
    "INS_MUL",     "INS_DIV",          "INS_NOT",
    "INS_AND",     "INS_OR",           "INS_LESS",
    "INS_GREATER", "INS_LESS_EQUAL",   "INS_GREATER_EQUAL",
    "INS_EQUAL",   "INS_NOT_EQUAL",    "INS_LABEL",
    "INS_GOTO",    "INS_IF_FALSE_GOTO"};

int main() {
    std::string src = R"(
var int x;
var int y;
var bool activo;

x = 10;
y = 0;
activo = true;

while (x > 0 && activo) {
    y = y + x;
    x = x - 1;
    if (y >= 30) {
        activo = false;
    } else {
        print(y);
    }
}
    )";

    Parser parser(src);
    programNode *ast = parser.parse();

    IR ir(ast);
    std::vector<instruction> instructions = ir.generate();
    std::cout << "Valid program\n";

    for (const instruction &ins : instructions) {
        std::cout << INS_NAMES[ins.type] << " " << ins.destination << " "
                  << ins.source1 << " " << ins.source2 << "\n";
    }

    delete ast;
    return 0;
}
