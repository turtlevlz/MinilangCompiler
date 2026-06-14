#pragma once
#include <string>

enum TokenType {
    RESERVED,
    ID,         // [A-Za-z_][A-Za-z0-9_]*
    INT_LIT,    // [0-9]+
    FLOAT_LIT,  // [0-9] + "." + [0-9]+
    STRING_LIT, // "*"
    OP_ARITH,   // +, -, *, /
    OP_RELATE,  // <, <=, >, >=, ==, !=
    OP_LOGIC,   // &&, ||, !
    SYMBOLS,    // (, ), {, }, ;, =
    UNKNOWN,    // Unrecognized tokens
    END         // EOF
};

struct Token {
    TokenType type;
    std::string value;
    int line, col;
};

const std::string TOKEN_NAMES[] = {
    "RESERVED", "ID",        "INT_LIT",  "FLOAT_LIT", "STRING_LIT",
    "OP_ARIT",  "OP_RELATE", "OP_LOGIC", "SYMBOL",    "UNKNOWN"};
