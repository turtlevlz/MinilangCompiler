#include "../src/lexer.h"
#include "../src/token.h"
#include <iostream>
#include <string>
#include <vector>

int main() {
    // lexer demo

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

    Lexer lexer(src);
    std::vector<Token> tokens = lexer.tokenize();

    const std::string TOKEN_NAMES[] = {
        "RESERVED", "ID",        "INT_LIT",  "FLOAT_LIT", "STRING_LIT",
        "OP_ARIT",  "OP_RELATE", "OP_LOGIC", "SYMBOL",    "UNKNOWN"};

    for (const Token &tok : tokens) {
        std::cout << "token: " << TOKEN_NAMES[tok.type]
                  << " value: " << tok.value << " line: " << tok.line
                  << " col: " << tok.col << "\n";
    }

    return 0;
}
